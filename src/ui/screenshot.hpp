#pragma once

#include <SDL.h>
#include <cstdio>
#include <ctime>
#include <string>
#include "ui/runtime_requests.hpp"

namespace aria::ui {

inline void CaptureScreenshot(SDL_Renderer* renderer) {
    int width = 0;
    int height = 0;
    if (SDL_GetRendererOutputSize(renderer, &width, &height) != 0 ||
        width <= 0 || height <= 0) {
        std::fprintf(stderr, "[aria] Screenshot size unavailable: %s\n", SDL_GetError());
        return;
    }

    SDL_Surface* image = SDL_CreateRGBSurfaceWithFormat(
        0, width, height, 32, SDL_PIXELFORMAT_ARGB8888);
    if (!image) {
        std::fprintf(stderr, "[aria] Screenshot allocation failed: %s\n", SDL_GetError());
        return;
    }
    const SDL_Rect rectangle{0, 0, width, height};
    if (SDL_RenderReadPixels(renderer, &rectangle, image->format->format,
                             image->pixels, image->pitch) != 0) {
        std::fprintf(stderr, "[aria] Screenshot capture failed: %s\n", SDL_GetError());
        SDL_FreeSurface(image);
        return;
    }

    char* directory = SDL_GetPrefPath("AriaRecomp", "Screenshots");
    if (!directory) {
        std::fprintf(stderr, "[aria] Screenshot directory unavailable: %s\n", SDL_GetError());
        SDL_FreeSurface(image);
        return;
    }

    // A wall-clock stamp plus the performance counter distinguishes
    // consecutive captures, including across runtime restarts.
    char filename[96];
    std::snprintf(filename, sizeof(filename), "aria-%lld-%llu.bmp",
                  static_cast<long long>(std::time(nullptr)),
                  static_cast<unsigned long long>(SDL_GetPerformanceCounter()));
    const std::string path = std::string(directory) + filename;
    SDL_free(directory);
    if (SDL_SaveBMP(image, path.c_str()) == 0)
        std::fprintf(stderr, "[aria] Screenshot saved: %s\n", path.c_str());
    else
        std::fprintf(stderr, "[aria] Screenshot write failed: %s\n", SDL_GetError());
    SDL_FreeSurface(image);
}

} // namespace aria::ui
