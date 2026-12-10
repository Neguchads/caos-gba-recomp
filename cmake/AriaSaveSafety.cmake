# Narrow pinned runtime adapter. Keep the source checkout and generated game
# shards unchanged. The replace_once helper is defined in AriaRuntimeMenu.
function(aria_adapt_runtime_save)
    set(upstream "${PROJECT_SOURCE_DIR}/third_party/gbarecomp/src/runtime/runtime.cpp")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${upstream}")
    file(READ "${upstream}" source)
    replace_once(source [=[#include "runtime.h"]=] [=[#include "runtime.h"
#include "core/save_transaction.hpp"
#include "core/save_interop.hpp"
#include "ui/focus_settings.hpp"
#include "core/area_checkpoint.hpp"
#include <cstdlib>]=])
    replace_once(source [=[        const std::string tmp = args.save_path + ".tmp";
        if (!write_file(tmp, save_bytes, &err)) {
            std::fprintf(stderr, "[gbarecomp:runtime] %s\n", err.c_str());
            return false;
        }
        std::error_code ec;
        std::filesystem::rename(tmp, args.save_path, ec);  // REPLACE_EXISTING on NTFS/POSIX
        if (ec) {
            // Rare filesystems refuse atomic rename-over; fall back to
            // remove-then-rename (a narrower non-atomic window, still far
            // better than writing the target in place).
            std::error_code ec2;
            std::filesystem::remove(args.save_path, ec2);
            std::filesystem::rename(tmp, args.save_path, ec2);
            if (ec2) {
                std::fprintf(stderr,
                             "[gbarecomp:runtime] save rename failed: %s\n",
                             ec2.message().c_str());
                std::filesystem::remove(tmp, ec2);
                return false;
            }
        }]=] [=[        if (!aria::core::CommitBatterySave(args.save_path,
            [&](const std::string& temp, std::string& error) {
                return write_file(temp, save_bytes, &error);
            }, err)) {
            std::fprintf(stderr, "[gbarecomp:runtime] %s\n", err.c_str());
            return false;
        }]=])
    replace_once(source [=[        std::filesystem::path p(args.rom);
        p.replace_extension(".state" + std::to_string(slot));
        return p.string();]=] [=[        return aria::core::BatterySlotPath(args.save_path, args.rom, slot).string();]=])
    replace_once(source [=[    int pending_save_slot = 0;]=] [=[    bool dev_checkpoints = false;
    int checkpoint_area = -1;
    aria::core::AreaBank area_bank;
    std::filesystem::path checkpoint_battery;
    std::string checkpoint_sha1;
    bool capture_area = false;
    bool restore_area = false;
    int pending_save_slot = 0;]=])
    replace_once(source [=[    else if (std::strcmp(item->key, GBARECOMP_UI_KEY_STATE_SLOT) == 0) *out = c->state_slot;]=] [=[    else if (std::strcmp(item->key, "dev.area") == 0) *out = c->checkpoint_area;
    else if (std::strcmp(item->key, "dev.room") == 0)
        *out = c->area_bank.Has(c->checkpoint_area) ? c->area_bank.rooms[c->checkpoint_area] : -1;
    else if (std::strcmp(item->key, "dev.count") == 0) *out = c->area_bank.Count();
    else if (std::strcmp(item->key, GBARECOMP_UI_KEY_STATE_SLOT) == 0) *out = c->state_slot;]=])
    replace_once(source [=[    else if (std::strcmp(item->key, GBARECOMP_UI_KEY_STATE_SLOT) == 0)
        c->state_slot = std::clamp(value, 1, c->state_slot_count);]=] [=[    else if (std::strcmp(item->key, "dev.area") == 0 && c->dev_checkpoints)
        c->checkpoint_area = std::clamp(value, 0, 255);
    else if (std::strcmp(item->key, GBARECOMP_UI_KEY_STATE_SLOT) == 0)
        c->state_slot = std::clamp(value, 1, c->state_slot_count);]=])
    replace_once(source [=[    if (c->opts && c->opts->ui_action) return c->opts->ui_action(item->key);]=] [=[    if (c->dev_checkpoints && std::strcmp(item->key, "dev.refresh_areas") == 0) {
        c->area_bank.Refresh(c->checkpoint_battery, c->checkpoint_sha1);
        if (!c->area_bank.Has(c->checkpoint_area)) c->checkpoint_area = c->area_bank.Next(-1, 1);
        return 1;
    }
    if (c->dev_checkpoints && (std::strcmp(item->key, "dev.next_area") == 0 ||
                              std::strcmp(item->key, "dev.prev_area") == 0)) {
        c->checkpoint_area = c->area_bank.Next(c->checkpoint_area,
            std::strcmp(item->key, "dev.prev_area") == 0 ? -1 : 1);
        return c->checkpoint_area >= 0;
    }
    if (c->dev_checkpoints && std::strcmp(item->key, "dev.capture_area") == 0) {
        c->capture_area = true;
        recomp_runtime_ui_close(c->ui);
        return 1;
    }
    if (c->dev_checkpoints && c->area_bank.Has(c->checkpoint_area) &&
        std::strcmp(item->key, "dev.restore_area") == 0) {
        c->restore_area = true;
        recomp_runtime_ui_close(c->ui);
        return 1;
    }
    if (c->opts && c->opts->ui_action) return c->opts->ui_action(item->key);]=])
    replace_once(source [=[    if (c->opts && c->opts->ui_enabled) return c->opts->ui_enabled(item->key);]=]
        [=[    if (std::strcmp(item->key, "dev.area") == 0 || std::strcmp(item->key, "dev.room") == 0 ||
        std::strcmp(item->key, "dev.count") == 0) return 0;
    if (std::strcmp(item->key, "dev.restore_area") == 0 ||
        std::strcmp(item->key, "dev.next_area") == 0 || std::strcmp(item->key, "dev.prev_area") == 0)
        return c->dev_checkpoints && c->area_bank.Has(c->checkpoint_area);
    if (c->opts && c->opts->ui_enabled) return c->opts->ui_enabled(item->key);]=])
    replace_once(source [=[        if (opts.ui_extra_items && opts.ui_extra_item_count) {]=] [=[        const char* dev_checkpoints_env = std::getenv("ARIA_DEV_CHECKPOINTS");
        runtime_ui_context.dev_checkpoints = dev_checkpoints_env &&
            std::strcmp(dev_checkpoints_env, "1") == 0 && !args.save_path.empty();
        if (runtime_ui_context.dev_checkpoints) {
            runtime_ui_context.checkpoint_battery = args.save_path;
            runtime_ui_context.checkpoint_sha1 = rom_sha1;
            runtime_ui_context.area_bank.Refresh(args.save_path, rom_sha1);
            runtime_ui_context.checkpoint_area = runtime_ui_context.area_bank.Next(-1, 1);
            const RecompRuntimeUiItem checkpoint_items[] = {
                {"dev.count", "Developer & Stage Select", "Available checkpoints", "Number of structurally compatible local area states.", RECOMP_RUNTIME_UI_INT, 0, 256, 1, nullptr, 0, nullptr},
                {"dev.area", "Developer & Stage Select", "Selected area ID", "-1 means no checkpoint. Use Previous or Next.", RECOMP_RUNTIME_UI_INT, -1, 255, 1, nullptr, 0, nullptr},
                {"dev.room", "Developer & Stage Select", "Recorded room ID", "Read from the snapshot; -1 means unavailable.", RECOMP_RUNTIME_UI_INT, -1, 255, 1, nullptr, 0, nullptr},
                {"dev.prev_area", "Developer & Stage Select", "Previous checkpoint", "Select previous available area.", RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, nullptr, 0, nullptr},
                {"dev.next_area", "Developer & Stage Select", "Next checkpoint", "Select next available area.", RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, nullptr, 0, nullptr},
                {"dev.refresh_areas", "Developer & Stage Select", "Refresh checkpoints", "Rescan local state files; rejects wrong ROM, area and framing.", RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, nullptr, 0, nullptr},
                {"dev.capture_area", "Developer & Stage Select", "Capture current area", "Capture a local full state during gameplay; replaces this area's prior checkpoint.", RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, nullptr, 0, nullptr},
                {"dev.restore_area", "Developer & Stage Select", "Load area checkpoint", "Restore the entire recorded state, including progress. Testing profile only.", RECOMP_RUNTIME_UI_ACTION, 0, 0, 0, nullptr, 0, nullptr}
            };
            runtime_ui_extras.insert(runtime_ui_extras.end(), std::begin(checkpoint_items), std::end(checkpoint_items));
        }
        if (opts.ui_extra_items && opts.ui_extra_item_count) {]=])
    replace_once(source [=[        if (runtime_ui_context.pending_save_slot) {]=] [=[        if (runtime_ui_context.dev_checkpoints && runtime_ui_context.capture_area) {
            runtime_ui_context.capture_area = false;
            const auto location = aria::core::ObserveArea(bus.ewram_ptr(), 256u * 1024u);
            const auto path = aria::core::AreaCheckpointPath(args.save_path, location.area);
            std::string e;
            if (!path.empty() && do_savestate_save(path.string(), e)) {
                runtime_ui_context.area_bank.Refresh(args.save_path, rom_sha1);
                runtime_ui_context.checkpoint_area = runtime_ui_context.area_bank.Has(location.area)
                    ? location.area : runtime_ui_context.area_bank.Next(-1, 1);
                std::printf("area_checkpoint_saved area=%d room=%d\n", location.area, location.room);
            } else {
                std::fprintf(stderr, "area checkpoint capture refused: %s\n", e.c_str());
            }
        }
        if (runtime_ui_context.dev_checkpoints && runtime_ui_context.restore_area) {
            runtime_ui_context.restore_area = false;
            const auto path = aria::core::AreaCheckpointPath(args.save_path, runtime_ui_context.checkpoint_area);
            std::string e;
            if (!path.empty() && do_savestate_load(path.string(), e, runtime_ui_context.checkpoint_area)) {
                last_presented_frame = ppu.frame_count() - 1;
                pacer_resync();
                rewind_history.clear();
                next_rewind_capture_frame = ppu.frame_count();
                const auto location = aria::core::ObserveArea(bus.ewram_ptr(), 256u * 1024u);
                std::printf("area_checkpoint_loaded area=%d room=%d\n", location.area, location.room);
            } else {
                runtime_ui_context.area_bank.Refresh(args.save_path, rom_sha1);
                if (!runtime_ui_context.area_bank.Has(runtime_ui_context.checkpoint_area))
                    runtime_ui_context.checkpoint_area = runtime_ui_context.area_bank.Next(-1, 1);
                std::fprintf(stderr, "area checkpoint load refused: %s\n", e.c_str());
            }
        }
        if (runtime_ui_context.pending_save_slot) {]=])

    replace_once(source [=[        return debug::save_state(path.c_str(), make_snapshot_ctx(), &e);]=]
        [=[        return aria::core::CommitBatterySave(path,
            [&](const std::string& staged, std::string& error) {
                return debug::save_state(staged.c_str(), make_snapshot_ctx(), &error);
            }, e);]=])
    replace_once(source [=[    auto do_savestate_load = [&](const std::string& path,
                                 std::string& e) -> bool {
        if (!debug::load_state(path.c_str(), make_snapshot_ctx(), &e)) {]=]
        [=[    auto do_savestate_load = [&](const std::string& path,
                                 std::string& e, int expected_area = -1) -> bool {
        std::vector<uint8_t> bytes;
        if (!aria::core::ReadCheckedState(path, rom_sha1, expected_area, bytes)) {
            e = "Local state preflight failed (size, ROM, section framing or area)";
            return false;
        }
        if (!debug::load_state_bytes(bytes.data(), bytes.size(), make_snapshot_ctx(), &e)) {]=])
    replace_once(source [=[#include "recomp_runtime_ui.h"]=] [=[#include "recomp_runtime_ui.h"
#include "recomp_runtime_ui_internal.h"]=])
    replace_once(source [=[    bool pending_rewind = false;]=] [=[    bool pending_rewind = false;
    bool sram_transfer_available = false;
    bool import_sram = false;
    bool export_sram = false;
    std::string sram_transfer_path;]=])
    replace_once(source [=[    if (c->opts && c->opts->ui_action) return c->opts->ui_action(item->key);]=]
        [=[    if (std::strcmp(item->key, aria::core::kSaveImport) == 0 ||
        std::strcmp(item->key, aria::core::kSaveExport) == 0) {
        if (!c->sram_transfer_available || c->sram_transfer_path.empty()) return 0;
        c->import_sram = std::strcmp(item->key, aria::core::kSaveImport) == 0;
        c->export_sram = !c->import_sram;
        return 1;
    }
    if (c->opts && c->opts->ui_action) return c->opts->ui_action(item->key);]=])
    replace_once(source [=[    if (c->opts && c->opts->ui_get_text)]=] [=[    if (std::strcmp(item->key, aria::core::kSaveTransferPath) == 0) {
        if (c->sram_transfer_path.size() >= buf_size) return 0;
        std::memcpy(buf, c->sram_transfer_path.c_str(), c->sram_transfer_path.size() + 1);
        return 1;
    }
    if (c->opts && c->opts->ui_get_text)]=])
    replace_once(source [=[    if (c->opts && c->opts->ui_set_text)]=] [=[    if (std::strcmp(item->key, aria::core::kSaveTransferPath) == 0) {
        c->sram_transfer_path = value;
        return 1;
    }
    if (c->opts && c->opts->ui_set_text)]=])
    replace_once(source [=[    if (c->opts && c->opts->ui_enabled) return c->opts->ui_enabled(item->key);]=]
        [=[    if (std::strcmp(item->key, aria::core::kSaveTransferPath) == 0)
        return c->sram_transfer_available;
    if (std::strcmp(item->key, aria::core::kSaveImport) == 0 ||
        std::strcmp(item->key, aria::core::kSaveExport) == 0)
        return c->sram_transfer_available && !c->sram_transfer_path.empty();
    if (c->opts && c->opts->ui_enabled) return c->opts->ui_enabled(item->key);]=])
    replace_once(source [=[        runtime_ui_config.extra_items      = runtime_ui_extras.data();]=]
        [=[        runtime_ui_context.sram_transfer_available =
            bus.save().sram_enabled() && bus.save().sram_size() == aria::core::kAriaSramSize &&
            !args.save_path.empty();
        runtime_ui_config.extra_items      = runtime_ui_extras.data();]=])
    replace_once(source [=[        // Fold a menu request into the hotkey path]=] [=[        if (runtime_ui_context.import_sram || runtime_ui_context.export_sram) {
            const bool importing = runtime_ui_context.import_sram;
            runtime_ui_context.import_sram = runtime_ui_context.export_sram = false;
            namespace fs = std::filesystem;
            const auto& input = runtime_ui_context.sram_transfer_path;
            const auto transfer = fs::path(std::u8string(input.begin(), input.end()));
            auto extension = transfer.extension().string();
            std::transform(extension.begin(), extension.end(), extension.begin(),
                [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            const auto battery = fs::path(args.save_path);
            const auto rom_directory = fs::path(args.rom).parent_path();
            const auto backups = rom_directory.filename() == "roms"
                ? rom_directory.parent_path() / "backups" : battery.parent_path() / "backups";
            const auto current = bus.save().sram_bytes();
            std::string error;
            bool ok = false;
            if (extension != ".sav") {
                error = "Use a .sav file.";
            } else if (importing) {
                ok = aria::core::ImportSram(transfer, battery, backups, current, error);
            } else {
                ok = aria::core::ExportSram(transfer, current, error);
            }
            if (ok && importing) {
                // The game may cache save metadata in guest RAM. End the session
                // before another frame or deferred flush can write stale data.
                bus.save().clear_dirty();
                std::printf("[aria] SRAM imported. Reopen AriaRecomp to use it.\n");
                host_quit = true;
                return;
            }
            if (!ok) std::fprintf(stderr, "[aria] SRAM transfer: %s\n", error.c_str());
            auto* ui = runtime_ui_context.ui;
            if (ui) {
                std::snprintf(ui->status, sizeof(ui->status), "%s",
                    ok ? "SRAM exported" : "SRAM transfer failed");
                ui->status_frames = 180;
            }
        }
        // Fold a menu request into the hotkey path]=])
    replace_once(source [=[                pump_host_input();
                // Present-in-place]=] [=[                pump_host_input();
                if (aria::ui::PauseForFocus() && !host_quit) {
                    while (aria::ui::PauseForFocus() && !host_quit) {
                        std::this_thread::sleep_for(std::chrono::milliseconds(10));
                        pump_host_input();
                    }
                    pacer_resync();
                }
                // Present-in-place]=])
    replace_once(source [=[        while (host_paused && !host_quit && args.window) {
            pump_host_input();
            win.present(live_fb.data());
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }]=] [=[        const bool focus_paused = args.window && aria::ui::PauseForFocus();
        while ((host_paused || aria::ui::PauseForFocus()) && !host_quit && args.window) {
            pump_host_input();
            win.present(live_fb.data());
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        if (focus_paused) pacer_resync();]=])
    file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/aria_runtime_save.cpp"
        CONTENT "${source}" @ONLY)
    set_source_files_properties("${upstream}" TARGET_DIRECTORY gbarecomp_runtime
        PROPERTIES HEADER_FILE_ONLY TRUE)
    target_sources(gbarecomp_runtime PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/aria_runtime_save.cpp")
    target_include_directories(gbarecomp_runtime PRIVATE
        "${PROJECT_SOURCE_DIR}/src" "${PROJECT_SOURCE_DIR}/third_party/gbarecomp/src/runtime"
        "${GBARECOMP_RUNTIME_UI_ROOT}/src/common")
    message(STATUS "Aria battery save safety adapter enabled")
endfunction()
