cmake_minimum_required(VERSION 3.20)
project(AriaRecomp VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# recomp-ui supplies the in-game settings overlay (ImGui). gbarecomp gates the
# whole surface on GBARECOMP_RUNTIME_UI_ROOT resolving to a checkout that has
# src/recomp_runtime_ui.h; without it every overlay code path compiles out and
# Esc simply quits. Point at the vendored copy when present so a plain
# `cmake -B build` gets the menu, while an external checkout can still override.
if(NOT GBARECOMP_RUNTIME_UI_ROOT AND
   EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/third_party/recomp-ui/src/recomp_runtime_ui.h")
    set(GBARECOMP_RUNTIME_UI_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/third_party/recomp-ui"
        CACHE PATH "recomp-ui checkout providing the in-game settings overlay")
endif()

# ROM-free host tests are intentionally independent of external submodules.
option(ARIA_HOST_TESTS_ONLY "Build only ROM-free host tests" OFF)
option(ARIA_REQUIRE_SDL3_GPU "Fail configuration unless SDL3 GPU presentation and shaders are enabled" OFF)
option(ARIA_BUILD_GPU_BENCHMARKS "Build local SDL_GPU resolution benchmarks" OFF)
if(NOT ARIA_HOST_TESTS_ONLY)
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/third_party/gbarecomp/CMakeLists.txt")
        message(FATAL_ERROR "Initialize submodules with git submodule update --init --recursive, or use -DARIA_HOST_TESTS_ONLY=ON.")
    endif()
    add_subdirectory(third_party/gbarecomp EXCLUDE_FROM_ALL)
    include(cmake/AriaRuntimeMenu.cmake)
    aria_adapt_runtime_menu()
    aria_adapt_runtime_sram()
    include(cmake/AriaSaveSafety.cmake)
    aria_adapt_runtime_save()
endif()

set(ARIA_RECOMP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/recomp_out" CACHE PATH "Local generated AOT sources")
option(ARIA_REQUIRE_GAME "Fail configuration unless complete AOT sources exist" OFF)
if(ARIA_HOST_TESTS_ONLY AND ARIA_REQUIRE_GAME)
    message(FATAL_ERROR "Host-only and game-required modes are mutually exclusive")
endif()
# Include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/symbols
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${ARIA_RECOMP_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/gbarecomp/src/armv4t
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/gbarecomp/src/gba
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/gbarecomp/src/runtime
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/gbarecomp/src/debug
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/gbarecomp/external/arm-recomp-core/profiles/armv4t_gba
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/gbarecomp/external/arm-recomp-core/include
)

# Core Runtime Library
add_library(aria_core STATIC
    src/core/rom_validator.cpp
    src/config/config_system.cpp
    src/input/action_system.cpp
    src/gameplay/cheat_system.cpp
    src/gameplay/grant_system.cpp
    src/gameplay/qol_system.cpp
    src/graphics/adaptive_widescreen.cpp
)

# Shards from Recompilation. The BIOS-side generated_bios/ sources are NOT
# globbed here: gbarecomp's own CMakeLists.txt already links them into
# gbarecomp_runtime, conditionally on bios_recompiled.cpp existing (it falls
# back to bios_dispatch_stub.cpp otherwise). Duplicating them into this target
# broke a fresh clone outright -- bios_dispatch_table.cpp is tracked upstream
# and unconditionally needs bios_recompiled.h, which only exists after running
# `gba_recompile --bios` locally, so an unconditional glob here failed to
# compile before that optional step was ever run.
file(GLOB ARIA_SHARDS CONFIGURE_DEPENDS
    "${ARIA_RECOMP_DIR}/recompiled_*.cpp"
    "${ARIA_RECOMP_DIR}/dispatch_table.cpp"
    "${ARIA_RECOMP_DIR}/symbol_map.cpp"
    "${ARIA_RECOMP_DIR}/data_symbol_map.cpp"
)
file(GLOB ARIA_CODE_SHARDS "${ARIA_RECOMP_DIR}/recompiled_*.cpp")
if(NOT ARIA_CODE_SHARDS OR NOT EXISTS "${ARIA_RECOMP_DIR}/recompiled.h"
   OR NOT EXISTS "${ARIA_RECOMP_DIR}/dispatch_table.cpp")
    if(ARIA_REQUIRE_GAME)
        message(FATAL_ERROR "Incomplete local AOT sources in ARIA_RECOMP_DIR")
    endif()
    set(ARIA_SHARDS "")
endif()

# ARIA_SHARDS is empty on a fresh clone: recomp_out/ is gitignored (it embeds
# a translation of this ROM's copyrighted machine code, so it can never be
# committed) and is produced by running gba_recompile against your own
# legally-dumped ROM -- see README.md's "Building" section for the exact
# command. aria_core and its unit tests need no ROM and stay buildable either
# way; only the game executable itself needs the recompiled shards.
if(ARIA_SHARDS AND NOT ARIA_HOST_TESTS_ONLY)
add_library(aria_shards STATIC ${ARIA_SHARDS})

# Main Executable
add_executable(aria_recomp
    src/main.cpp
    src/graphics/hd_background_system.cpp
)

# SDL2-compat owns input, the window and the renderer handle. Resolve the
# SDL3 GPU API from its loaded library to avoid overlapping SDL2/SDL3 symbols.
find_package(SDL3 3.4 CONFIG QUIET COMPONENTS Headers)
if(TARGET SDL3::Headers)
    find_program(ARIA_DXC_EXECUTABLE NAMES dxc dxc.exe)
    set(ARIA_DXC_VERSION "")
    if(ARIA_DXC_EXECUTABLE)
        execute_process(
            COMMAND "${ARIA_DXC_EXECUTABLE}" --version
            RESULT_VARIABLE ARIA_DXC_VERSION_RESULT
            OUTPUT_VARIABLE ARIA_DXC_VERSION_STDOUT
            ERROR_VARIABLE ARIA_DXC_VERSION_STDERR
            OUTPUT_STRIP_TRAILING_WHITESPACE
            ERROR_STRIP_TRAILING_WHITESPACE
        )
        string(CONCAT ARIA_DXC_VERSION_OUTPUT
            "${ARIA_DXC_VERSION_STDOUT}\n${ARIA_DXC_VERSION_STDERR}")
        if(ARIA_DXC_VERSION_RESULT EQUAL 0)
            string(REGEX MATCH "[0-9]+\\.[0-9]+\\.[0-9]+\\.[0-9]+"
                ARIA_DXC_VERSION "${ARIA_DXC_VERSION_OUTPUT}")
        endif()
    endif()

    if(NOT ARIA_DXC_EXECUTABLE OR "${ARIA_DXC_VERSION}" STREQUAL "" OR
       ARIA_DXC_VERSION VERSION_LESS "1.8.0")
        if(ARIA_REQUIRE_SDL3_GPU OR ARIA_BUILD_GPU_BENCHMARKS)
            message(FATAL_ERROR "SDL3 GPU presentation requires DXC 1.8+ with SPIR-V output. Set ARIA_DXC_EXECUTABLE to a compatible dxc.exe. Detected: ${ARIA_DXC_VERSION_OUTPUT}")
        else()
            message(STATUS "DXC 1.8+ with SPIR-V output was not found; SDL_GPU shaders and options are disabled.")
        endif()
    else()
    set(ARIA_GPU_SHADER_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/shaders/video.hlsl")
    set(ARIA_GPU_SHADER_GENERATED_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated")
    set(ARIA_GPU_SHADER_DXIL "${ARIA_GPU_SHADER_GENERATED_DIR}/aria_video.dxil")
    set(ARIA_GPU_SHADER_SPIRV "${ARIA_GPU_SHADER_GENERATED_DIR}/aria_video.spv")
    set(ARIA_GPU_SHADER_HEADER "${ARIA_GPU_SHADER_GENERATED_DIR}/aria_gpu_shader_bytes.hpp")
    add_custom_command(
        OUTPUT "${ARIA_GPU_SHADER_HEADER}"
        BYPRODUCTS "${ARIA_GPU_SHADER_DXIL}" "${ARIA_GPU_SHADER_SPIRV}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${ARIA_GPU_SHADER_GENERATED_DIR}"
        COMMAND "${ARIA_DXC_EXECUTABLE}" -E main -T ps_6_0 -Fo "${ARIA_GPU_SHADER_DXIL}" "${ARIA_GPU_SHADER_SOURCE}"
        COMMAND "${ARIA_DXC_EXECUTABLE}" -spirv "-fspv-target-env=vulkan1.0" "-D__spirv__=1"
                -E main -T ps_6_0 -Fo "${ARIA_GPU_SHADER_SPIRV}" "${ARIA_GPU_SHADER_SOURCE}"
        COMMAND "${CMAKE_COMMAND}"
                "-DDXIL_FILE=${ARIA_GPU_SHADER_DXIL}"
                "-DSPIRV_FILE=${ARIA_GPU_SHADER_SPIRV}"
                "-DOUTPUT_FILE=${ARIA_GPU_SHADER_HEADER}"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/EmbedGpuShaders.cmake"
        DEPENDS "${ARIA_GPU_SHADER_SOURCE}"
                "${CMAKE_CURRENT_SOURCE_DIR}/cmake/EmbedGpuShaders.cmake"
                "${ARIA_DXC_EXECUTABLE}"
        COMMENT "Compiling SDL_GPU video shaders for D3D12 and Vulkan"
        VERBATIM
    )
    add_custom_target(aria_gpu_shaders DEPENDS "${ARIA_GPU_SHADER_HEADER}")
    add_dependencies(aria_recomp aria_gpu_shaders)
    target_sources(aria_recomp PRIVATE src/graphics/sdl3_gpu_presenter.cpp)
    target_include_directories(aria_recomp PRIVATE "${ARIA_GPU_SHADER_GENERATED_DIR}")
    target_link_libraries(aria_recomp PRIVATE SDL3::Headers ${CMAKE_DL_LIBS})
    target_compile_definitions(aria_recomp PRIVATE ARIA_HAVE_SDL3_GPU_BRIDGE)
    target_compile_definitions(aria_recomp PRIVATE ARIA_HAVE_GPU_SHADER)
    target_compile_definitions(gbarecomp_runtime PRIVATE ARIA_HAVE_SDL3_GPU_BRIDGE)

    add_executable(aria_gpu_runtime_smoke
        tools/gpu_runtime_smoke.cpp
        src/graphics/sdl3_gpu_presenter.cpp)
    add_dependencies(aria_gpu_runtime_smoke aria_gpu_shaders)
    target_include_directories(aria_gpu_runtime_smoke PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
        "${SDL2_INCLUDE_DIR}"
        "${ARIA_GPU_SHADER_GENERATED_DIR}")
    target_link_libraries(aria_gpu_runtime_smoke PRIVATE
        "${SDL2_LIBRARY}" SDL3::Headers ${CMAKE_DL_LIBS})
    target_compile_definitions(aria_gpu_runtime_smoke PRIVATE
        ARIA_HAVE_SDL3_GPU_BRIDGE ARIA_HAVE_GPU_SHADER SDL_MAIN_HANDLED)

    if(ARIA_BUILD_GPU_BENCHMARKS)
        if(NOT SDL2_LIBRARY OR NOT SDL2_INCLUDE_DIR)
            message(FATAL_ERROR "SDL_GPU benchmarks require the SDL2-compatible runtime and headers")
        endif()
        add_executable(aria_gpu_present_bench
            tools/gpu_present_bench.cpp
            src/graphics/sdl3_gpu_presenter.cpp)
        add_dependencies(aria_gpu_present_bench aria_gpu_shaders)
        target_include_directories(aria_gpu_present_bench PRIVATE
            "${CMAKE_CURRENT_SOURCE_DIR}/src"
            "${SDL2_INCLUDE_DIR}"
            "${ARIA_GPU_SHADER_GENERATED_DIR}")
        target_link_libraries(aria_gpu_present_bench PRIVATE
            "${SDL2_LIBRARY}" SDL3::Headers ${CMAKE_DL_LIBS})
        target_compile_definitions(aria_gpu_present_bench PRIVATE
            ARIA_HAVE_SDL3_GPU_BRIDGE ARIA_HAVE_GPU_SHADER SDL_MAIN_HANDLED)

    endif()
    endif()
elseif(ARIA_REQUIRE_SDL3_GPU OR ARIA_BUILD_GPU_BENCHMARKS)
    message(FATAL_ERROR "SDL3 >= 3.4 headers were not found. Install SDL3 development files or set SDL3_DIR.")
else()
    message(STATUS "SDL3 >= 3.4 was not found; SDL_GPU options and presentation are disabled.")
endif()

# In-game settings overlay. gbarecomp adds only the ImGui SDL_Renderer2 adapter
# to its runtime library; ImGui core, the SDL2 platform backend and recomp-ui's
# own overlay sources (recomp_runtime_ui.c, runtime_ui_imgui.cpp) are the game
# target's to provide, which is what this call does. recomp_ui.cmake is included
# here as well as inside gbarecomp because its RUI_* path variables are
# directory-scoped and would otherwise be empty at our call site.
#
# RECOMP_LAUNCHER comes along with the bundle and un-gates the pre-boot launcher
# block in a host main(). Ours (src/main.cpp) has no such block and never
# includes launcher_seam.h, so the define is inert and only the in-game overlay
# is built.
if(GBARECOMP_RUNTIME_UI_ROOT AND
   EXISTS "${GBARECOMP_RUNTIME_UI_ROOT}/recomp_ui.cmake")
    set(RECOMP_UI_ROOT "${GBARECOMP_RUNTIME_UI_ROOT}")
    include("${GBARECOMP_RUNTIME_UI_ROOT}/recomp_ui.cmake")
    recomp_target_launcher_ui(aria_recomp CONSOLE gba)
    aria_adapt_ui_renderer(aria_recomp "${GBARECOMP_RUNTIME_UI_ROOT}")
    aria_adapt_menu_catalog(aria_recomp "${GBARECOMP_RUNTIME_UI_ROOT}")
    # ROM-free test of the actual adapted Dear ImGui renderer and model.
    add_executable(test_native_menu
        tests/test_native_menu.cpp
        "${CMAKE_CURRENT_BINARY_DIR}/aria_runtime_ui_imgui.cpp"
        "${CMAKE_CURRENT_BINARY_DIR}/aria_runtime_settings.c"
        "${RUI_SRC}/common/recomp_runtime_ui.c"
        "${RUI_IMGUI}/imgui.cpp"
        "${RUI_IMGUI}/imgui_draw.cpp"
        "${RUI_IMGUI}/imgui_widgets.cpp"
        "${RUI_IMGUI}/imgui_tables.cpp")
    target_include_directories(test_native_menu PRIVATE
        "${RUI_SRC}" "${RUI_SRC}/common" "${RUI_IMGUI}")
    if(MSVC)
        target_compile_options(test_native_menu PRIVATE /UNDEBUG /utf-8)
    else()
        target_compile_options(test_native_menu PRIVATE -UNDEBUG)
    endif()
    get_target_property(runtime_definitions gbarecomp_runtime INTERFACE_COMPILE_DEFINITIONS)
    if("GBARECOMP_HAVE_SDL2" IN_LIST runtime_definitions)
        add_executable(test_controls_runtime tests/test_controls_runtime.cpp)
        target_link_libraries(test_controls_runtime PRIVATE gbarecomp_runtime)
        if(MSVC)
            target_compile_options(test_controls_runtime PRIVATE /UNDEBUG)
        else()
            target_compile_options(test_controls_runtime PRIVATE -UNDEBUG)
        endif()
    endif()
    add_executable(test_gpu_settings_rows
        tests/test_gpu_settings_rows.cpp
        src/ui/settings_rows.cpp)
    target_include_directories(test_gpu_settings_rows PRIVATE "${RUI_SRC}" "${RUI_SRC}/common")
    target_link_libraries(test_gpu_settings_rows PRIVATE aria_core)
    target_compile_definitions(test_gpu_settings_rows PRIVATE ARIA_HAVE_SDL3_GPU_BRIDGE)
    if(MSVC)
        target_compile_options(test_gpu_settings_rows PRIVATE /UNDEBUG)
    else()
        target_compile_options(test_gpu_settings_rows PRIVATE -UNDEBUG)
    endif()
    add_executable(test_save_interop tests/test_save_interop.cpp
        src/core/save_runtime_bridge.cpp "${RUI_SRC}/common/sha256.c")
    target_include_directories(test_save_interop PRIVATE src)
    if(MSVC)
        target_compile_options(test_save_interop PRIVATE /UNDEBUG)
    else()
        target_compile_options(test_save_interop PRIVATE -UNDEBUG)
    endif()
    add_executable(test_settings_rows tests/test_settings_rows.cpp src/ui/settings_rows.cpp)
    target_include_directories(test_settings_rows PRIVATE src "${RUI_SRC}" "${RUI_SRC}/common")
    target_link_libraries(test_settings_rows PRIVATE aria_core)
    if(MSVC)
        target_compile_options(test_settings_rows PRIVATE /UNDEBUG)
    else()
        target_compile_options(test_settings_rows PRIVATE -UNDEBUG)
    endif()
    # Aria's own Cheats/Quality-of-Life overlay rows. Needs recomp-ui's own
    # headers (RecompRuntimeUiItem), which recomp_target_launcher_ui just
    # added to this target -- kept out of aria_core so that library stays
    # buildable without an overlay checkout at all.
    target_sources(aria_recomp PRIVATE
        src/ui/settings_rows.cpp
        src/core/save_runtime_bridge.cpp
        src/graphics/display_filters.cpp
        src/graphics/hd_ui_system.cpp
    )
    # recomp_target_launcher_ui pins the target to C++17; main.cpp uses C++20
    # (std::string::ends_with), so restore the project standard afterwards.
    set_target_properties(aria_recomp PROPERTIES
        CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)
    # recomp-ui is written for C++17, where u8"" literals are const char*.
    # C++20 retypes them to const char8_t*, which its ImGui glyph tables reject.
    # Disabling char8_t restores the C++17 meaning; nothing under src/ uses u8
    # literals, so this is confined to how those literals type.
    if(MSVC)
        target_compile_options(aria_recomp PRIVATE /Zc:char8_t-)
    else()
        target_compile_options(aria_recomp PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-fno-char8_t>)
    endif()
endif()

add_custom_command(TARGET aria_recomp POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/game.toml" "$<TARGET_FILE_DIR:aria_recomp>/game.toml"
    VERBATIM)
if(WIN32)
    target_link_libraries(aria_recomp PRIVATE comdlg32)
endif()

# Keep the MinGW runtime next to the development executable so both direct
# launches and isolated playtest profiles can resolve SDL2 and compiler DLLs.
gbarecomp_stage_mingw_runtime(aria_recomp)

# Increase stack size for recompiled call frames
if(WIN32 AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_link_options(aria_recomp PRIVATE -Wl,--stack,67108864)
elseif(MSVC)
    target_link_options(aria_recomp PRIVATE /STACK:67108864)
endif()

# Build as a GUI (not console) app. A console-subsystem exe spawns a real
# console window alongside the game window on every launch -- on Windows,
# closing that console sends CTRL_CLOSE_EVENT to the whole attached process
# and terminates it, so a player who (understandably) closes what looks like
# a stray debug window kills the game. src/main.cpp already calls
# AttachConsole(ATTACH_PARENT_PROCESS) and reopens stdout/stderr onto it, so a
# launch from an existing terminal still shows all diagnostic output; a plain
# double-click (no parent console to attach to) now shows only the game
# window, with no console window at all.
if(WIN32 AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_link_options(aria_recomp PRIVATE -mwindows)
elseif(MSVC)
    target_link_options(aria_recomp PRIVATE /SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup)
endif()

if(APPLE OR MSVC)
    target_link_libraries(aria_recomp PRIVATE
        aria_core
        aria_shards
        gbarecomp_runtime
        gbarecomp_armv4t
        gbarecomp_gba
        gbarecomp_debug
        gbarecomp_recompile_core
        gbarecomp_heal_gate
    )
else()
    target_link_libraries(aria_recomp PRIVATE
        -Wl,--start-group
        aria_core
        aria_shards
        gbarecomp_runtime
        gbarecomp_armv4t
        gbarecomp_gba
        gbarecomp_debug
        gbarecomp_recompile_core
        gbarecomp_heal_gate
        -Wl,--end-group
    )
endif()
endif() # ARIA_SHARDS
if(NOT ARIA_SHARDS AND NOT ARIA_HOST_TESTS_ONLY)
    message(STATUS
        "AriaRecomp: recomp_out/ is empty -- aria_recomp will not be built. "
        "Run gba_recompile against your own ROM first (README.md, 'Building'). "
        "aria_core and its unit tests build and run without a ROM.")
endif()

# Enable testing
enable_testing()
if(TARGET test_controls_runtime)
    add_test(NAME ControlsRuntimeTest COMMAND test_controls_runtime)
endif()
if(TARGET test_native_menu)
    add_test(NAME NativeMenuTest COMMAND test_native_menu)
    add_test(NAME SaveInteropTest COMMAND test_save_interop)
    add_test(NAME SettingsRowsTest COMMAND test_settings_rows)
endif()
if(TARGET test_gpu_settings_rows)
    add_test(NAME GpuSettingsRowsTest COMMAND test_gpu_settings_rows)
endif()

# Unit Tests
add_executable(test_rom_validator tests/test_rom_validator.cpp)
target_link_libraries(test_rom_validator PRIVATE aria_core)
add_test(NAME RomValidatorTest COMMAND test_rom_validator)

add_executable(test_config tests/test_config.cpp)
target_link_libraries(test_config PRIVATE aria_core)
add_test(NAME ConfigSystemTest COMMAND test_config)

add_executable(test_gpu_viewport tests/test_gpu_viewport.cpp)
add_test(NAME GpuViewportTest COMMAND test_gpu_viewport)

add_executable(test_gpu_sync_policy tests/test_gpu_sync_policy.cpp)
add_test(NAME GpuSyncPolicyTest COMMAND test_gpu_sync_policy)

if(TARGET aria_gpu_shaders)
    add_executable(test_gpu_shader_bytes tests/test_gpu_shader_bytes.cpp "${ARIA_GPU_SHADER_HEADER}")
    target_include_directories(test_gpu_shader_bytes PRIVATE "${ARIA_GPU_SHADER_GENERATED_DIR}")
    add_dependencies(test_gpu_shader_bytes aria_gpu_shaders)
    add_test(NAME GpuShaderBytesTest COMMAND test_gpu_shader_bytes)
endif()

add_executable(test_action_system tests/test_action_system.cpp)
target_link_libraries(test_action_system PRIVATE aria_core)
add_test(NAME ActionSystemTest COMMAND test_action_system)

add_executable(test_cheats_qol tests/test_cheats_qol.cpp)
target_link_libraries(test_cheats_qol PRIVATE aria_core)
add_test(NAME CheatsQolTest COMMAND test_cheats_qol)

add_executable(test_qol_suite tests/test_qol_suite.cpp)
target_link_libraries(test_qol_suite PRIVATE aria_core)
add_test(NAME QolSuiteTest COMMAND test_qol_suite)

add_executable(test_graphics_suite tests/test_graphics_suite.cpp)
target_link_libraries(test_graphics_suite PRIVATE aria_core)
if(ARIA_HOST_TESTS_ONLY)
    target_sources(test_graphics_suite PRIVATE tests/ppu_test_stubs.cpp)
else()
    target_link_libraries(test_graphics_suite PRIVATE gbarecomp_gba)
endif()
add_test(NAME GraphicsSuiteTest COMMAND test_graphics_suite)

add_executable(test_hd_background tests/test_hd_background.cpp src/graphics/hd_background_system.cpp)
add_test(NAME HdBackgroundTest COMMAND test_hd_background)

add_executable(test_guest_memory tests/test_guest_memory.cpp)
add_test(NAME GuestMemoryTest COMMAND test_guest_memory)

add_executable(test_menu_hotkey tests/test_menu_hotkey.cpp)
add_test(NAME MenuHotkeyTest COMMAND test_menu_hotkey)

add_executable(test_menu_search tests/test_menu_search.cpp)
add_test(NAME MenuSearchTest COMMAND test_menu_search)

add_executable(test_save_transaction tests/test_save_transaction.cpp)
add_test(NAME SaveTransactionTest COMMAND test_save_transaction)

add_executable(test_area_checkpoint tests/test_area_checkpoint.cpp)
add_test(NAME AreaCheckpointTest COMMAND test_area_checkpoint)

# Legacy tests use assert(); keep checks active even in Release builds.
foreach(test_target test_rom_validator test_config test_gpu_viewport test_gpu_sync_policy test_gpu_shader_bytes test_action_system test_cheats_qol test_qol_suite test_graphics_suite test_hd_background test_guest_memory test_menu_hotkey test_menu_search test_save_transaction test_area_checkpoint)
    if(TARGET ${test_target})
        if(MSVC)
            target_compile_options(${test_target} PRIVATE /UNDEBUG)
        else()
            target_compile_options(${test_target} PRIVATE -UNDEBUG)
        endif()
    endif()
endforeach()
