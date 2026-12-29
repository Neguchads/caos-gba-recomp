function(replace_once variable before after)
    string(FIND "${${variable}}" "${before}" pos)
    if(pos EQUAL -1)
        message(FATAL_ERROR "Aria F1 adapter: reviewed upstream anchor missing")
    endif()
    string(LENGTH "${before}" len)
    math(EXPR rest "${pos}+${len}")
    string(SUBSTRING "${${variable}}" "${rest}" -1 tail)
    string(FIND "${tail}" "${before}" duplicate)
    if(NOT duplicate EQUAL -1)
        message(FATAL_ERROR "Aria F1 adapter: upstream anchor is ambiguous")
    endif()
    string(REPLACE "${before}" "${after}" result "${${variable}}")
    set(${variable} "${result}" PARENT_SCOPE)
endfunction()

# Narrow source adapter for the reviewed GBARecomp host_window.cpp pin.
# Never edit the submodule or generated game code. Fail closed if the
# expected upstream source anchors drift. Output stays in the build tree.
function(aria_adapt_runtime_menu)
    set(upstream "${PROJECT_SOURCE_DIR}/third_party/gbarecomp/src/runtime/host_window.cpp")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${upstream}")
    file(READ "${upstream}" source)
    replace_once(source [=[#include "host_window.h"]=] [=[#include "host_window.h"
#include "ui/menu_hotkey.hpp"
#include "ui/menu_search.hpp"
#include "ui/menu_input_family.hpp"
#include "ui/screenshot.hpp"
#include "ui/focus_settings.hpp"
#include "ui/native_theme.hpp"
#include "ui/menu_home.hpp"
#include <atomic>]=])
    replace_once(source [=[    if (!ui) return false;
    if (e.type == SDL_KEYDOWN && e.key.keysym.scancode == SDL_SCANCODE_ESCAPE &&]=] [=[    if (!ui) return false;
    if ((e.type == SDL_KEYDOWN || e.type == SDL_KEYUP) &&
        e.key.keysym.scancode == SDL_SCANCODE_F1) {
        const auto mods = e.key.keysym.mod;
        const auto action = aria::ui::ResolveF1(e.type == SDL_KEYDOWN, e.key.repeat != 0,
            (mods & KMOD_CTRL) != 0, (mods & KMOD_SHIFT) != 0,
            (mods & KMOD_ALT) != 0, (mods & KMOD_GUI) != 0);
        if (action == aria::ui::F1Action::ToggleMenu) {
            aria::ui::ResetMenuSearch();
            if (recomp_runtime_ui_is_open(ui)) recomp_runtime_ui_close(ui);
            else recomp_runtime_ui_open(ui);
            return true;
        }
        // Modified shortcuts pass through only while the menu is closed.
        if (action == aria::ui::F1Action::Ignore || recomp_runtime_ui_is_open(ui)) return true;
        return false;
    }
    if (e.type == SDL_KEYDOWN && e.key.keysym.scancode == SDL_SCANCODE_ESCAPE &&]=])
    replace_once(source [=[            } else if (sym >= SDLK_F1 && sym <= SDLK_F9) {
                int slot = static_cast<int>(sym - SDLK_F1) + 1;]=] [=[            } else if (sym == SDLK_F1) {
#if defined(GBARECOMP_RUNTIME_UI)
                if (b->runtime_ui) {
                    const auto action = aria::ui::ResolveF1(true, false,
                        (mods & KMOD_CTRL) != 0, (mods & KMOD_SHIFT) != 0,
                        (mods & KMOD_ALT) != 0, (mods & KMOD_GUI) != 0);
                    if (action == aria::ui::F1Action::LoadSlotOne) ev.load_slot = 1;
                    if (action == aria::ui::F1Action::SaveSlotOne) ev.save_slot = 1;
                } else
#endif
                {
                    if (mods & KMOD_SHIFT) ev.save_slot = 1;
                    else ev.load_slot = 1;
                }
            } else if (sym >= SDLK_F2 && sym <= SDLK_F9) {
                int slot = static_cast<int>(sym - SDLK_F1) + 1;]=])
    replace_once(source [=[bool runtime_ui_event(RecompRuntimeUi* ui, const SDL_Event& e) {]=]
        [=[aria::ui::MenuInputFamily aria_pad_family(SDL_GameController* controller) {
    using aria::ui::MenuInputFamily;
#if SDL_VERSION_ATLEAST(2, 0, 14)
    if (controller) {
        switch (SDL_GameControllerGetType(controller)) {
            case SDL_CONTROLLER_TYPE_PS4:
            case SDL_CONTROLLER_TYPE_PS5: return MenuInputFamily::PlayStation;
            case SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_PRO: return MenuInputFamily::Nintendo;
            default: break;
        }
    }
#endif
    return MenuInputFamily::Xbox;
}

bool runtime_ui_event(RecompRuntimeUi* ui, const SDL_Event& e) {
    if (e.type == SDL_KEYDOWN || e.type == SDL_MOUSEBUTTONDOWN)
        aria::ui::menuInputFamily = aria::ui::MenuInputFamily::Keyboard;
    if (e.type == SDL_CONTROLLERBUTTONDOWN)
        aria::ui::menuInputFamily =
            aria_pad_family(SDL_GameControllerFromInstanceID(e.cbutton.which));]=])
    replace_once(source [=[    if (e.type != SDL_KEYDOWN && e.type != SDL_KEYUP &&
        e.type != SDL_CONTROLLERBUTTONDOWN && e.type != SDL_CONTROLLERBUTTONUP)
        return false;]=] [=[    if ((e.type == SDL_CONTROLLERBUTTONDOWN || e.type == SDL_CONTROLLERBUTTONUP) &&
        (e.cbutton.button == SDL_CONTROLLER_BUTTON_LEFTSHOULDER ||
         e.cbutton.button == SDL_CONTROLLER_BUTTON_RIGHTSHOULDER)) {
        if (recomp_runtime_ui_is_open(ui) && e.type == SDL_CONTROLLERBUTTONDOWN &&
            !ui->editing_text && !aria::ui::menuSearchOpen && ui->section_count) {
            const int direction = e.cbutton.button == SDL_CONTROLLER_BUTTON_RIGHTSHOULDER ? 1 : -1;
            const size_t next = static_cast<size_t>(
                (static_cast<int>(ui->section_index) + direction +
                 static_cast<int>(ui->section_count)) % static_cast<int>(ui->section_count));
            recomp_runtime_ui_enter_section(ui, next);
        }
        return recomp_runtime_ui_is_open(ui);
    }
    if (e.type != SDL_KEYDOWN && e.type != SDL_KEYUP &&
        e.type != SDL_CONTROLLERBUTTONDOWN && e.type != SDL_CONTROLLERBUTTONUP)
        return false;]=])
    replace_once(source [=[    if (mapped && recomp_runtime_ui_is_open(ui))
        recomp_runtime_ui_handle_input(ui, input, pressed, repeat);]=]
        [=[    if (mapped && recomp_runtime_ui_is_open(ui)) {
        if (aria::ui::HandleDawnHomeInput(ui, input, pressed, repeat)) return true;
        recomp_runtime_ui_handle_input(ui, input, pressed, repeat);
    }]=])
    replace_once(source [=[    // Build the GBA KEYINPUT value from current keyboard state]=]
        [=[#if defined(GBARECOMP_RUNTIME_UI)
    if (b->runtime_ui && recomp_runtime_ui_is_open(b->runtime_ui)) {
        for (size_t bit = 0; bit < aria::ui::gameplayKeyNames.size(); ++bit)
            aria::ui::gameplayKeyNames[bit] = SDL_GetScancodeName(b->bind_sc[bit]);
        aria::ui::gameplayPadFamily = aria_pad_family(b->controller);
#ifdef SDL_HINT_GAMECONTROLLER_USE_BUTTON_LABELS
        aria::ui::nintendoPadUsesLabels =
            SDL_GetHintBoolean(SDL_HINT_GAMECONTROLLER_USE_BUTTON_LABELS, SDL_TRUE);
#endif
    }
#endif
    // Build the GBA KEYINPUT value from current keyboard state]=])
    replace_once(source [=[#include "recomp_runtime_ui.h"]=]
        [=[#include "recomp_runtime_ui.h"
#include "recomp_runtime_ui_internal.h"]=])
    replace_once(source [=[    ImGui::StyleColorsDark();]=]
        [=[    ImGui::StyleColorsDark();
    aria::ui::LoadDawnMenuFonts(io);]=])
    replace_once(source [=[    if (recomp_runtime_ui_wants_text_input(ui)) return true;]=]
        [=[    if (recomp_runtime_ui_wants_text_input(ui)) {
        if (e.type == SDL_KEYDOWN || e.type == SDL_KEYUP) return true;
        if (e.type == SDL_CONTROLLERBUTTONDOWN || e.type == SDL_CONTROLLERBUTTONUP) {
            if (e.cbutton.button == SDL_CONTROLLER_BUTTON_B && e.type == SDL_CONTROLLERBUTTONDOWN)
                ui->editing_text = 0;
            if (e.cbutton.button != SDL_CONTROLLER_BUTTON_GUIDE) return true;
        }
    }]=])
    replace_once(source [=[    // A focused text field owns the keyboard.]=] [=[    // Ctrl+F opens the optional search view without taking space from
    // the default CDOS-style Home layout.
    if (recomp_runtime_ui_is_open(ui)) {
        using aria::ui::SearchNavigation;
        const bool keyboard = e.type == SDL_KEYDOWN || e.type == SDL_KEYUP;
        const bool pad = e.type == SDL_CONTROLLERBUTTONDOWN || e.type == SDL_CONTROLLERBUTTONUP;
        const bool guide = pad && e.cbutton.button == SDL_CONTROLLER_BUTTON_GUIDE;
        const bool back = (e.type == SDL_KEYDOWN && !e.key.repeat &&
                           e.key.keysym.scancode == SDL_SCANCODE_ESCAPE) ||
                          (e.type == SDL_CONTROLLERBUTTONDOWN &&
                           e.cbutton.button == SDL_CONTROLLER_BUTTON_B);
        if (e.type == SDL_KEYDOWN && !e.key.repeat &&
            e.key.keysym.scancode == SDL_SCANCODE_F && (e.key.keysym.mod & KMOD_CTRL)) {
            aria::ui::OpenMenuSearch();
            return true;
        }
        if (aria::ui::menuSearchOpen) {
            if (back || (guide && e.type == SDL_CONTROLLERBUTTONDOWN)) {
                aria::ui::ResetMenuSearch();
                return true;
            }
            if (keyboard || (pad && !guide)) return true;
        } else if (keyboard || (pad && !guide)) {
            if (aria::ui::ConsumeSearchNavigation(aria::ui::menuSearchQuery,
                    back ? SearchNavigation::Back : SearchNavigation::Card)) return true;
        }
    }
    // Search text owns keyboard events, not the game or menu navigation.
    if (recomp_runtime_ui_is_open(ui) && ImGui::GetCurrentContext() &&
        ImGui::GetIO().WantTextInput &&
        (e.type == SDL_KEYDOWN || e.type == SDL_KEYUP)) return true;
    // A focused text field owns the keyboard.]=])
    replace_once(source [=[#include <SDL.h>]=] [=[#include <SDL.h>
#include "input/sdl_gameplay_bindings.hpp"
#if defined(ARIA_HAVE_SDL3_GPU_BRIDGE)
#include "graphics/sdl_gpu_host.hpp"
#endif]=])
    replace_once(source [=[#include "recomp_runtime_ui.h"]=]
        [=[#include "recomp_runtime_ui.h"
#include "recomp_runtime_ui_internal.h"]=])
    replace_once(source [=[void runtime_imgui_render(Backend* b) {]=]
        [=[bool aria_controls_active(const RecompRuntimeUi* ui) {
    return recomp_runtime_ui_is_open(ui) && ui->in_section &&
           ui->section_index < ui->section_count &&
           std::strcmp(ui->sections[ui->section_index], "Controls") == 0;
}

void runtime_imgui_render(Backend* b) {]=])
    replace_once(source [=[    ImGui_ImplSDLRenderer2_NewFrame();]=]
        [=[    auto& controls_io = ImGui::GetIO();
    const auto navigation = ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableGamepad;
    if (aria_controls_active(b->runtime_ui) && !aria::ui::controlCapture &&
        (!b->controller || b->controls_pad_release == SDL_CONTROLLER_BUTTON_INVALID ||
         !SDL_GameControllerGetButton(b->controller, b->controls_pad_release))) {
        controls_io.ConfigFlags |= navigation;
    } else {
        controls_io.ConfigFlags &= ~navigation;
    }
    ImGui_ImplSDLRenderer2_NewFrame();]=])
    replace_once(source [=[    RecompRuntimeUi* runtime_ui = nullptr;]=]
        [=[    RecompRuntimeUi* runtime_ui = nullptr;
    SDL_GameControllerButton controls_pad_release = SDL_CONTROLLER_BUTTON_INVALID;]=])
    replace_once(source [=[        if (b->runtime_imgui_ready) {
            ImGui::SetCurrentContext(b->runtime_imgui_context);
            ImGui_ImplSDL2_ProcessEvent(&e);
        }
        if (runtime_ui_event(b->runtime_ui, e)) continue;]=]
        [=[        if (aria_controls_active(b->runtime_ui)) {
            const SDL_Event capture = aria::ui::controlCapture && e.type == SDL_MOUSEBUTTONDOWN
                ? aria::input::WindowMouseCaptureEvent(e, b->renderer) : e;
            if (aria::input::CaptureControlEvent(capture, b->controller ? b->controller_id : -1)) {
                if (e.type == SDL_CONTROLLERBUTTONDOWN && b->controller && e.cbutton.which == b->controller_id)
                    b->controls_pad_release = static_cast<SDL_GameControllerButton>(e.cbutton.button);
                continue;
            }
        } else {
            aria::ui::controlCapture.reset();
        }
        if (b->runtime_imgui_ready) {
            ImGui::SetCurrentContext(b->runtime_imgui_context);
            ImGui_ImplSDL2_ProcessEvent(&e);
        }
        if (aria_controls_active(b->runtime_ui)) {
            const bool keyboard = e.type == SDL_KEYDOWN || e.type == SDL_KEYUP;
            const bool gamepad = e.type == SDL_CONTROLLERBUTTONDOWN || e.type == SDL_CONTROLLERBUTTONUP;
            if (keyboard && e.key.keysym.scancode != SDL_SCANCODE_ESCAPE &&
                e.key.keysym.scancode != SDL_SCANCODE_F1) continue;
            if (gamepad && e.cbutton.button != SDL_CONTROLLER_BUTTON_B &&
                e.cbutton.button != SDL_CONTROLLER_BUTTON_GUIDE) continue;
        }
        if (runtime_ui_event(b->runtime_ui, e)) continue;]=])

    replace_once(source [=[    // SDL's standard controller vocabulary maps naturally to the ten GBA
    // inputs. Keyboard and controller are additive so either can be used at
    // any time, including while testing motion.
    if (b->controller && SDL_GameControllerGetAttached(b->controller)) {
        const struct {
            int bit;
            SDL_GameControllerButton button;
        } pad_map[] = {
            {0, SDL_CONTROLLER_BUTTON_A},
            {1, SDL_CONTROLLER_BUTTON_B},
            {2, SDL_CONTROLLER_BUTTON_BACK},
            {3, SDL_CONTROLLER_BUTTON_START},
            {4, SDL_CONTROLLER_BUTTON_DPAD_RIGHT},
            {5, SDL_CONTROLLER_BUTTON_DPAD_LEFT},
            {6, SDL_CONTROLLER_BUTTON_DPAD_UP},
            {7, SDL_CONTROLLER_BUTTON_DPAD_DOWN},
            {8, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER},
            {9, SDL_CONTROLLER_BUTTON_LEFTSHOULDER},
        };
        for (const auto& binding : pad_map) {
            if (SDL_GameControllerGetButton(b->controller, binding.button))
                keys &= static_cast<uint16_t>(~(1u << binding.bit));
        }
    }
]=] [=[]=])

    replace_once(source [=[    SDL_Renderer* renderer = nullptr;]=] [=[    SDL_Renderer* renderer = nullptr;
    std::atomic<bool> focus_muted{false};
#if defined(ARIA_HAVE_SDL3_GPU_BRIDGE)
    aria::graphics::Sdl3GpuPresenter gpu;
    bool gpu_active = false;
#endif]=])
    replace_once(source [=[    b->renderer = SDL_CreateRenderer(b->window, -1, renderer_flags);]=] [=[
#if defined(ARIA_HAVE_SDL3_GPU_BRIDGE)
    const auto& video = aria::config::ConfigSystem::Get().GetConfig().gpuVideo;
    using aria::graphics::GpuBackend;
    if (video.backend != GpuBackend::Legacy) {
        b->renderer = aria::graphics::CreateGpuRenderer(b->window, renderer_flags, b->gpu, video.backend);
        b->gpu_active = b->renderer != nullptr;
        if (!b->gpu_active && video.backend != GpuBackend::Auto) {
            std::fprintf(stderr, "host_window: requested SDL_GPU backend could not start.\n");
            SDL_DestroyWindow(b->window);
            delete b;
            return false;
        }
    }
#endif
    if (!b->renderer) b->renderer = SDL_CreateRenderer(b->window, -1, renderer_flags);]=])
    replace_once(source [=[    if (b->renderer)  SDL_DestroyRenderer(b->renderer);]=] [=[
#if defined(ARIA_HAVE_SDL3_GPU_BRIDGE)
    b->gpu.Detach();
#endif
    if (b->renderer)  SDL_DestroyRenderer(b->renderer);]=])
    string(REPLACE [=[        SDL_DestroyRenderer(b->renderer);]=] [=[
#if defined(ARIA_HAVE_SDL3_GPU_BRIDGE)
        b->gpu.Detach();
#endif
        SDL_DestroyRenderer(b->renderer);]=] source "${source}")
    replace_once(source [=[    SDL_UpdateTexture(b->texture, nullptr, rgb888, b->base_w * 3);
    SDL_SetRenderDrawColor(b->renderer, 7, 11, 20, 255);
    SDL_RenderClear(b->renderer);]=] [=[    SDL_UpdateTexture(b->texture, nullptr, rgb888, b->base_w * 3);
    SDL_SetRenderDrawColor(b->renderer, 7, 11, 20, 255);
    SDL_RenderClear(b->renderer);
#if defined(ARIA_HAVE_SDL3_GPU_BRIDGE)
    if (b->gpu_active) {
        const auto& video = aria::config::ConfigSystem::Get().GetConfig().gpuVideo;
        aria::graphics::PresentGpuScene(b->renderer, b->texture, b->gpu, video, b->base_w, b->base_h);
    } else
#endif
    {]=])
    replace_once(source [=[    render_touch_controls(b);
#if defined(GBARECOMP_RUNTIME_UI)
    runtime_imgui_render(b);]=] [=[    }
    render_touch_controls(b);
#if defined(GBARECOMP_RUNTIME_UI)
    runtime_imgui_render(b);]=])
    replace_once(source [=[    // MC-WS-002: time the present itself]=]
        [=[    if (aria::ui::ConsumeScreenshotRequest())
        aria::ui::CaptureScreenshot(b->renderer);
    // MC-WS-002: time the present itself]=])
    replace_once(source [=[    while (SDL_PollEvent(&e)) {
#if defined(GBARECOMP_RUNTIME_UI)
        const bool finger_event]=]
        [=[    if (aria::ui::ConsumeRuntimeQuitRequest()) {
        SDL_Event quit_event{};
        quit_event.type = SDL_QUIT;
        SDL_PushEvent(&quit_event);
    }
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_KEYDOWN && e.key.keysym.scancode == SDL_SCANCODE_F12) {
            if (!e.key.repeat) aria::ui::RequestScreenshot();
            continue;
        }
#if defined(GBARECOMP_RUNTIME_UI)
        const bool finger_event]=])
    replace_once(source [=[        rab_pull(&b->bridge, reinterpret_cast<int16_t*>(stream), frames);
        SDL_UnlockMutex(b->audio_mtx);]=]
        [=[        rab_pull(&b->bridge, reinterpret_cast<int16_t*>(stream), frames);
        SDL_UnlockMutex(b->audio_mtx);
        if (b->focus_muted.load(std::memory_order_relaxed)) SDL_memset(stream, 0, len);]=])
    replace_once(source [=[    if (b->audio_dev == 0) return;

    // Volume]=] [=[    if (b->audio_dev == 0) return;
    if (b->audio_direct && b->focus_muted.load(std::memory_order_relaxed)) return;

    // Volume]=])

    replace_once(source [=[    const Uint8* ks = SDL_GetKeyboardState(nullptr);
    uint16_t keys = 0x03FFu;  // all released
    for (int bit = 0; bit < 10; ++bit) {
        SDL_Scancode sc = b->bind_sc[bit];
        if (sc != SDL_SCANCODE_UNKNOWN && ks[sc])
            keys &= static_cast<uint16_t>(~(1u << bit));
    }]=]
        [=[    aria::ui::windowHasFocus = (SDL_GetWindowFlags(b->window) & SDL_WINDOW_INPUT_FOCUS) != 0;
    const bool mute = !aria::ui::windowHasFocus && aria::ui::focusSettings.mute;
    const bool previously_muted = b->focus_muted.exchange(mute, std::memory_order_relaxed);
    if (mute && !previously_muted && b->audio_dev && b->audio_direct)
        SDL_ClearQueuedAudio(b->audio_dev);
    using namespace aria::input;
    auto& controls = aria::config::ConfigSystem::Get().GetConfig().controls;
    const auto legacy = DefaultGameplayBindings(b->bind_sc);
    auto* controller = b->controller && SDL_GameControllerGetAttached(b->controller) ? b->controller : nullptr;
#if defined(GBARECOMP_RUNTIME_UI)
    if (aria_controls_active(b->runtime_ui)) {
        ApplyControlsCommand(kDefaultBinds, controls.customized ? controls.gameplayBindings : legacy);
        RefreshControlsPreview(controls.customized ? controls.gameplayBindings : legacy, controller);
    } else {
        aria::ui::controlCapture.reset();
        aria::ui::controlsSaveFailed = false;
    }
#endif
    const auto& bindings = controls.customized ? controls.gameplayBindings : legacy;
    int keyboard_count = 0;
    const Uint8* ks = SDL_GetKeyboardState(&keyboard_count);
    const Uint32 mouse = SDL_GetMouseFocus() == b->window ? SDL_GetMouseState(nullptr, nullptr) : 0;
    uint16_t keys = PollGameplayButtons(bindings, ks, keyboard_count, mouse, controller);
    if (controller && controls.analogToDpad)
        keys = ApplyAnalogDirections(keys, SDL_GameControllerGetAxis(controller, SDL_CONTROLLER_AXIS_LEFTX),
                                     SDL_GameControllerGetAxis(controller, SDL_CONTROLLER_AXIS_LEFTY),
                                     controls.analogDeadzone);]=])
    file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/aria_host_window.cpp"
        CONTENT "${source}" @ONLY)
    set_source_files_properties("${upstream}" TARGET_DIRECTORY gbarecomp_runtime
        PROPERTIES HEADER_FILE_ONLY TRUE)
    target_sources(gbarecomp_runtime PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/aria_host_window.cpp")
    target_include_directories(gbarecomp_runtime PRIVATE
        "${PROJECT_SOURCE_DIR}/src" "${PROJECT_SOURCE_DIR}/third_party/gbarecomp/src/runtime")
    message(STATUS "Aria F1 native menu adapter enabled")
endfunction()

# Route SRAM actions from the SDL menu to the emulation thread. The menu's
# callbacks run on the host event loop; SaveBus reads/writes happen only at the
# runtime's clean frame boundary. This source adapter keeps the pinned
# third-party checkout untouched and fails closed when its anchors move.
function(aria_adapt_runtime_sram)
    set(upstream "${PROJECT_SOURCE_DIR}/third_party/gbarecomp/src/runtime/runtime.cpp")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${upstream}")
    file(READ "${upstream}" source)
    replace_once(source [=[#if defined(GBARECOMP_RUNTIME_UI)
#include "recomp_runtime_ui.h"
#endif]=] [=[#if defined(GBARECOMP_RUNTIME_UI)
#include "recomp_runtime_ui.h"
#include "core/save_runtime_bridge.hpp"
#include "ui/focus_settings.hpp"
#include "ui/save_transfer_status.hpp"
#endif]=])
    replace_once(source [=[#define GBARECOMP_UI_KEY_STATE_SLOT "system.state_slot"]=]
        [=[#define GBARECOMP_UI_KEY_STATE_SLOT "system.state_slot"
#define GBARECOMP_UI_KEY_STATE_SLOT_MASK "system.state_slot_mask"
#define GBARECOMP_UI_KEY_SRAM_BACKUP "aria.sram.backup"
#define GBARECOMP_UI_KEY_SRAM_IMPORT "aria.sram.import"
#define GBARECOMP_UI_KEY_SRAM_EXPORT "aria.sram.export"]=])
    replace_once(source [=[    int pending_save_slot = 0;
    int pending_load_slot = 0;]=]
        [=[    int pending_save_slot = 0;
    int pending_load_slot = 0;
    std::mutex transfer_mutex;
    int pending_sram_action = 0;
    std::string pending_sram_path;
    std::string rom_path;]=])
    replace_once(source [=[    else if (std::strcmp(item->key, GBARECOMP_UI_KEY_STATE_SLOT) == 0) *out = c->state_slot;]=]
        [=[    else if (std::strcmp(item->key, GBARECOMP_UI_KEY_STATE_SLOT) == 0) *out = c->state_slot;
    else if (std::strcmp(item->key, GBARECOMP_UI_KEY_STATE_SLOT_MASK) == 0) {
        int mask = 0;
        if (!c->rom_path.empty()) {
            for (int slot = 1; slot <= c->state_slot_count; ++slot) {
                auto path = std::filesystem::path(c->rom_path);
                path.replace_extension(".state" + std::to_string(slot));
                std::error_code ec;
                if (std::filesystem::is_regular_file(path, ec) && !ec)
                    mask |= 1 << (slot - 1);
            }
        }
        *out = mask;
    }]=])
    replace_once(source [=[    if (!c || !item) return 0;
    if (std::strcmp(item->key, RECOMP_RUNTIME_UI_KEY_RESUME) == 0) {]=]
        [=[    if (!c || !item) return 0;
    int transfer_action = 0;
    if (std::strcmp(item->key, GBARECOMP_UI_KEY_SRAM_BACKUP) == 0)
        transfer_action = ARIA_SRAM_BACKUP;
    else if (std::strcmp(item->key, GBARECOMP_UI_KEY_SRAM_IMPORT) == 0)
        transfer_action = ARIA_SRAM_IMPORT;
    else if (std::strcmp(item->key, GBARECOMP_UI_KEY_SRAM_EXPORT) == 0)
        transfer_action = ARIA_SRAM_EXPORT;
    if (transfer_action) {
        char path[1024]{};
        if (transfer_action != ARIA_SRAM_BACKUP &&
            (!c->opts || !c->opts->ui_get_text ||
             !c->opts->ui_get_text("aria.sram.path", path, sizeof(path)) || !path[0])) {
            aria::ui::SetSaveTransferStatus("Choose a .sav file first.");
            return 0;
        }
        {
            std::lock_guard lock(c->transfer_mutex);
            c->pending_sram_action = transfer_action;
            c->pending_sram_path = path;
        }
        recomp_runtime_ui_close(c->ui);
        return 1;
    }
    if (std::strcmp(item->key, RECOMP_RUNTIME_UI_KEY_RESUME) == 0) {]=])
    replace_once(source [=[    if (std::strcmp(item->key, RECOMP_RUNTIME_UI_KEY_WINDOW_SCALE) == 0)
        return c->window->fullscreen() == 0;]=]
        [=[    if (std::strcmp(item->key, RECOMP_RUNTIME_UI_KEY_WINDOW_SCALE) == 0)
        return c->window->fullscreen() == 0;
    if (std::strcmp(item->key, RECOMP_RUNTIME_UI_KEY_LOAD_STATE) == 0) {
        if (c->rom_path.empty()) return 0;
        auto path = std::filesystem::path(c->rom_path);
        path.replace_extension(".state" + std::to_string(c->state_slot));
        std::error_code ec;
        return std::filesystem::is_regular_file(path, ec) && !ec;
    }]=])
    replace_once(source [=[        runtime_ui_context.window = &win;]=]
        [=[        runtime_ui_context.window = &win;
        runtime_ui_context.rom_path = args.rom;]=])
    replace_once(source [=[        if (runtime_ui_context.pending_load_slot) {
            ev.load_slot = runtime_ui_context.pending_load_slot;
            runtime_ui_context.pending_load_slot = 0;
        }
]=] [=[        if (runtime_ui_context.pending_load_slot) {
            ev.load_slot = runtime_ui_context.pending_load_slot;
            runtime_ui_context.pending_load_slot = 0;
        }
        int sram_action = 0;
        std::string sram_path;
        {
            std::lock_guard lock(runtime_ui_context.transfer_mutex);
            sram_action = runtime_ui_context.pending_sram_action;
            runtime_ui_context.pending_sram_action = 0;
            sram_path = std::move(runtime_ui_context.pending_sram_path);
            runtime_ui_context.pending_sram_path.clear();
        }
        if (sram_action) {
            if (!bus.save().sram_enabled()) {
                aria::ui::SetSaveTransferStatus(
                    "SRAM transfer unavailable: this game does not use SRAM.");
            } else {
                const auto live = bus.save().sram_bytes();
                std::vector<uint8_t> imported(live.size());
                char transfer_status[512]{};
                const int ok = aria_sram_transfer(
                    sram_action, sram_path.c_str(), args.save_path.c_str(),
                    live.data(), live.size(),
                    sram_action == ARIA_SRAM_IMPORT ? imported.data() : nullptr,
                    sram_action == ARIA_SRAM_IMPORT ? imported.size() : 0,
                    transfer_status, sizeof(transfer_status));
                if (ok && sram_action == ARIA_SRAM_IMPORT) {
                    if (!bus.save().load_sram_bytes(imported.data(), imported.size())) {
                        std::snprintf(transfer_status, sizeof(transfer_status),
                                      "SRAM import committed but could not update live memory.");
                    } else if (!flush_save()) {
                        std::snprintf(transfer_status, sizeof(transfer_status),
                                      "SRAM imported, but the active save could not be flushed.");
                    }
                }
                aria::ui::SetSaveTransferStatus(transfer_status);
            }
        }
]=])
    replace_once(source [=[        while (host_paused && !host_quit && args.window) {]=]
        [=[        while ((host_paused
#if defined(GBARECOMP_RUNTIME_UI)
               || aria::ui::PauseForFocus()
#endif
               ) && !host_quit && args.window) {]=])
    file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/aria_runtime.cpp"
        CONTENT "${source}" @ONLY)
    set_source_files_properties("${upstream}" TARGET_DIRECTORY gbarecomp_runtime
        PROPERTIES HEADER_FILE_ONLY TRUE)
    target_sources(gbarecomp_runtime PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/aria_runtime.cpp")
    target_include_directories(gbarecomp_runtime PRIVATE "${PROJECT_SOURCE_DIR}/src")
    message(STATUS "Aria SRAM menu bridge enabled")
endfunction()

# Keep the standard row callbacks and use a fixed navigation order for Aria.
function(aria_adapt_menu_catalog target root)
    set(upstream "${root}/src/common/recomp_runtime_settings.c")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${upstream}")
    file(READ "${upstream}" source)
    replace_once(source [=[#include "recomp_runtime_ui_internal.h"]=]
        [=[#include "recomp_runtime_ui_internal.h"
#include "ui/menu_tabs.h"]=])
    replace_once(source [=[    RecompRuntimeUiConfig menu = standard->menu;]=]
        [=[    for (size_t i = 0; i < count; ++i)
        items[i].section = aria_menu_tab(items[i].section, items[i].key);
    RecompRuntimeUiConfig menu = standard->menu;]=])
    replace_once(source [=[    ui->owned_items = items;]=] [=[    ui->owned_items = items;
    const size_t tab_count = sizeof(aria_menu_tabs) / sizeof(aria_menu_tabs[0]);
    const char **tabs = (const char **)realloc(ui->sections, sizeof(*tabs) * tab_count);
    if (!tabs) {
        ui->owned_view_choices = view_choices;
        ui->owned_view_values = view_values;
        recomp_runtime_ui_destroy(ui);
        return NULL;
    }
    memcpy(tabs, aria_menu_tabs, sizeof(aria_menu_tabs));
    ui->sections = tabs;
    ui->section_count = tab_count;]=])
    file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/aria_runtime_settings.c"
         CONTENT "${source}" @ONLY)
    set_source_files_properties("${upstream}" TARGET_DIRECTORY ${target}
        PROPERTIES HEADER_FILE_ONLY TRUE)
    target_sources(${target} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/aria_runtime_settings.c")
endfunction()

# Adapt the actual pinned ImGui renderer, not an outer ImGui style stack:
# upstream pushes its own style inside recomp_runtime_ui_render_imgui().
function(aria_adapt_ui_renderer target root)
    set(upstream "${root}/src/common/backends/imgui/runtime_ui_imgui.cpp")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${upstream}")
    file(READ "${upstream}" source)
    replace_once(source [=[#include "launcher_theme.h"]=] [=[#include "launcher_theme.h"
#include "ui/native_theme.hpp"
#include "ui/gameplay_controls_panel.hpp"
#include "ui/aria_i18n.hpp"
#include "ui/menu_glyphs.hpp"
#include "ui/menu_search.hpp"
#include "ui/menu_home.hpp"
#include <string>]=])
    replace_once(source [=[namespace {]=] [=[namespace {
bool aria_menu_portuguese = false;
const char* aria_text(const char* text) {
    return aria::ui::MenuText(aria_menu_portuguese, text);
}]=])
    replace_once(source [=[            const char *accept = ui->config.accept_label
                                     ? ui->config.accept_label : "Select";
            const char *back = ui->config.back_label
                                   ? ui->config.back_label : "Back";
            ImGui::TextDisabled(
                "%s  Select    %s  Back    D-pad / Arrows  Navigate",
                accept, back);]=] [=[            aria::ui::DrawMenuFooter(
                aria::ui::menuInputFamily, aria_menu_portuguese);]=])
    replace_once(source [=[        value_text(ui, item, value, sizeof(value));]=]
        [=[        value_text(ui, item, value, sizeof(value));
        if (item->type != RECOMP_RUNTIME_UI_TEXT) {
            const char* localized = aria_text(value);
            if (localized != value) std::snprintf(value, sizeof(value), "%s", localized);
        }]=])
    replace_once(source [=[buf[0] ? buf : "(not set)"]=]
        [=[buf[0] ? buf : aria_text("(not set)")]=])
    replace_once(source [=[ImGui::TextUnformatted(ui->status);]=]
        [=[ImGui::TextUnformatted(aria_text(ui->status));]=])
    replace_once(source [=[const char *close_label = "Resume";]=]
        [=[const char *close_label = aria_text("Resume");]=])
    replace_once(source [=[        ImGui::SameLine();
        const char *close_label = aria_text("Resume");
        const float close_w = touch_friendly
            ? std::max(320.0f, ImGui::CalcTextSize(close_label).x +
                                   theme.spacing_lg * 2.0f)
            : ImGui::CalcTextSize(close_label).x + theme.spacing_lg * 2.0f;
        ImGui::SetCursorPosX(ImGui::GetWindowWidth() -
                             ImGui::GetStyle().WindowPadding.x - close_w);
        if (ImGui::Button(close_label, ImVec2(close_w, close_h)))
            recomp_runtime_ui_close(ui);]=]
        [=[        if (touch_friendly) {
            ImGui::SameLine();
            const char *close_label = aria_text("Resume");
            const float close_w = std::max(320.0f, ImGui::CalcTextSize(close_label).x +
                                                   theme.spacing_lg * 2.0f);
            ImGui::SetCursorPosX(ImGui::GetWindowWidth() -
                                 ImGui::GetStyle().WindowPadding.x - close_w);
            if (ImGui::Button(close_label, ImVec2(close_w, close_h)))
                recomp_runtime_ui_close(ui);
        }]=])
    replace_once(source [=[ImGui::TextDisabled("Tap a section or setting");]=]
        [=[ImGui::TextDisabled("%s", aria_text("Tap a section or setting"));]=])
    replace_once(source [=[    LauncherTheme theme = launcher_theme_by_name(ui->config.theme);]=]
        [=[    LauncherTheme theme = launcher_theme_by_name(ui->config.theme);
    int theme_variant = 0;
    int language = 0;
    for (size_t s = 0; s < ui->section_count; ++s) {
        for (size_t row = 0; row < recomp_runtime_ui_section_item_count(ui, s); ++row) {
            const auto* item = recomp_runtime_ui_section_item(ui, s, row);
            if (item && item->key && std::strcmp(item->key, aria::ui::kMenuLanguageKey) == 0)
                recomp_runtime_ui_current_value(ui, item, &language);
            if (item && item->key && std::strcmp(item->key, "display.menu_theme") == 0)
                recomp_runtime_ui_current_value(ui, item, &theme_variant);
        }
    }
    aria_menu_portuguese = language == 1;
    aria::ui::ApplyNativeMenuTheme(theme, theme_variant);]=])
    replace_once(source [=[    const float margin = touch_friendly
        ? std::max(20.0f, short_axis * 0.025f)
        : 24.0f;
    const float max_width = touch_friendly ? display.x : 780.0f;
    const float max_height = touch_friendly ? display.y : 680.0f;
    const float width = display.x - margin * 2.0f < max_width
                            ? display.x - margin * 2.0f
                            : max_width;
    const float height = display.y - margin * 2.0f < max_height
                             ? display.y - margin * 2.0f
                             : max_height;]=]
        [=[    const float margin_x = touch_friendly
        ? std::max(20.0f, short_axis * 0.025f)
        : (theme_variant == 0 ? std::max(16.0f, display.x * 0.04f) : 24.0f);
    const float margin_y = touch_friendly
        ? std::max(20.0f, short_axis * 0.025f)
        : (theme_variant == 0 ? std::max(16.0f, display.y * 0.04f) : 24.0f);
    const float max_width = touch_friendly ? display.x
                                           : (theme_variant == 0 ? 1120.0f : 780.0f);
    const float max_height = touch_friendly ? display.y
                                            : (theme_variant == 0 ? 760.0f : 680.0f);
    const float width = std::min(max_width,
                                 std::max(1.0f, display.x - margin_x * 2.0f));
    const float height = std::min(max_height,
                                  std::max(1.0f, display.y - margin_y * 2.0f));]=])
    replace_once(source [=[    ImGui::GetBackgroundDrawList()->AddRectFilled(
        ImVec2(0.0f, 0.0f), display, IM_COL32(0, 0, 0, 150));]=] [=[]=])
    replace_once(source [=[    const bool wide = width >= (touch_friendly ? 900.0f : 640.0f);]=]
        [=[    const bool wide = theme_variant == 0 ||
        width >= (touch_friendly ? 900.0f : 640.0f);]=])
    replace_once(source [=[        ImGui::PushStyleColor(ImGuiCol_Text, col(theme.accent2));
        ImGui::TextUnformatted(ui->config.title ? ui->config.title : "Settings");
        ImGui::PopStyleColor();]=]
        [=[        const float header_scale = 1.0f;
        ImGui::SetWindowFontScale(1.08f);
        ImGui::PushStyleColor(ImGuiCol_Text,
            theme_variant == 0 ? ImVec4(.95f,.28f,.36f,1.0f) : col(theme.accent2));
        ImGui::TextUnformatted("CASTLEVANIA");
        ImGui::PopStyleColor();
        ImGui::SameLine(0.0f, 8.0f);
        ImGui::TextDisabled("%s", aria_text("· Static AOT recompile · Castlevania: Aria of Sorrow"));
        ImGui::SetWindowFontScale(header_scale);]=])
    replace_once(source [=[    push_runtime_style(theme, touch_friendly);]=]
        [=[    push_runtime_style(theme, touch_friendly);
    const bool aria_dawn_style =
        aria::ui::PushDawnOfSorrowMenuStyle(theme_variant, theme);]=])
    replace_once(source [=[    ImGui::End();
    pop_runtime_style();]=]
        [=[    ImGui::End();
    aria::ui::PopDawnOfSorrowMenuStyle(aria_dawn_style);
    pop_runtime_style();]=])
    replace_once(source [=[        const float row_h = item->description && item->description[0]
                                ? theme.row_height + theme.spacing_sm
                                : theme.row_height;]=] [=[        const float available = std::max(1.0f, ImGui::GetContentRegionAvail().x);
        const float description_width = std::max(1.0f, available - 2 * theme.spacing_md);
        const float description_height = item->description && item->description[0]
            ? ImGui::CalcTextSize(aria_text(item->description), nullptr, false, description_width).y : 0.0f;
        const bool active_text = item->type == RECOMP_RUNTIME_UI_TEXT &&
            ui->editing_text && selected;
        const float step_height = touch_friendly
            ? std::max(28.0f, ImGui::GetFrameHeight()) : ImGui::GetFrameHeight();
        const float header_height = item->type == RECOMP_RUNTIME_UI_INT
            ? step_height : ImGui::GetTextLineHeight();
        const float text_field_space = active_text
            ? ImGui::GetFrameHeight() + theme.spacing_sm : 0.0f;
        const float row_h = std::max(theme.row_height,
            2 * theme.spacing_sm + header_height + 2 + description_height)
            + text_field_space;
        ImDrawList* card_draw = ImGui::GetWindowDrawList();
        const ImVec2 card_end(start.x + available, start.y + row_h);
        card_draw->AddRectFilled(start, card_end, u32(theme.control, enabled ? 1.0f : 0.45f), theme.radius_sm);
        card_draw->AddRect(start, card_end, u32(selected ? theme.focus_ring : theme.border),
                           theme.radius_sm, 0, selected ? theme.focus_ring_width : 1.0f);]=])
    replace_once(source [=[        draw->AddText(ImVec2(start.x + theme.spacing_md,
                            start.y + theme.spacing_sm),
                      label_color, item->label ? item->label : "");]=] [=[        const float label_right = std::max(start.x + theme.spacing_md,
            end.x - theme.spacing_md - ImGui::CalcTextSize(value).x - step_controls_w - theme.spacing_sm);
        draw->PushClipRect(ImVec2(start.x + theme.spacing_md, start.y),
                           ImVec2(label_right, end.y), true);
        draw->AddText(ImVec2(start.x + theme.spacing_md,
                            start.y + theme.spacing_sm),
                      label_color, aria_text(item->label ? item->label : ""));
        draw->PopClipRect();]=])
    replace_once(source [=[            const float button_h = touch_friendly
                ? std::max(ImGui::GetFrameHeight(), row_h * 0.72f)
                : ImGui::GetFrameHeight();]=]
        [=[            const float button_h = step_height;]=])
    replace_once(source [=[start.y + (row_h - button_h) * 0.5f]=]
        [=[start.y + theme.spacing_sm]=])
    replace_once(source [=[            draw->AddText(ImVec2(start.x + theme.spacing_md,
                                start.y + theme.spacing_sm +
                                    ImGui::GetTextLineHeight() + 2.0f),
                          u32(theme.text_muted), item->description);]=] [=[            draw->AddText(ImGui::GetFont(), ImGui::GetFontSize(),
                          ImVec2(start.x + theme.spacing_md,
                                start.y + theme.spacing_sm +
                                    header_height + 2.0f),
                          u32(theme.text_muted), aria_text(item->description), nullptr, description_width);]=])
    replace_once(source [=[            const float field_w = touch_friendly
                ? std::clamp((end.x - start.x) * 0.42f, 240.0f, 520.0f)
                : 200.0f;
            const float field_h = touch_friendly
                ? std::max(ImGui::GetFrameHeight(), row_h * 0.72f)
                : ImGui::GetFrameHeight();
            ImGui::SetCursorScreenPos(
                ImVec2(end.x - theme.spacing_md - field_w,
                       start.y + (row_h - field_h) * 0.5f));]=]
        [=[            const float field_w = description_width;
            ImGui::SetCursorScreenPos(
                ImVec2(start.x + theme.spacing_md,
                       end.y - theme.spacing_sm - ImGui::GetFrameHeight()));]=])
    replace_once(source [=[        if (ui->config.subtitle && ui->config.subtitle[0]) {
            ImGui::SameLine();
            const float subtitle_w = ImGui::CalcTextSize(ui->config.subtitle).x;
            ImGui::SetCursorPosX(ImGui::GetWindowWidth() -
                                 ImGui::GetStyle().WindowPadding.x - subtitle_w);
            ImGui::TextDisabled("%s", ui->config.subtitle);
        }]=] [=[]=])
    replace_once(source [=[        const float content_h = ImGui::GetContentRegionAvail().y - footer_h;]=]
        [=[        const float content_h = std::max(1.0f, ImGui::GetContentRegionAvail().y - footer_h);]=])
    replace_once(source [=[        const float footer_h = touch_friendly
            ? close_h + theme.spacing_sm * 2.0f
            : ImGui::GetTextLineHeightWithSpacing() + theme.spacing_lg + 2.0f;]=]
        [=[        const float footer_h = touch_friendly
            ? close_h + theme.spacing_sm * 2.0f
            : 34.0f;]=])
    replace_once(source [=[        ImGui::Separator();

        const float close_h =]=]
        [=[        ImGui::Separator();
        ImGui::Spacing();

        const float close_h =]=])
    replace_once(source [=[    if (ImGui::Begin("##recomp-runtime-ui", nullptr, flags)) {]=]
        [=[    if (ImGui::Begin("##recomp-runtime-ui", nullptr, flags)) {
        auto& search = aria::ui::menuSearchQuery;
        static bool jump_to_result = false;
        static const RecompRuntimeUi* previous_ui = nullptr;
        static size_t previous_section = 0;
        static size_t previous_row = 0;
        static bool previously_in_section = false;
        static bool previous_wide = false;
        static int previous_theme_variant = -1;]=])
    replace_once(source [=[        const float close_h = touch_friendly]=] [=[        if (aria::ui::menuSearchOpen) {
            if (aria::ui::menuSearchNeedsFocus) ImGui::SetKeyboardFocusHere();
            ImGui::SetNextItemWidth(-1);
            ImGui::InputTextWithHint("##aria-search", aria_text("Search settings..."), search, sizeof(search));
            if (ImGui::IsItemActive()) aria::ui::menuSearchNeedsFocus = false;
            if (ImGui::IsItemActive() && ImGui::IsKeyPressed(ImGuiKey_Escape))
                aria::ui::ResetMenuSearch();
        }
        const bool searching = aria::ui::menuSearchOpen &&
            aria::ui::MenuSearchActive(search);
        const float close_h = touch_friendly]=])
    replace_once(source [=[        if (wide) {
            const float sidebar_w]=] [=[        if (searching) {
            ImGui::BeginChild("##aria-search-results", ImVec2(0, content_h), true);
            size_t matches = 0;
            bool chosen = false;
            for (size_t section = 0; section < ui->section_count && !chosen; ++section) {
                const size_t rows = recomp_runtime_ui_section_item_count(ui, section);
                for (size_t row = 0; row < rows; ++row) {
                    const auto* item = recomp_runtime_ui_section_item(ui, section, row);
                    if (!item) continue;
                    std::string label = std::string(aria_text(ui->sections[section])) + " / " +
                        aria_text(item->label ? item->label : "");
                    const std::string hay = label + " " + (item->key ? item->key : "") +
                        " " + (item->description ? std::string(aria_text(item->description)) +
                            " " + item->description : "");
                    if (!aria::ui::MenuSearchMatch(hay, search)) continue;
                    ++matches;
                    ImGui::PushID(static_cast<int>(section));
                    ImGui::PushID(static_cast<int>(row));
                    if (ImGui::Selectable(label.c_str())) {
                        // Navigation only. Selecting a search result must not
                        // toggle a setting or execute a one-shot grant.
                        recomp_runtime_ui_enter_section(ui, section);
                        ui->row_index = row;
                        aria::ui::ResetMenuSearch();
                        jump_to_result = true;
                        chosen = true;
                    }
                    ImGui::PopID();
                    ImGui::PopID();
                    if (chosen) break;
                }
            }
            if (!matches) ImGui::TextDisabled("%s", aria_text("No matching settings"));
            ImGui::EndChild();
        } else if (wide) {
            const float sidebar_w]=])
    replace_once(source [=[void draw_sections(RecompRuntimeUi *ui, const LauncherTheme &theme,
                   bool enter_on_click) {]=] [=[void draw_sections(RecompRuntimeUi *ui, int columns) {
    if (!ImGui::BeginTable("##aria-tabs", columns, ImGuiTableFlags_SizingStretchSame)) return;]=])
    replace_once(source [=[        const bool selected = index == ui->section_index;]=]
        [=[        ImGui::TableNextColumn();
        const bool selected = index == ui->section_index;]=])
    replace_once(source [=[ImGui::Selectable(ui->sections[index], selected, 0,
                              ImVec2(0.0f, theme.row_height))]=]
        [=[ImGui::Selectable(aria_text(ui->sections[index]), selected, 0,
                              ImVec2(0.0f, ImGui::GetFrameHeight()))]=])
    replace_once(source [=[            ui->section_index = index;
            if (enter_on_click) recomp_runtime_ui_enter_section(ui, index);
        }
        if (ImGui::IsItemHovered()) ui->section_index = index;
        ImGui::PopID();
    }
}]=] [=[            recomp_runtime_ui_enter_section(ui, index);
        }
        ImGui::PopID();
    }
    ImGui::EndTable();
}]=])
    string(FIND "${source}" "        } else if (wide) {
            const float sidebar_w" views_start)
    string(FIND "${source}" "        ImGui::Separator();
        if (touch_friendly)" views_end)
    if(views_start LESS 0 OR views_end LESS views_start)
        message(FATAL_ERROR "Aria menu view anchors missing")
    endif()
    string(SUBSTRING "${source}" 0 ${views_start} before_views)
    string(SUBSTRING "${source}" ${views_end} -1 after_views)
    string(CONCAT source "${before_views}" [=[        } else {
            if (wide) {
                const float sidebar_w = std::clamp(width * 0.23f, 148.0f, 220.0f);
                ImGui::BeginChild("##aria-sidebar", ImVec2(sidebar_w, content_h), true);
                for (size_t section = 0; section < ui->section_count; ++section) {
                    ImGui::PushID(static_cast<int>(section));
                    const bool selected = section == ui->section_index;
                    if (selected) {
                        ImGui::PushStyleColor(ImGuiCol_Button,
                                              ImVec4(.76f,.17f,.24f,.95f));
                    }
                    const bool clicked = ImGui::Button(
                        aria_text(ui->sections[section]), ImVec2(-1.0f, 36.0f));
                    if (selected) ImGui::PopStyleColor();
                    if (clicked) {
                        ui->section_index = section;
                        recomp_runtime_ui_enter_section(ui, section);
                    }
                    ImGui::PopID();
                }
                ImGui::EndChild();
                ImGui::SameLine();
            } else {
                draw_sections(ui, 2);
            }
            const float items_h = std::max(1.0f, ImGui::GetContentRegionAvail().y - footer_h);
            const bool section_changed = previous_ui != ui || previous_section != ui->section_index;
            const bool layout_changed = previous_ui == ui &&
                (previous_wide != wide || previous_theme_variant != theme_variant);
            const bool reveal_selection = !aria::ui::controlCapture &&
                (jump_to_result || layout_changed || (ui->in_section &&
                (section_changed || !previously_in_section || previous_row != ui->row_index)));
            if (section_changed && !reveal_selection) ImGui::SetNextWindowScroll(ImVec2(0, 0));
            ImGui::BeginChild(wide ? "##aria-tab-content" : "##aria-tab-cards",
                              ImVec2(0, items_h), true);
            const bool is_home =
                std::strcmp(ui->sections[ui->section_index], "Home") == 0;
            if (is_home) {
                aria::ui::DrawDawnHome(ui, aria_menu_portuguese);
            } else if (std::strcmp(ui->sections[ui->section_index], "Controls") == 0 &&
                !aria::ui::controlCapture &&
                ImGui::BeginTable("##aria-gameplay-bindings", 3, ImGuiTableFlags_RowBg)) {
                ImGui::TableSetupColumn(aria_text("Action"));
                ImGui::TableSetupColumn(aria_text("Keyboard"));
                ImGui::TableSetupColumn(aria_text("Gamepad"));
                ImGui::TableHeadersRow();
                for (size_t bit = 0; bit < aria::ui::gameplayActionNames.size(); ++bit) {
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::TextUnformatted(aria_text(aria::ui::gameplayActionNames[bit]));
                    ImGui::TableSetColumnIndex(1);
                    const auto& key = aria::ui::gameplayKeyNames[bit];
                    aria::ui::DrawInputGlyph(aria::ui::GlyphShape::Key,
                        key.empty() ? aria_text("Unbound") : key.c_str());
                    ImGui::TableSetColumnIndex(2);
                    aria::ui::DrawGameplayPadGlyph(aria::ui::gameplayPadFamily, bit);
                }
                ImGui::EndTable();
            }
            draw_items(ui, theme, touch_friendly, reveal_selection, jump_to_result,
                       is_home);
            ImGui::EndChild();
            previous_ui = ui;
            previous_section = ui->section_index;
            previous_row = ui->row_index;
            previously_in_section = ui->in_section != 0;
            previous_wide = wide;
            previous_theme_variant = theme_variant;
            jump_to_result = false;
        }

]=] "${after_views}")
    replace_once(source [=[void draw_items(RecompRuntimeUi *ui, const LauncherTheme &theme,
                bool touch_friendly) {]=] [=[void draw_items(RecompRuntimeUi *ui, const LauncherTheme &theme,
                bool touch_friendly, bool reveal_selection, bool center_result,
                bool skip_home_cards) {]=])
    replace_once(source [=[        const RecompRuntimeUiItem *item = recomp_runtime_ui_section_item(
            ui, ui->section_index, index);
        if (!item) continue;]=] [=[        const RecompRuntimeUiItem *item = recomp_runtime_ui_section_item(
            ui, ui->section_index, index);
        if (!item) continue;
        if (skip_home_cards &&
            std::strcmp(ui->sections[ui->section_index], "Home") == 0 &&
            aria::ui::home_detail::is_home_card_item(item)) continue;]=])
    replace_once(source [=[        if (ImGui::IsItemHovered()) {
            ui->row_index = index;
            ui->in_section = 1;
        }]=] [=[        if (reveal_selection && selected) {
            const auto* list = ImGui::GetWindowDrawList();
            if (center_result || ImGui::GetItemRectMin().y < list->GetClipRectMin().y ||
                ImGui::GetItemRectMax().y > list->GetClipRectMax().y)
                ImGui::SetScrollHereY(0.5f);
        }]=])
    # The wider pre-tab renderer needs click-to-enter for this interactive section.
    # The F1 tab renderer already enters every clicked tab.
    string(FIND "${source}" "if (enter_on_click) recomp_runtime_ui_enter_section(ui, index);" wide_sidebar)
    if(NOT wide_sidebar EQUAL -1)
        replace_once(source [=[            if (enter_on_click) recomp_runtime_ui_enter_section(ui, index);]=]
            [=[            if (enter_on_click || std::strcmp(ui->sections[index], "Controls") == 0)
                recomp_runtime_ui_enter_section(ui, index);]=])
    endif()
    replace_once(source [=[    const size_t count = recomp_runtime_ui_section_item_count(
        ui, ui->section_index);]=] [=[    if (ui->in_section && std::strcmp(ui->sections[ui->section_index], "Controls") == 0) {
        bool portuguese = false;
        for (size_t section = 0; section < ui->section_count; ++section) {
            for (size_t row = 0; row < recomp_runtime_ui_section_item_count(ui, section); ++row) {
                const auto* item = recomp_runtime_ui_section_item(ui, section, row);
                int value = 0;
                if (item && item->key && std::strcmp(item->key, "display.menu_language") == 0 &&
                    recomp_runtime_ui_current_value(ui, item, &value)) portuguese = value == 1;
            }
        }
        aria::ui::DrawGameplayControlsPanel(portuguese);
    }
    const size_t count = recomp_runtime_ui_section_item_count(
        ui, ui->section_index);]=])
    file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/aria_runtime_ui_imgui.cpp"
        CONTENT "${source}" @ONLY)
    set_source_files_properties("${upstream}" TARGET_DIRECTORY ${target}
        PROPERTIES HEADER_FILE_ONLY TRUE)
    target_sources(${target} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/aria_runtime_ui_imgui.cpp")
    target_include_directories(${target} PRIVATE "${PROJECT_SOURCE_DIR}/src")
    if(MSVC)
        target_compile_options(${target} PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:/utf-8>")
    endif()
    message(STATUS "Aria native card renderer adapter enabled")
endfunction()
