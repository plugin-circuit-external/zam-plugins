# One of the zam-plugins as a WCLAP, CIRCUIT_FORGE_BUNDLE says which: the name of a folder in plugins/ in small letters.
# See docs/dpf.md in circuit-forge.
cmake_minimum_required(VERSION 3.25)
project(zam-plugins VERSION 4.5.0 LANGUAGES C CXX ASM)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CIRCUIT_FORGE "${CMAKE_CURRENT_LIST_DIR}/../../circuit-forge" CACHE PATH "circuit-forge checkout")
set(CIRCUIT_FORGE_BUNDLE "zamcomp" CACHE STRING "Which plugin")

set(ROOT "${CMAKE_CURRENT_LIST_DIR}/..")
set(CIRCUIT_FORGE_DPF "${ROOT}/dpf")
include("${CIRCUIT_FORGE}/cmake/circuit-forge-dpf.cmake")

set(NAME "")
foreach(candidate ZamComp ZamCompX2 ZamGate ZamGateX2 ZaMaximX2 ZamGEQ31 ZamPhono ZamEcho
        ZamDelay ZamTube ZamAutoSat ZamEQ2 ZamDynamicEQ ZamGrains ZaMultiComp ZaMultiCompX2)
    string(TOLOWER "${candidate}" lower)
    if(lower STREQUAL CIRCUIT_FORGE_BUNDLE)
        set(NAME "${candidate}")
    endif()
endforeach()
if(NOT NAME)
    message(FATAL_ERROR "No plugin is called ${CIRCUIT_FORGE_BUNDLE}")
endif()

# its description, as in port.toml
file(READ "${CMAKE_CURRENT_LIST_DIR}/port.toml" PORT)
string(REGEX MATCH "\\[bundle\\.${CIRCUIT_FORGE_BUNDLE}\\][^[]*description = \"([^\"]*)\"" _ "${PORT}")
set(DESCRIPTION "${CMAKE_MATCH_1}")

set(SRC "${ROOT}/plugins/${NAME}")
set(BUNDLE "${CMAKE_BINARY_DIR}/${CIRCUIT_FORGE_BUNDLE}.wclap")
if(EMSCRIPTEN)
    add_executable(zam "${SRC}/${NAME}Artwork.cpp" "${SRC}/${NAME}UI.cpp")
    circuit_forge_dpf_editor(zam BUNDLE "${BUNDLE}" INFO "${SRC}")
else()
    add_executable(zam "${SRC}/${NAME}Plugin.cpp")
    if(NAME STREQUAL "ZamTube")
        target_sources(zam PRIVATE "${SRC}/tonestacks.cpp" "${SRC}/triode.cpp")
    endif()
    target_compile_definitions(zam PRIVATE WCLAP_DPF_VERSION="${PROJECT_VERSION}" WCLAP_DPF_DESCRIPTION="${DESCRIPTION}")
    circuit_forge_dpf_module(zam BUNDLE "${BUNDLE}" INFO "${SRC}")
endif()
target_include_directories(zam PRIVATE "${SRC}")
