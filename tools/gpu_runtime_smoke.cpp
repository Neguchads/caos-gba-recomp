#include "graphics/sdl_gpu_host.hpp"

#include <SDL.h>

#include <chrono>
#include <cstdio>
#include <cstring>
#include <thread>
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

const char* SyncName(aria::graphics::GpuSync sync) {
    switch (sync) {
        case aria::graphics::GpuSync::Immediate: return "immediate";
        case aria::graphics::GpuSync::Vsync: return "vsync";
        case aria::graphics::GpuSync::Mailbox: return "mailbox";
        case aria::graphics::GpuSync::Adaptive: return "adaptive";
    }
    return "unknown";
}

bool EffectiveSyncAllowed(aria::graphics::GpuSync requested, aria::graphics::GpuSync effective) {
    using aria::graphics::GpuSync;
    switch (requested) {
        case GpuSync::Immediate:
        case GpuSync::Mailbox:
            return effective == requested || effective == GpuSync::Vsync;
        case GpuSync::Vsync:
            return effective == GpuSync::Vsync;
        case GpuSync::Adaptive:
            return effective == GpuSync::Vsync || effective == GpuSync::Immediate;
    }
    return false;
}

aria::graphics::GpuBackend ParseBackend(const char* name) {
    if (std::strcmp(name, "d3d12") == 0) return aria::graphics::GpuBackend::Direct3D12;
    if (std::strcmp(name, "vulkan") == 0) return aria::graphics::GpuBackend::Vulkan;
    return aria::graphics::GpuBackend::Legacy;
}

} // namespace

int main(int argc, char** argv) {
    if (argc != 2) {
        std::fprintf(stderr, "usage: aria_gpu_runtime_smoke <d3d12|vulkan>\n");
        return 2;
    }

    const auto backend = ParseBackend(argv[1]);
    if (backend == aria::graphics::GpuBackend::Legacy) {
        std::fprintf(stderr, "unsupported backend: %s\n", argv[1]);
        return 2;
    }
    SDL_SetMainReady();
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 3;
    }

    // A hidden window creates no user-visible surface and must not take focus.
    auto* window = SDL_CreateWindow("SDL_GPU runtime smoke", SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED, 640, 480, SDL_WINDOW_HIDDEN);
    if (!window) {
        std::fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
        SDL_Quit();
        return 4;
    }
    const auto hiddenAndUnfocused = [window]() {
        SDL_PumpEvents();
        const Uint32 flags = SDL_GetWindowFlags(window);
        return (flags & SDL_WINDOW_HIDDEN) != 0 && (flags & SDL_WINDOW_INPUT_FOCUS) == 0;
    };
    if (!hiddenAndUnfocused()) {
        std::fprintf(stderr, "Smoke window is visible or unexpectedly received input focus.\n");
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 5;
    }

    aria::graphics::Sdl3GpuPresenter presenter;
    auto* renderer = aria::graphics::CreateGpuRenderer(window, SDL_RENDERER_ACCELERATED,
        presenter, backend);
    if (!renderer) {
        std::fprintf(stderr, "CreateGpuRenderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 6;
    }
    if (!hiddenAndUnfocused()) {
        std::fprintf(stderr, "Smoke renderer made its window visible or focused.\n");
        presenter.Detach();
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 5;
    }
    const auto getRendererDevice = LoadSdl3Function<GetRendererDevice>("SDL_GetGPURendererDevice");
    const auto waitForGpuIdle = LoadSdl3Function<WaitForGpuIdle>("SDL_WaitForGPUIdle");
    auto* device = getRendererDevice ? getRendererDevice(renderer) : nullptr;
    if (!device || !waitForGpuIdle) {
        std::fprintf(stderr, "SDL3 GPU idle-wait functions are unavailable.\n");
        presenter.Detach();
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 11;
    }

    auto* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB24,
        SDL_TEXTUREACCESS_STREAMING, 240, 160);
    if (!texture) {
        std::fprintf(stderr, "SDL_CreateTexture: %s\n", SDL_GetError());
        presenter.Detach();
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 7;
    }
    if (SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255) != 0 ||
        SDL_RenderClear(renderer) != 0) {
        std::fprintf(stderr, "SDL_RenderClear: %s\n", SDL_GetError());
        SDL_DestroyTexture(texture);
        presenter.Detach();
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 8;
    }
    std::vector<Uint8> pixels(240u * 160u * 3u);
    for (std::size_t i = 0; i < pixels.size(); ++i)
        pixels[i] = static_cast<Uint8>((i * 37u + 13u) & 0xffu);
    if (SDL_UpdateTexture(texture, nullptr, pixels.data(), 240 * 3) != 0) {
        std::fprintf(stderr, "SDL_UpdateTexture: %s\n", SDL_GetError());
        SDL_DestroyTexture(texture);
        presenter.Detach();
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 8;
    }

    const auto video = aria::graphics::GpuVideoPreset(aria::graphics::GpuPreset::Crt);
    constexpr aria::graphics::GpuSync syncModes[] = {
        aria::graphics::GpuSync::Immediate,
        aria::graphics::GpuSync::Vsync,
        aria::graphics::GpuSync::Mailbox,
        aria::graphics::GpuSync::Adaptive,
    };
    bool immediatePresentEffective = false;
    for (const auto requested : syncModes) {
        presenter.UpdateSync(requested);
        const auto effective = presenter.EffectiveSync();
        if (!effective || !EffectiveSyncAllowed(requested, *effective)) {
            std::fprintf(stderr, "Unexpected effective sync for request '%s'.\n", SyncName(requested));
            SDL_DestroyTexture(texture);
            presenter.Detach();
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            SDL_Quit();
            return 13;
        }
        if (requested == aria::graphics::GpuSync::Immediate)
            immediatePresentEffective = *effective == aria::graphics::GpuSync::Immediate;
        if (requested == aria::graphics::GpuSync::Adaptive &&
            *effective != aria::graphics::GpuSync::Vsync) {
            std::fprintf(stderr, "Adaptive sync did not start in its safe VSync mode.\n");
            SDL_DestroyTexture(texture);
            presenter.Detach();
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            SDL_Quit();
            return 14;
        }
        if (!presenter.BeginScene(video, 240, 160, 640, 480)) {
            std::fprintf(stderr, "SDL_GPU video shader could not be applied.\n");
            SDL_DestroyTexture(texture);
            presenter.Detach();
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            SDL_Quit();
            return 9;
        }
        const int copyResult = SDL_RenderCopy(renderer, texture, nullptr, nullptr);
        presenter.EndScene();
        if (copyResult != 0) {
            std::fprintf(stderr, "SDL_RenderCopy: %s\n", SDL_GetError());
            SDL_DestroyTexture(texture);
            presenter.Detach();
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            SDL_Quit();
            return 10;
        }
        SDL_RenderPresent(renderer);
        if (!waitForGpuIdle(device)) {
            std::fprintf(stderr, "SDL_WaitForGPUIdle failed after the submitted frame.\n");
            SDL_DestroyTexture(texture);
            presenter.Detach();
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            SDL_Quit();
            return 12;
        }
        if (!hiddenAndUnfocused()) {
            std::fprintf(stderr, "Smoke frame made its window visible or focused.\n");
            SDL_DestroyTexture(texture);
            presenter.Detach();
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            SDL_Quit();
            return 5;
        }
        std::printf("sync_requested=%s sync_effective=%s\n", SyncName(requested), SyncName(*effective));
    }

    if (immediatePresentEffective) {
        constexpr int kMaximumAdaptiveUpdates = 180;
        int slowUpdates = 0;
        while (slowUpdates < kMaximumAdaptiveUpdates) {
            const auto effective = presenter.EffectiveSync();
            if (effective && *effective == aria::graphics::GpuSync::Immediate) break;
            std::this_thread::sleep_for(std::chrono::milliseconds(30));
            presenter.UpdateSync(aria::graphics::GpuSync::Adaptive);
            ++slowUpdates;
            if (!hiddenAndUnfocused()) {
                std::fprintf(stderr, "Adaptive transition made its window visible or focused.\n");
                SDL_DestroyTexture(texture);
                presenter.Detach();
                SDL_DestroyRenderer(renderer);
                SDL_DestroyWindow(window);
                SDL_Quit();
                return 5;
            }
        }
        const auto slowEffective = presenter.EffectiveSync();
        if (!slowEffective || *slowEffective != aria::graphics::GpuSync::Immediate) {
            std::fprintf(stderr, "Adaptive sync did not enter Immediate after slow samples.\n");
            SDL_DestroyTexture(texture);
            presenter.Detach();
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            SDL_Quit();
            return 15;
        }

        int fastUpdates = 0;
        while (fastUpdates < kMaximumAdaptiveUpdates) {
            const auto effective = presenter.EffectiveSync();
            if (effective && *effective == aria::graphics::GpuSync::Vsync) break;
            presenter.UpdateSync(aria::graphics::GpuSync::Adaptive);
            ++fastUpdates;
            if (!hiddenAndUnfocused()) {
                std::fprintf(stderr, "Adaptive return made its window visible or focused.\n");
                SDL_DestroyTexture(texture);
                presenter.Detach();
                SDL_DestroyRenderer(renderer);
                SDL_DestroyWindow(window);
                SDL_Quit();
                return 5;
            }
        }
        const auto fastEffective = presenter.EffectiveSync();
        if (!fastEffective || *fastEffective != aria::graphics::GpuSync::Vsync) {
            std::fprintf(stderr, "Adaptive sync did not return to VSync after fast samples.\n");
            SDL_DestroyTexture(texture);
            presenter.Detach();
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            SDL_Quit();
            return 16;
        }
        std::printf("adaptive_transition=vsync->immediate->vsync slow_updates=%d fast_updates=%d\n",
                    slowUpdates, fastUpdates);
    } else {
        std::printf("adaptive_transition=unverified reason=immediate_not_effective\n");
    }

    std::printf("SDL_GPU runtime smoke passed: backend=%s texture=RGB24-streaming shader=CRT "
                "sync_modes=4 adaptive_transition=%s gpu_idle=true hidden_window=true\n",
                argv[1], immediatePresentEffective ? "verified" : "unverified");
    SDL_DestroyTexture(texture);
    presenter.Detach();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
