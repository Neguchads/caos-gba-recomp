#include "graphics/sdl_gpu_host.hpp"

#include <SDL.h>

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <dlfcn.h>
#endif

struct SDL_GPUDevice;

namespace {

using GetRendererDevice = SDL_GPUDevice* (*)(SDL_Renderer*);
using GetDeviceDriver = const char* (*)(SDL_GPUDevice*);
using WaitForGpuIdle = bool (*)(SDL_GPUDevice*);

void* Sdl3Symbol(const char* name) {
#if defined(_WIN32)
    const auto module = GetModuleHandleW(L"SDL3.dll");
    const auto address = module ? GetProcAddress(module, name) : nullptr;
    void* symbol = nullptr;
    static_assert(sizeof(symbol) == sizeof(address));
    std::memcpy(&symbol, &address, sizeof(symbol));
    return symbol;
#else
    static void* module = dlopen("libSDL3.so.0", RTLD_NOW | RTLD_NOLOAD);
    if (!module) module = dlopen("libSDL3.so.0", RTLD_NOW);
    return module ? dlsym(module, name) : nullptr;
#endif
}

template <typename Function>
Function LoadSdl3Function(const char* name) {
    const auto address = Sdl3Symbol(name);
    Function function = nullptr;
    static_assert(sizeof(function) == sizeof(address));
    std::memcpy(&function, &address, sizeof(function));
    return function;
}

double Percentile(const std::vector<double>& sorted, double percentile) {
    const auto index = static_cast<std::size_t>(percentile * (sorted.size() - 1));
    return sorted[index];
}

const char* SyncName(aria::graphics::GpuSync sync) {
    switch (sync) {
        case aria::graphics::GpuSync::Immediate: return "immediate";
        case aria::graphics::GpuSync::Vsync: return "vsync";
        case aria::graphics::GpuSync::Mailbox: return "mailbox";
        case aria::graphics::GpuSync::Adaptive: return "adaptive";
    }
    return "unknown";
}

} // namespace

int main(int argc, char** argv) {
    if (argc < 4 || argc > 6) {
        std::fprintf(stderr, "usage: aria_gpu_present_bench <width> <height> <d3d12|vulkan> "
            "[authentic|crt|crisp|vibrant|stress] [vsync|immediate|mailbox|adaptive]\n");
        return 2;
    }

    const int width = std::stoi(argv[1]);
    const int height = std::stoi(argv[2]);
    if (width <= 0 || height <= 0) return 2;

    const std::string backendName = argv[3];
    const auto backend = backendName == "d3d12" ? aria::graphics::GpuBackend::Direct3D12 :
        backendName == "vulkan" ? aria::graphics::GpuBackend::Vulkan :
        aria::graphics::GpuBackend::Legacy;
    if (backend == aria::graphics::GpuBackend::Legacy) {
        std::fprintf(stderr, "unsupported backend: %s\n", argv[3]);
        return 2;
    }

    const std::string profile = argc >= 5 ? argv[4] : "crt";
    auto video = aria::graphics::GpuVideoPreset(aria::graphics::GpuPreset::Authentic);
    if (profile == "crt") {
        video = aria::graphics::GpuVideoPreset(aria::graphics::GpuPreset::Crt);
    } else if (profile == "crisp") {
        video = aria::graphics::GpuVideoPreset(aria::graphics::GpuPreset::Crisp);
    } else if (profile == "vibrant") {
        video = aria::graphics::GpuVideoPreset(aria::graphics::GpuPreset::Vibrant);
    } else if (profile == "stress") {
        video.filter = aria::graphics::GpuScaleFilter::ScaleFxHybrid;
        video.sharpness = 0.25f;
        video.gdapt = 0.25f;
        video.saturation = 1.12f;
        video.brightness = 1.06f;
    } else if (profile != "authentic") {
        std::fprintf(stderr, "unsupported profile: %s\n", profile.c_str());
        return 2;
    }

    const std::string syncName = argc == 6 ? argv[5] : "vsync";
    if (syncName == "vsync") video.sync = aria::graphics::GpuSync::Vsync;
    else if (syncName == "immediate") video.sync = aria::graphics::GpuSync::Immediate;
    else if (syncName == "mailbox") video.sync = aria::graphics::GpuSync::Mailbox;
    else if (syncName == "adaptive") video.sync = aria::graphics::GpuSync::Adaptive;
    else {
        std::fprintf(stderr, "unsupported sync mode: %s\n", syncName.c_str());
        return 2;
    }

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 3;
    }

    // Keep the drawable visible: the platform compositor throttles hidden
    // windows, which measures occlusion scheduling instead of the GPU path.
    auto* window = SDL_CreateWindow("SDL_GPU presentation benchmark", SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!window) {
        std::fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
        SDL_Quit();
        return 4;
    }
    SDL_RaiseWindow(window);
    std::fprintf(stderr, "Benchmark waiting for foreground focus...\n");
    bool focused = false;
    const auto hasForegroundFocus = [&]() {
        SDL_PumpEvents();
        return (SDL_GetWindowFlags(window) & SDL_WINDOW_INPUT_FOCUS) != 0;
    };
    for (int attempt = 0; attempt < 3000; ++attempt) {
        focused = hasForegroundFocus();
        if (focused) break;
        SDL_Delay(10);
    }
    if (!focused) {
        std::fprintf(stderr, "Benchmark window did not receive input focus; foreground timing is not reliable.\n");
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 10;
    }

    aria::graphics::Sdl3GpuPresenter presenter;
    auto* renderer = aria::graphics::CreateGpuRenderer(window, SDL_RENDERER_ACCELERATED,
        presenter, backend);
    if (!renderer) {
        std::fprintf(stderr, "CreateGpuRenderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 5;
    }

    int outputWidth = 0;
    int outputHeight = 0;
    SDL_GetRendererOutputSize(renderer, &outputWidth, &outputHeight);
    const auto getDevice = LoadSdl3Function<GetRendererDevice>("SDL_GetGPURendererDevice");
    const auto getDriver = LoadSdl3Function<GetDeviceDriver>("SDL_GetGPUDeviceDriver");
    const auto waitForGpuIdle = LoadSdl3Function<WaitForGpuIdle>("SDL_WaitForGPUIdle");
    if (!getDevice || !getDriver || !waitForGpuIdle) {
        std::fprintf(stderr, "SDL3 GPU timing functions are unavailable.\n");
        presenter.Detach();
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 6;
    }

    auto* device = getDevice(renderer);
    auto* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB24,
        SDL_TEXTUREACCESS_STREAMING, 240, 160);
    if (!device || !texture) {
        std::fprintf(stderr, "GPU device or benchmark texture is unavailable: %s\n", SDL_GetError());
        presenter.Detach();
        if (texture) SDL_DestroyTexture(texture);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 7;
    }

    std::vector<std::uint8_t> pixels(240 * 160 * 3);
    for (int y = 0; y < 160; ++y) {
        for (int x = 0; x < 240; ++x) {
            const auto offset = static_cast<std::size_t>((y * 240 + x) * 3);
            pixels[offset] = static_cast<std::uint8_t>((x * 7 + y * 3) & 255);
            pixels[offset + 1] = static_cast<std::uint8_t>((x * 2 + y * 11) & 255);
            pixels[offset + 2] = static_cast<std::uint8_t>((x * 13 + y * 5) & 255);
        }
    }
    SDL_UpdateTexture(texture, nullptr, pixels.data(), 240 * 3);

    video.backend = backend;
    const auto viewport = aria::graphics::FitGpuViewport(outputWidth, outputHeight, 240, 160, video);
    const SDL_Rect destination{viewport.x, viewport.y, viewport.width, viewport.height};
    SDL_SetTextureScaleMode(texture, SDL_ScaleModeNearest);

    constexpr int warmupFrames = 60;
    constexpr int measuredFrames = 300;
    std::vector<double> submitMs;
    submitMs.reserve(measuredFrames);
    int shaderFrames = 0;
    const auto submitFrame = [&](double& elapsedMs) {
        if (!hasForegroundFocus()) return false;
        const auto start = std::chrono::steady_clock::now();
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        presenter.UpdateSync(video.sync);
        const bool shaderApplied = presenter.BeginScene(video, 240, 160,
            viewport.width, viewport.height);
        shaderFrames += shaderApplied ? 1 : 0;
        SDL_RenderCopy(renderer, texture, nullptr, &destination);
        presenter.EndScene();
        SDL_RenderPresent(renderer);
        const auto stop = std::chrono::steady_clock::now();
        elapsedMs = std::chrono::duration<double, std::milli>(stop - start).count();
        return hasForegroundFocus();
    };

    double frameSubmitMs = 0.0;
    for (int frame = 0; frame < warmupFrames; ++frame) {
        if (!submitFrame(frameSubmitMs)) {
            std::fprintf(stderr, "Benchmark lost foreground focus during warmup; results discarded.\n");
            presenter.Detach();
            SDL_DestroyTexture(texture);
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            SDL_Quit();
            return 10;
        }
    }
    if (!waitForGpuIdle(device)) {
        std::fprintf(stderr, "SDL_WaitForGPUIdle failed after warmup.\n");
        return 8;
    }
    if (!hasForegroundFocus()) {
        std::fprintf(stderr, "Benchmark lost foreground focus after warmup; results discarded.\n");
        presenter.Detach();
        SDL_DestroyTexture(texture);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 10;
    }

    const auto batchStart = std::chrono::steady_clock::now();
    const auto confirmedSync = presenter.EffectiveSync();
    if (!confirmedSync) {
        std::fprintf(stderr, "SDL_GPU did not confirm an effective swapchain sync mode; results discarded.\n");
        presenter.Detach();
        SDL_DestroyTexture(texture);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 11;
    }
    auto effectiveSyncStart = *confirmedSync;
    auto effectiveSyncEnd = effectiveSyncStart;
    int effectiveSyncTransitions = 0;
    for (int frame = 0; frame < measuredFrames; ++frame) {
        double submitMsForFrame = 0.0;
        if (!submitFrame(submitMsForFrame)) {
            std::fprintf(stderr, "Benchmark lost foreground focus during measurement; results discarded.\n");
            presenter.Detach();
            SDL_DestroyTexture(texture);
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            SDL_Quit();
            return 10;
        }
        submitMs.push_back(submitMsForFrame);
        const auto effectiveSync = presenter.EffectiveSync();
        if (!effectiveSync) {
            std::fprintf(stderr, "SDL_GPU lost its confirmed swapchain sync mode; results discarded.\n");
            presenter.Detach();
            SDL_DestroyTexture(texture);
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            SDL_Quit();
            return 11;
        }
        if (*effectiveSync != effectiveSyncEnd) ++effectiveSyncTransitions;
        effectiveSyncEnd = *effectiveSync;
    }
    if (!waitForGpuIdle(device)) {
        std::fprintf(stderr, "SDL_WaitForGPUIdle failed after the measured batch.\n");
        return 8;
    }
    if (!hasForegroundFocus()) {
        std::fprintf(stderr, "Benchmark lost foreground focus while draining the measured batch; results discarded.\n");
        presenter.Detach();
        SDL_DestroyTexture(texture);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 10;
    }
    const auto batchStop = std::chrono::steady_clock::now();

    std::sort(submitMs.begin(), submitMs.end());
    const auto p50Submit = Percentile(submitMs, 0.50);
    const auto p95Submit = Percentile(submitMs, 0.95);
    const double drainedBatchMs =
        std::chrono::duration<double, std::milli>(batchStop - batchStart).count();
    const double drainedFrameMs = drainedBatchMs / measuredFrames;
    const char* driver = getDriver(device);
    std::printf("backend=%s driver=%s profile=%s output=%dx%d focused=%s requested_sync=%s "
        "effective_sync_start=%s effective_sync_end=%s effective_sync_transitions=%d shader_frames=%d samples=%zu "
        "gpu_drained_batch_ms=%.3f avg_drained_frame_ms=%.3f throughput_fps=%.2f "
        "submit_p50_ms=%.3f submit_p95_ms=%.3f\n",
        backendName.c_str(), driver ? driver : "unknown", profile.c_str(), outputWidth, outputHeight,
        focused ? "true" : "false",
        syncName.c_str(), SyncName(effectiveSyncStart), SyncName(effectiveSyncEnd), effectiveSyncTransitions,
        shaderFrames, submitMs.size(), drainedBatchMs, drainedFrameMs,
        1000.0 / drainedFrameMs, p50Submit, p95Submit);

    presenter.Detach();
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    const int expectedShaderFrames = profile == "authentic" ? 0 : warmupFrames + measuredFrames;
    return shaderFrames == expectedShaderFrames ? 0 : 9;
}
