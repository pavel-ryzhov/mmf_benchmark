cmake_minimum_required(VERSION 3.31)
project(mmf_benchmark LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/O2 /GL)
else()
    add_compile_options(-O3 -march=native)
endif()

if (NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif ()

include_directories(include)

set(COMMON_SOURCES
        src/main.cpp
        src/Benchmark.cpp
)

if (WIN32)
    set(PLATFORM_SOURCES
            src/platform/windows/WindowsMemoryMappedFile.cpp
            src/platform/windows/WindowsStandardIO.cpp
    )
elseif (UNIX)
    set(PLATFORM_SOURCES
            src/platform/linux/LinuxMemoryMappedFile.cpp
            src/platform/linux/LinuxStandardIO.cpp
    )
else ()
    message(FATAL_ERROR "Unsupported operating system!")
endif ()

add_executable(mmf_benchmark ${COMMON_SOURCES} ${PLATFORM_SOURCES})