if(NOT DEFINED DXIL_FILE OR NOT DEFINED SPIRV_FILE OR NOT DEFINED OUTPUT_FILE)
    message(FATAL_ERROR "DXIL_FILE, SPIRV_FILE and OUTPUT_FILE are required")
endif()

function(embed_shader input_file symbol_name output_variable)
    if(NOT EXISTS "${input_file}")
        message(FATAL_ERROR "Compiled shader not found: ${input_file}")
    endif()
    file(READ "${input_file}" shader_hex HEX)
    if(shader_hex STREQUAL "")
        message(FATAL_ERROR "Compiled shader is empty: ${input_file}")
    endif()
    string(REGEX REPLACE "([0-9a-fA-F][0-9a-fA-F])" "0x\\1," shader_bytes "${shader_hex}")
    set(${output_variable} "inline constexpr std::uint8_t ${symbol_name}[] = {${shader_bytes}};\n"
        PARENT_SCOPE)
endfunction()

embed_shader("${DXIL_FILE}" "kAriaGpuDxil" dxil_declaration)
embed_shader("${SPIRV_FILE}" "kAriaGpuSpirv" spirv_declaration)

get_filename_component(output_directory "${OUTPUT_FILE}" DIRECTORY)
file(MAKE_DIRECTORY "${output_directory}")
file(WRITE "${OUTPUT_FILE}"
    "#pragma once\n#include <cstdint>\nnamespace aria::graphics {\n"
    "${dxil_declaration}${spirv_declaration}} // namespace aria::graphics\n")
