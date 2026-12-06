# The project's tools, in C. Build with tools\build-tools.cmd, or from an x64 developer prompt (VS 2026) in tools/c:
#     cmake --workflow --preset tools
# The executables land in <repo>/build/tools/.
cmake_minimum_required(VERSION 3.25)
project(shhtools LANGUAGES C)

if(NOT MSVC)
    message(FATAL_ERROR "shhtools: build with MSVC")
endif()
if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "shhtools: build the tools as x64")
endif()

get_filename_component(SHH_REPO "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)
set(SHH_TOOLS_OUT "${SHH_REPO}/build/tools" CACHE PATH "where the tool executables go")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${SHH_TOOLS_OUT}$<0:>")
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

# capstone 5.0.7 (vendored), x86 for the target, PowerPC for the Xbox 360 evidence build.
file(GLOB CS_ARCH_SOURCES third_party/capstone/arch/X86/*.c third_party/capstone/arch/PowerPC/*.c)
add_library(shh_capstone STATIC third_party/capstone/cs.c third_party/capstone/Mapping.c
    third_party/capstone/MCInst.c third_party/capstone/MCInstrDesc.c third_party/capstone/MCRegisterInfo.c
    third_party/capstone/SStream.c third_party/capstone/utils.c ${CS_ARCH_SOURCES})
target_include_directories(shh_capstone PUBLIC third_party/capstone/include PRIVATE third_party/capstone)
target_compile_definitions(shh_capstone PUBLIC CAPSTONE_HAS_X86 CAPSTONE_HAS_POWERPC
    PRIVATE CAPSTONE_USE_SYS_DYN_MEM _CRT_SECURE_NO_WARNINGS)
target_compile_options(shh_capstone PRIVATE /W0 /utf-8)

set(SHH_C_FLAGS /W4 /WX /utf-8 /wd4996)
set(SHH_C_DEFS WIN32_LEAN_AND_MEAN NOMINMAX _CRT_SECURE_NO_WARNINGS)

# shhcore: PE, MSVC map, COFF, config, annotations, compile driver, function compare.
file(GLOB SHHCORE_SOURCES CONFIGURE_DEPENDS lib/*.c)
add_library(shhcore STATIC ${SHHCORE_SOURCES})
target_include_directories(shhcore PUBLIC lib)
target_compile_options(shhcore PRIVATE ${SHH_C_FLAGS})
target_compile_definitions(shhcore PUBLIC ${SHH_C_DEFS})
target_link_libraries(shhcore PUBLIC shh_capstone bcrypt)

foreach(t index match gate disasm rules sweep vtables doctor)
    add_executable(${t} tools/${t}_main.c)
    target_compile_options(${t} PRIVATE ${SHH_C_FLAGS})
    target_link_libraries(${t} PRIVATE shhcore)
endforeach()

# shaderpak: the game's shader paks; disassembles with D3DDisassemble, loaded from d3dcompiler_47.dll at run time.
add_executable(shaderpak tools/shaderpak_main.c)
target_compile_options(shaderpak PRIVATE ${SHH_C_FLAGS})
target_link_libraries(shaderpak PRIVATE shhcore)

# Regression checks run by tests/run.cmd.
add_executable(shh_tool_tests tests/tool_tests.c)
target_compile_options(shh_tool_tests PRIVATE ${SHH_C_FLAGS})
target_link_libraries(shh_tool_tests PRIVATE shhcore)

# shhpdb: the Xbox 360 PDB reader (evidence only), self-contained in lib/pdb/.
file(GLOB SHHPDB_SOURCES CONFIGURE_DEPENDS lib/pdb/*.c)
if(SHHPDB_SOURCES AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tools/pdb_main.c")
    add_library(shhpdb STATIC ${SHHPDB_SOURCES})
    target_include_directories(shhpdb PUBLIC lib/pdb)
    target_compile_options(shhpdb PRIVATE ${SHH_C_FLAGS})
    target_compile_definitions(shhpdb PUBLIC ${SHH_C_DEFS})
    add_executable(pdb tools/pdb_main.c)
    target_compile_options(pdb PRIVATE ${SHH_C_FLAGS})
    target_link_libraries(pdb PRIVATE shhpdb)
    # skeleton: PC map + X360 map + PDB -> a line-faithful unit skeleton.
    add_executable(skeleton tools/skeleton_main.c)
    target_compile_options(skeleton PRIVATE ${SHH_C_FLAGS})
    target_link_libraries(skeleton PRIVATE shhcore shhpdb)
    # seqgen: script-sequence units; reads the PDB for the owner class's members.
    add_executable(seqgen tools/seqgen_main.c)
    target_compile_options(seqgen PRIVATE ${SHH_C_FLAGS})
    target_link_libraries(seqgen PRIVATE shhcore shhpdb)
    # report: also reads the PDB (--kinds), and undecorates names with dbghelp.
    add_executable(report tools/report_main.c)
    target_compile_options(report PRIVATE ${SHH_C_FLAGS})
    target_link_libraries(report PRIVATE shhcore shhpdb dbghelp)
    # triage: why functions differ; reads the debug PDB for the home files of inline functions.
    add_executable(triage tools/triage_main.c)
    target_compile_options(triage PRIVATE ${SHH_C_FLAGS})
    target_link_libraries(triage PRIVATE shhcore shhpdb dbghelp)
    # harvest: template instances whose body matches elsewhere, instantiated in their objects' units.
    add_executable(harvest tools/harvest_main.c)
    target_compile_options(harvest PRIVATE ${SHH_C_FLAGS})
    target_link_libraries(harvest PRIVATE shhcore shhpdb dbghelp)
    # layout: a header's class layout (a VC8 probe compile) against the PDB's.
    add_executable(layout tools/layout_main.c)
    target_compile_options(layout PRIVATE ${SHH_C_FLAGS})
    target_link_libraries(layout PRIVATE shhcore shhpdb)
endif()
