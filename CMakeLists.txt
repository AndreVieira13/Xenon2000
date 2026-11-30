cmake_minimum_required(VERSION 3.25)
project(EngineProject LANGUAGES CXX)

# ---------------------------------------------------------------------------
# Global settings -- C++20 strictly, no compiler-specific extensions
# ---------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Organize targets neatly into folders in Visual Studio / Xcode
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# ---------------------------------------------------------------------------
# Third-party dependencies (provided by vcpkg via vcpkg.json manifest)
# ---------------------------------------------------------------------------
find_package(SDL3 3.4 CONFIG REQUIRED)
find_package(box2d CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)

# ---------------------------------------------------------------------------
# Warnings helper -- called on every target
# ---------------------------------------------------------------------------
function(enable_warnings target)
    if (MSVC)
        target_compile_options(${target} PRIVATE /W4)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

# ---------------------------------------------------------------------------
# AddressSanitizer option (enabled via the 'asan' preset)
# ---------------------------------------------------------------------------
option(ENGINE_ENABLE_ASAN "Build with AddressSanitizer" OFF)

if (ENGINE_ENABLE_ASAN)
    if (MSVC)
        # /RTC (on by default in Debug) is incompatible with /fsanitize=address.
        string(REGEX REPLACE "/RTC[^ ]*" "" CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG}")
        add_compile_options(/fsanitize=address /Zi)
        add_link_options(/INCREMENTAL:NO)
    else()
        add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
        add_link_options(-fsanitize=address)
    endif()
endif()

# ---------------------------------------------------------------------------
# Separate Engine library and Game executable targets
# ---------------------------------------------------------------------------
add_subdirectory(engine)
add_subdirectory(game)

# Make Xenon2000 the default startup project in Visual Studio (F5)
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT Xenon2000)
