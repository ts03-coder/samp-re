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
target_compile_definitions(samp-re PRIVATE _CRT_SECURE_NO_WARNINGS UNICODE=0)
target_compile_options(samp-re PRIVATE /W4 /permissive- /utf-8 /Zc:__cplusplus /MP)
target_link_options(samp-re PRIVATE /SAFESEH:NO /MAP)

# Hybrid mode: a plugin for an ASI loader.
set_target_properties(samp-re PROPERTIES SUFFIX ".asi")

# Copy to the game folder: cmake -DSAMP_RE_GAME_DIR="D:/Games/GTA_San_Andreas"
if(SAMP_RE_GAME_DIR)
    add_custom_command(TARGET samp-re POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:samp-re> "${SAMP_RE_GAME_DIR}/")
endif()

# Our own samp.dll that replaces the original: the same code plus standalone/. ../bin/samp.dll is needed only at build time,
# for its data tables (.rdata, .data). Build: cmake --build build --config RelWithDebInfo --target samp
option(SAMP_RE_LOG "Our own samp.dll writes samp-re.log" ON)
set(SAMP_ORIGINAL "${CMAKE_CURRENT_SOURCE_DIR}/../bin/samp.dll" CACHE FILEPATH "The original samp.dll 0.3.7-R3-1")
find_package(Python3 COMPONENTS Interpreter)
if(Python3_FOUND AND EXISTS "${SAMP_ORIGINAL}")
    set(IMAGE_DIR "${CMAKE_CURRENT_BINARY_DIR}/standalone")
    add_custom_command(
        OUTPUT "${IMAGE_DIR}/image.obj" "${IMAGE_DIR}/imports.inc" "${IMAGE_DIR}/BASS.lib" "${IMAGE_DIR}/d3dx9_25.lib"
        COMMAND ${Python3_EXECUTABLE} -X utf8 "${CMAKE_CURRENT_SOURCE_DIR}/standalone/mkimage.py" "${SAMP_ORIGINAL}" "${IMAGE_DIR}"
        COMMAND "${CMAKE_AR}" /nologo /machine:x86 "/def:${IMAGE_DIR}/BASS.def" "/out:${IMAGE_DIR}/BASS.lib"
        COMMAND "${CMAKE_AR}" /nologo /machine:x86 "/def:${IMAGE_DIR}/d3dx9_25.def" "/out:${IMAGE_DIR}/d3dx9_25.lib"
        DEPENDS standalone/mkimage.py "${SAMP_ORIGINAL}")
    set_source_files_properties("${IMAGE_DIR}/image.obj" PROPERTIES EXTERNAL_OBJECT TRUE GENERATED TRUE)
    add_library(samp SHARED EXCLUDE_FROM_ALL ${SAMP_RE_SOURCES} standalone/Standalone.cpp standalone/samp.rc "${IMAGE_DIR}/image.obj" "${IMAGE_DIR}/imports.inc")
    target_include_directories(samp PRIVATE src "${IMAGE_DIR}")
    target_compile_definitions(samp PRIVATE SAMP_RE_STANDALONE _CRT_SECURE_NO_WARNINGS UNICODE=0 $<$<BOOL:${SAMP_RE_LOG}>:SAMP_RE_LOG>)
    target_compile_options(samp PRIVATE $<$<COMPILE_LANGUAGE:CXX>:/W4 /permissive- /utf-8 /Zc:__cplusplus /MP>)
    target_link_options(samp PRIVATE /SAFESEH:NO /MAP /INCREMENTAL:NO /BASE:0x10000000 /DYNAMICBASE:NO /INCLUDE:_samp_static_imports)
    target_link_libraries(samp PRIVATE ws2_32 "${IMAGE_DIR}/BASS.lib" "${IMAGE_DIR}/d3dx9_25.lib")
    add_executable(samp-launch EXCLUDE_FROM_ALL standalone/launcher.cpp)
    target_compile_options(samp-launch PRIVATE /W4 /permissive- /utf-8)
    target_compile_definitions(samp-launch PRIVATE _CRT_SECURE_NO_WARNINGS)
    add_dependencies(samp samp-launch)
endif()
