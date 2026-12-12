#pragma once

#include "config/config_system.hpp"
#include "graphics/gpu_viewport.hpp"
#include "graphics/sdl3_gpu_presenter.hpp"

#include <SDL.h>

#include <cstdio>
#include <cstring>
#include <string>

namespace aria::graphics {

inline SDL_Renderer* CreateGpuRenderer(SDL_Window* window, Uint32 flags, Sdl3GpuPresenter& presenter,
                                        GpuBackend backend) {
    int gpuIndex = -1;
    for (int i = 0; i < SDL_GetNumRenderDrivers(); ++i) {
        SDL_RendererInfo info{};
        if (SDL_GetRenderDriverInfo(i, &info) == 0 && info.name && std::strcmp(info.name, "gpu") == 0) {
            gpuIndex = i;
            break;
        }
    }
    if (gpuIndex < 0) {
        std::fprintf(stderr, "aria SDL_GPU renderer is unavailable; SDL2-compat with SDL 3.4 is required.\n");
        return nullptr;
    }

    const char* const hint = "SDL_GPU_DRIVER";
    const char* const requested = backend == GpuBackend::Direct3D12 ? "direct3d12" :
        backend == GpuBackend::Vulkan ? "vulkan" : nullptr;
    const char* const existing = SDL_GetHint(hint);
    const std::string previous = existing ? existing : "";
    if (requested) SDL_SetHintWithPriority(hint, requested, SDL_HINT_OVERRIDE);
    auto* renderer = SDL_CreateRenderer(window, gpuIndex, flags & ~SDL_RENDERER_PRESENTVSYNC);
    if (requested) {
#if SDL_VERSION_ATLEAST(2, 24, 0)
        if (previous.empty()) SDL_ResetHint(hint);
        else
#endif
            SDL_SetHintWithPriority(hint, previous.c_str(), SDL_HINT_OVERRIDE);
    }
    if (!renderer) {
        std::fprintf(stderr, "aria SDL_GPU renderer creation failed: %s\n", SDL_GetError());
        return nullptr;
    }
    if (presenter.Attach(renderer, backend)) return renderer;
    SDL_DestroyRenderer(renderer);
    return nullptr;
}

inline void PresentGpuScene(SDL_Renderer* renderer, SDL_Texture* texture, Sdl3GpuPresenter& presenter,
                            const GpuVideoConfig& video, int sourceWidth, int sourceHeight) {
    int width = 0, height = 0;
    if (SDL_GetRendererOutputSize(renderer, &width, &height) != 0 || width <= 0 || height <= 0)
        return;
    const auto viewport = FitGpuViewport(width, height, sourceWidth, sourceHeight, video);
    SDL_Rect destination{viewport.x, viewport.y, viewport.width, viewport.height};

    int logicalWidth = 0, logicalHeight = 0;
    SDL_Rect previous{};
    SDL_RenderGetLogicalSize(renderer, &logicalWidth, &logicalHeight);
    SDL_RenderGetViewport(renderer, &previous);
    SDL_RenderSetLogicalSize(renderer, 0, 0);
    SDL_RenderSetViewport(renderer, nullptr);

    presenter.UpdateSync(video.sync);
    const SDL_ScaleMode mode = video.filter == GpuScaleFilter::Nearest ?
        SDL_ScaleModeNearest : SDL_ScaleModeLinear;
    SDL_SetTextureScaleMode(texture, mode);
    const bool shader = presenter.BeginScene(video, sourceWidth, sourceHeight, viewport.width, viewport.height);
    SDL_RenderCopy(renderer, texture, nullptr, &destination);
    if (shader) presenter.EndScene();

    SDL_RenderSetLogicalSize(renderer, logicalWidth, logicalHeight);
    SDL_RenderSetViewport(renderer, &previous);
}

} // namespace aria::graphics
