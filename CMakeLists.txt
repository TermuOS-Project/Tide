cmake_minimum_required(VERSION 3.20)

if(NOT DEFINED TERMUOS_ROOT)
    set(TERMUOS_ROOT "${CMAKE_SOURCE_DIR}")
endif()

include(${TERMUOS_ROOT}/cmake/FreestandingUser.cmake)

set(TIDE_SRCS
    src/main.cpp
)

set(TSYS_CRT0 "${TERMUOS_ROOT}/tsys/lib/crt0.S")

add_executable(tide.tsys
    ${TSYS_CRT0}
    ${TIDE_SRCS}
)

set_source_files_properties(${TSYS_CRT0} PROPERTIES LANGUAGE ASM)

target_include_directories(tide.tsys PRIVATE
    ${TERMUOS_ROOT}/usr/lib/tlibc/include
    ${TERMUOS_ROOT}/usr/lib/libtermuos/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_compile_options(tide.tsys PRIVATE
    ${TERMUOS_USER_CFLAGS}
    $<$<COMPILE_LANGUAGE:CXX>:-std=c++20 -fno-exceptions -fno-rtti>
)

target_link_options(tide.tsys PRIVATE
    ${TERMUOS_USER_LDFLAGS}
    -Wl,-e,_start
)

target_link_libraries(tide.tsys PRIVATE termuos tlibc)

set_target_properties(tide.tsys PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tsys"
    OUTPUT_NAME "tide.tsys"
    SUFFIX ""
    LINKER_LANGUAGE CXX
)

add_custom_target(tide DEPENDS tide.tsys)