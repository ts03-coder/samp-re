cmake_minimum_required(VERSION 3.25)
project(samp-re LANGUAGES CXX)

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "samp-re must be configured for Win32 (x86): cmake -A Win32")
endif()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")  # static CRT, same as the original

file(GLOB_RECURSE SAMP_RE_SOURCES CONFIGURE_DEPENDS src/*.cpp src/*.h)
add_library(samp-re SHARED ${SAMP_RE_SOURCES})

target_include_directories(samp-re PRIVATE src)
target_compile_definitions(samp-re PRIVATE _CRT_SECURE_NO_WARNINGS UNICODE=0 $<$<CONFIG:Debug>:SAMP_RE_LOG>)   # only Debug writes samp-re.log
target_compile_options(samp-re PRIVATE /W4 /permissive- /utf-8 /Zc:__cplusplus /MP)
target_link_options(samp-re PRIVATE /SAFESEH:NO /MAP)

# Hybrid mode: a plugin for an ASI loader.
set_target_properties(samp-re PROPERTIES SUFFIX ".asi")

# Copy to the game folder: cmake -DSAMP_RE_GAME_DIR="D:/Games/GTA_San_Andreas"
if(SAMP_RE_GAME_DIR)
    add_custom_command(TARGET samp-re POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:samp-re> "${SAMP_RE_GAME_DIR}/")
endif()

# Our own samp.dll that replaces the original: the same code plus standalone/.
# Build: cmake --build build --config RelWithDebInfo --target samp
enable_language(ASM_MASM)
# BASS and D3DX 9.25 aren't in the Windows SDK. They are linked statically, so that the system loader loads them before DllMain.
set(IMPORT_LIBS)
foreach(name BASS d3dx9_25)
    set(lib "${CMAKE_CURRENT_BINARY_DIR}/standalone/${name}.lib")
    add_custom_command(OUTPUT "${lib}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/standalone"
        COMMAND "${CMAKE_AR}" /nologo /machine:x86 "/def:${CMAKE_CURRENT_SOURCE_DIR}/standalone/${name}.def" "/out:${lib}"
        DEPENDS standalone/${name}.def)
    list(APPEND IMPORT_LIBS "${lib}")
endforeach()
file(GLOB SAMP_DATA CONFIGURE_DEPENDS standalone/data/*.inc)
add_library(samp SHARED EXCLUDE_FROM_ALL ${SAMP_RE_SOURCES} standalone/Standalone.cpp standalone/Data.cpp standalone/Data.h
    standalone/image.asm standalone/samp.rc ${SAMP_DATA} ${IMPORT_LIBS})
target_include_directories(samp PRIVATE src standalone)
target_compile_definitions(samp PRIVATE SAMP_RE_STANDALONE _CRT_SECURE_NO_WARNINGS UNICODE=0 $<$<CONFIG:Debug>:SAMP_RE_LOG>)
target_compile_options(samp PRIVATE $<$<COMPILE_LANGUAGE:CXX>:/W4 /permissive- /utf-8 /Zc:__cplusplus /MP>)
target_link_options(samp PRIVATE /SAFESEH:NO /MAP /INCREMENTAL:NO /BASE:0x10000000 /DYNAMICBASE:NO /INCLUDE:_samp_static_imports)
target_link_libraries(samp PRIVATE ws2_32 ${IMPORT_LIBS})
add_executable(samp-launch EXCLUDE_FROM_ALL standalone/launcher.cpp)
target_compile_options(samp-launch PRIVATE /W4 /permissive- /utf-8)
target_compile_definitions(samp-launch PRIVATE _CRT_SECURE_NO_WARNINGS)
add_dependencies(samp samp-launch)
