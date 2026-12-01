# Narrow pinned runtime adapter. Keep the source checkout and generated game
# shards unchanged. The replace_once helper is defined in AriaRuntimeMenu.
function(aria_adapt_runtime_save)
    set(upstream "${PROJECT_SOURCE_DIR}/third_party/gbarecomp/src/runtime/runtime.cpp")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${upstream}")
    file(READ "${upstream}" source)
    replace_once(source [=[#include "runtime.h"]=] [=[#include "runtime.h"
#include "core/save_transaction.hpp"]=])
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
    file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/aria_runtime_save.cpp"
        CONTENT "${source}" @ONLY)
    set_source_files_properties("${upstream}" TARGET_DIRECTORY gbarecomp_runtime
        PROPERTIES HEADER_FILE_ONLY TRUE)
    target_sources(gbarecomp_runtime PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/aria_runtime_save.cpp")
    target_include_directories(gbarecomp_runtime PRIVATE
        "${PROJECT_SOURCE_DIR}/src" "${PROJECT_SOURCE_DIR}/third_party/gbarecomp/src/runtime")
    message(STATUS "Aria battery save safety adapter enabled")
endfunction()
