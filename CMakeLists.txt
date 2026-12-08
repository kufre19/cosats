cmake_minimum_required(VERSION 3.16)

project(Cosats LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" CACHE STRING "" FORCE)
list(APPEND CMAKE_PREFIX_PATH "/usr/include/vcpkg/installed/x64-linux")
set(DCPR_USE_SYSTEM_CURL ON)
set(DBUILD_SHARED_LIBS OFF)
set(DBUILD_SHARED_LIBS OFF)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(cpr CONFIG REQUIRED)

add_executable(cosats 
src/main.cpp
src/Agent/Agent.cpp
src/Models/Models.cpp
src/Models/Adapter.cpp

)

target_link_libraries(cosats PRIVATE cpr::cpr)

if (MSVC)
    target_compile_options(cosats PRIVATE /W4)
else()
    target_compile_options(cosats PRIVATE -Wall -Wextra -Wpedantic)
endif()