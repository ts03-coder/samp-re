cmake_minimum_required(VERSION 3.25)
project(samp-mcp LANGUAGES CXX)

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "samp-mcp must be configured for Win32 (x86): cmake -A Win32")
endif()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

add_library(samp-mcp SHARED src/main.cpp src/Server.cpp src/Game.cpp src/Tools.cpp src/Screenshot.cpp src/Json.h src/Game.h src/Server.h)
set_target_properties(samp-mcp PROPERTIES SUFFIX ".asi")
add_executable(mcp-host test/host.cpp)
target_link_options(mcp-host PRIVATE /BASE:0x400000 /DYNAMICBASE:NO /FIXED /INCREMENTAL:NO)

foreach(t samp-mcp mcp-host)
    # The layouts of samp structures come from the reconstruction's headers.
    target_include_directories(${t} PRIVATE src ${CMAKE_CURRENT_SOURCE_DIR}/../samp-re/src)
    target_compile_definitions(${t} PRIVATE _CRT_SECURE_NO_WARNINGS)
    target_compile_options(${t} PRIVATE /W4 /permissive- /utf-8 /Zc:__cplusplus /MP /EHa)
    target_link_options(${t} PRIVATE /SAFESEH:NO)
endforeach()
target_link_libraries(samp-mcp PRIVATE ws2_32 gdiplus user32)
target_link_libraries(mcp-host PRIVATE user32 d3d9)
