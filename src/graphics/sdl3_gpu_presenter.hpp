#pragma once

#include "graphics/gpu_video_config.hpp"

#include <memory>
#include <optional>

namespace aria::graphics {

class Sdl3GpuPresenter {
public:
    Sdl3GpuPresenter();
    ~Sdl3GpuPresenter();
    Sdl3GpuPresenter(const Sdl3GpuPresenter&) = delete;
    Sdl3GpuPresenter& operator=(const Sdl3GpuPresenter&) = delete;

    bool Attach(void* renderer, GpuBackend backend);
    void Detach();
    void UpdateSync(GpuSync requested);
    // Reports the swapchain mode that SDL accepted. Adaptive resolves to the
    // current concrete mode (VSync, immediate, or mailbox).
    std::optional<GpuSync> EffectiveSync() const;
    bool BeginScene(const GpuVideoConfig& video, int sourceWidth, int sourceHeight,
                    int outputWidth, int outputHeight);
    void EndScene();

private:
    struct Bridge;
    std::unique_ptr<Bridge> bridge_;
};

} // namespace aria::graphics
