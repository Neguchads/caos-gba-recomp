#include "graphics/sdl3_gpu_presenter.hpp"
#include "graphics/gpu_sync_policy.hpp"

#include <array>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <optional>

#if defined(ARIA_HAVE_SDL3_GPU_BRIDGE)
#include <SDL3/SDL.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <dlfcn.h>
#endif
#endif

#if defined(ARIA_HAVE_GPU_SHADER)
#include "aria_gpu_shader_bytes.hpp"
#endif

namespace aria::graphics {

struct Sdl3GpuPresenter::Bridge {
#if defined(ARIA_HAVE_SDL3_GPU_BRIDGE)
#if defined(_WIN32)
    HMODULE module = GetModuleHandleW(L"SDL3.dll");
#else
    void* module = dlopen("libSDL3.so.0", RTLD_NOW | RTLD_NOLOAD);
#endif
    template <typename Function>
    Function Load(const char* name) const {
        if (!module) return nullptr;
#if defined(_WIN32)
        auto* address = GetProcAddress(module, name);
#else
        auto* address = dlsym(module, name);
#endif
        Function function = nullptr;
        static_assert(sizeof(function) == sizeof(address));
        std::memcpy(&function, &address, sizeof(function));
        return function;
    }

    decltype(&SDL_GetGPURendererDevice) getDevice = Load<decltype(getDevice)>("SDL_GetGPURendererDevice");
    decltype(&SDL_GetGPUDeviceDriver) getDriver = Load<decltype(getDriver)>("SDL_GetGPUDeviceDriver");
    decltype(&SDL_GetRenderWindow) getWindow = Load<decltype(getWindow)>("SDL_GetRenderWindow");
    decltype(&SDL_GetDisplayForWindow) getDisplayForWindow =
        Load<decltype(getDisplayForWindow)>("SDL_GetDisplayForWindow");
    decltype(&SDL_GetCurrentDisplayMode) getCurrentDisplayMode =
        Load<decltype(getCurrentDisplayMode)>("SDL_GetCurrentDisplayMode");
    decltype(&SDL_WindowSupportsGPUPresentMode) supportsMode =
        Load<decltype(supportsMode)>("SDL_WindowSupportsGPUPresentMode");
    decltype(&SDL_SetGPUSwapchainParameters) swapchain = Load<decltype(swapchain)>("SDL_SetGPUSwapchainParameters");
    decltype(&SDL_GetError) error = Load<decltype(error)>("SDL_GetError");

#if defined(ARIA_HAVE_GPU_SHADER)
    decltype(&SDL_CreateGPUShader) createShader = Load<decltype(createShader)>("SDL_CreateGPUShader");
    decltype(&SDL_ReleaseGPUShader) releaseShader = Load<decltype(releaseShader)>("SDL_ReleaseGPUShader");
    decltype(&SDL_CreateGPURenderState) createState = Load<decltype(createState)>("SDL_CreateGPURenderState");
    decltype(&SDL_DestroyGPURenderState) destroyState = Load<decltype(destroyState)>("SDL_DestroyGPURenderState");
    decltype(&SDL_SetGPURenderState) setState = Load<decltype(setState)>("SDL_SetGPURenderState");
    decltype(&SDL_SetGPURenderStateFragmentUniforms) pushUniforms =
        Load<decltype(pushUniforms)>("SDL_SetGPURenderStateFragmentUniforms");
    SDL_GPUShader* shader = nullptr;
    SDL_GPURenderState* state = nullptr;
#endif

    SDL_Renderer* renderer = nullptr;
    SDL_GPUDevice* device = nullptr;
    SDL_Window* window = nullptr;
    std::chrono::steady_clock::time_point lastFrame{};
    std::optional<GpuSync> previousRequest;
    std::optional<SDL_GPUPresentMode> previousDesiredMode;
    std::optional<GpuSync> effectiveSync;
    double refreshRateHz = kGpuAdaptiveDefaultRefreshHz;
    double averageMs = 0.0;
    int sampledFrames = 0;
    bool adaptiveTearing = false;
    bool loggedShaderFailure = false;
    bool loggedPresentFailure = false;

    ~Bridge() {
#if defined(ARIA_HAVE_GPU_SHADER)
        if (state) destroyState(state);
        if (shader) releaseShader(device, shader);
#endif
#if !defined(_WIN32)
        if (module) dlclose(module);
#endif
    }

    void Diagnostic(const char* operation) const {
        std::fprintf(stderr, "aria SDL_GPU %s: %s\n", operation,
                     error ? error() : "SDL3 API unavailable");
    }

    void UpdateRefreshRate() {
        refreshRateHz = kGpuAdaptiveDefaultRefreshHz;
        if (!getDisplayForWindow || !getCurrentDisplayMode || !window) return;
        const auto display = getDisplayForWindow(window);
        const auto* mode = display ? getCurrentDisplayMode(display) : nullptr;
        if (mode) refreshRateHz = GpuRefreshRateOrDefault(mode->refresh_rate);
    }

#if defined(ARIA_HAVE_GPU_SHADER)
    void LoadVideoShader(bool vulkan) {
        if (!createShader || !releaseShader || !createState || !destroyState || !setState || !pushUniforms) {
            Diagnostic("custom shader functions unavailable");
            return;
        }

        SDL_GPUShaderCreateInfo info{};
        info.code = vulkan ? kAriaGpuSpirv : kAriaGpuDxil;
        info.code_size = vulkan ? sizeof(kAriaGpuSpirv) : sizeof(kAriaGpuDxil);
        info.entrypoint = "main";
        info.format = vulkan ? SDL_GPU_SHADERFORMAT_SPIRV : SDL_GPU_SHADERFORMAT_DXIL;
        info.stage = SDL_GPU_SHADERSTAGE_FRAGMENT;
        info.num_samplers = 1;
        info.num_uniform_buffers = 1;
        shader = createShader(device, &info);
        if (!shader) {
            Diagnostic("creating video shader");
            return;
        }

        SDL_GPURenderStateCreateInfo settings{};
        settings.fragment_shader = shader;
        state = createState(renderer, &settings);
        if (!state) Diagnostic("creating renderer state");
    }
#endif
#endif
};

Sdl3GpuPresenter::Sdl3GpuPresenter() = default;
Sdl3GpuPresenter::~Sdl3GpuPresenter() = default;

bool Sdl3GpuPresenter::Attach(void* renderer, GpuBackend backend) {
#if defined(ARIA_HAVE_SDL3_GPU_BRIDGE)
    auto bridge = std::make_unique<Bridge>();
    if (!bridge->getDevice || !bridge->getDriver || !bridge->getWindow ||
        !bridge->supportsMode || !bridge->swapchain) {
        std::fprintf(stderr, "aria SDL_GPU requires the SDL 3.4 renderer API.\n");
        return false;
    }

    bridge->renderer = static_cast<SDL_Renderer*>(renderer);
    bridge->device = bridge->getDevice(bridge->renderer);
    if (!bridge->device) {
        bridge->Diagnostic("retrieving device");
        return false;
    }
    bridge->window = bridge->getWindow(bridge->renderer);
    const char* driver = bridge->getDriver(bridge->device);
    const bool d3d12 = driver && std::strcmp(driver, "direct3d12") == 0;
    const bool vulkan = driver && std::strcmp(driver, "vulkan") == 0;
    if (!bridge->window || (!d3d12 && !vulkan) ||
        (backend == GpuBackend::Direct3D12 && !d3d12) ||
        (backend == GpuBackend::Vulkan && !vulkan)) {
        std::fprintf(stderr, "aria SDL_GPU rejected device backend '%s'.\n", driver ? driver : "unknown");
        return false;
    }
    std::fprintf(stderr, "aria renderer=SDL_GPU gpu_backend=%s\n", driver);
    bridge->UpdateRefreshRate();
#if defined(ARIA_HAVE_GPU_SHADER)
    bridge->LoadVideoShader(vulkan);
#endif
    bridge_ = std::move(bridge);
    return true;
#else
    (void)renderer;
    (void)backend;
    return false;
#endif
}

void Sdl3GpuPresenter::Detach() {
    bridge_.reset();
}

std::optional<GpuSync> Sdl3GpuPresenter::EffectiveSync() const {
#if defined(ARIA_HAVE_SDL3_GPU_BRIDGE)
    return bridge_ ? bridge_->effectiveSync : std::nullopt;
#else
    return std::nullopt;
#endif
}

void Sdl3GpuPresenter::UpdateSync(GpuSync requested) {
#if defined(ARIA_HAVE_SDL3_GPU_BRIDGE)
    if (!bridge_) return;
    auto& b = *bridge_;
    const auto now = std::chrono::steady_clock::now();
    if (requested == GpuSync::Adaptive) {
        if (b.lastFrame != std::chrono::steady_clock::time_point{}) {
            const auto elapsedMs = std::chrono::duration<double, std::milli>(now - b.lastFrame).count();
            if (elapsedMs < 250) {
                b.averageMs = b.sampledFrames == 0 ? elapsedMs : (b.averageMs * 0.96 + elapsedMs * 0.04);
                if (++b.sampledFrames >= 120) {
                    b.UpdateRefreshRate();
                    const bool tearing = ShouldUseImmediateForAdaptive(
                        b.averageMs, b.refreshRateHz, b.adaptiveTearing);
                    b.adaptiveTearing = tearing;
                    b.sampledFrames = 0;
                }
            }
        }
        b.lastFrame = now;
    } else {
        b.lastFrame = {};
        b.sampledFrames = 0;
        b.adaptiveTearing = false;
    }

    SDL_GPUPresentMode mode = SDL_GPU_PRESENTMODE_VSYNC;
    if (requested == GpuSync::Immediate || (requested == GpuSync::Adaptive && b.adaptiveTearing))
        mode = SDL_GPU_PRESENTMODE_IMMEDIATE;
    else if (requested == GpuSync::Mailbox)
        mode = SDL_GPU_PRESENTMODE_MAILBOX;
    const bool changed = b.previousRequest != requested || b.previousDesiredMode != mode;
    if (!changed) return;
    const SDL_GPUPresentMode desiredMode = mode;

    if (!b.supportsMode(b.device, b.window, mode)) {
        std::fprintf(stderr, "aria SDL_GPU requested present mode unsupported; using VSync.\n");
        mode = SDL_GPU_PRESENTMODE_VSYNC;
    }
    if (!b.swapchain(b.device, b.window, SDL_GPU_SWAPCHAINCOMPOSITION_SDR, mode)) {
        if (!b.loggedPresentFailure) b.Diagnostic("changing swapchain present mode");
        b.loggedPresentFailure = true;
        return;
    }
    b.previousRequest = requested;
    b.previousDesiredMode = desiredMode;
    b.effectiveSync = mode == SDL_GPU_PRESENTMODE_IMMEDIATE ? GpuSync::Immediate :
        mode == SDL_GPU_PRESENTMODE_MAILBOX ? GpuSync::Mailbox : GpuSync::Vsync;
    b.loggedPresentFailure = false;
    const char* effective = mode == SDL_GPU_PRESENTMODE_IMMEDIATE ? "immediate" :
        mode == SDL_GPU_PRESENTMODE_MAILBOX ? "mailbox" : "vsync";
    std::fprintf(stderr, "aria gpu_present=%s adaptive=%s\n", effective,
                 requested == GpuSync::Adaptive ? "true" : "false");
#else
    (void)requested;
#endif
}

bool Sdl3GpuPresenter::BeginScene(const GpuVideoConfig& video, int sourceWidth, int sourceHeight,
                                 int outputWidth, int outputHeight) {
#if defined(ARIA_HAVE_GPU_SHADER)
    if (!bridge_ || !bridge_->state) return false;
    const bool custom = video.brightness != 1.0f || video.contrast != 1.0f ||
        video.saturation != 1.0f || video.gamma != 1.0f || video.temperature != 0.0f ||
        video.vignette != 0.0f || video.sharpness != 0.0f || video.gdapt != 0.0f || video.bloom != 0.0f ||
        video.displayEffect != GpuDisplayEffect::None ||
        (video.filter != GpuScaleFilter::Nearest && video.filter != GpuScaleFilter::Linear);
    if (!custom) return false;
    const std::array<float, 16> uniforms{
        video.brightness, video.contrast, video.saturation, video.gamma,
        video.temperature, video.vignette, video.sharpness, video.gdapt,
        video.bloom, float(video.displayEffect), float(video.filter), 0.0f,
        float(sourceWidth), float(sourceHeight), float(outputWidth), float(outputHeight),
    };
    auto& b = *bridge_;
    if (b.pushUniforms(b.state, 0, uniforms.data(), sizeof(uniforms)) && b.setState(b.renderer, b.state))
        return true;
    if (!b.loggedShaderFailure) b.Diagnostic("applying video shader");
    b.loggedShaderFailure = true;
#else
    (void)video;
    (void)sourceWidth;
    (void)sourceHeight;
    (void)outputWidth;
    (void)outputHeight;
#endif
    return false;
}

void Sdl3GpuPresenter::EndScene() {
#if defined(ARIA_HAVE_GPU_SHADER)
    if (bridge_ && bridge_->state) bridge_->setState(bridge_->renderer, nullptr);
#endif
}

} // namespace aria::graphics
