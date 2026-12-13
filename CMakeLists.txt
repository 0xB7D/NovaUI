cmake_minimum_required(VERSION 3.16)
project(NovaUI VERSION 1.20.0 LANGUAGES CXX)

set(NOVA_DEMO_DEFAULT OFF)
if(WIN32 OR CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(NOVA_DEMO_DEFAULT ON)
endif()
option(NOVA_BUILD_DEMO "Build the native standalone showcase" ${NOVA_DEMO_DEFAULT})
option(NOVA_BUILD_TESTS "Build headless widget interaction tests" ON)
set(NOVA_IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party" CACHE PATH "Dear ImGui 1.92.9b source directory")

if(NOT TARGET imgui)
    add_library(imgui STATIC
        "${NOVA_IMGUI_DIR}/imgui.cpp"
        "${NOVA_IMGUI_DIR}/imgui_draw.cpp"
        "${NOVA_IMGUI_DIR}/imgui_tables.cpp"
        "${NOVA_IMGUI_DIR}/imgui_widgets.cpp")
    target_include_directories(imgui PUBLIC "${NOVA_IMGUI_DIR}")
    target_compile_features(imgui PUBLIC cxx_std_17)
endif()

add_library(nova_ui STATIC src/animation.cpp src/theme.cpp src/titlebar.cpp src/widgets.cpp src/textbox.cpp src/advanced.cpp src/components.cpp src/inputs.cpp src/layout.cpp)
add_library(Nova::UI ALIAS nova_ui)
target_compile_features(nova_ui PUBLIC cxx_std_17)
target_include_directories(nova_ui PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(nova_ui PUBLIC imgui)

if(WIN32 AND NOVA_BUILD_DEMO)
    add_executable(NovaShowcase WIN32 demo/main_win32.cpp demo/showcase.cpp
        "${NOVA_IMGUI_DIR}/backends/imgui_impl_win32.cpp"
        "${NOVA_IMGUI_DIR}/backends/imgui_impl_dx11.cpp")
    target_include_directories(NovaShowcase PRIVATE "${NOVA_IMGUI_DIR}/backends")
    target_compile_definitions(NovaShowcase PRIVATE UNICODE _UNICODE)
    target_link_libraries(NovaShowcase PRIVATE Nova::UI d3d11 dxgi d3dcompiler dwmapi user32 gdi32 imm32)
endif()

option(NOVA_BUILD_LINUX_HOST "Build optional SDL2/X11 rounded-window helper" ${NOVA_BUILD_DEMO})
if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND (NOVA_BUILD_DEMO OR NOVA_BUILD_LINUX_HOST))
    find_package(X11 REQUIRED)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2>=2.0.18)
    add_library(nova_linux STATIC platform/linux/rounded_window.cpp)
    add_library(Nova::Linux ALIAS nova_linux)
    target_compile_features(nova_linux PUBLIC cxx_std_17)
    target_include_directories(nova_linux PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
    target_link_libraries(nova_linux PUBLIC PkgConfig::SDL2 X11::X11 X11::Xext)
endif()
if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND NOVA_BUILD_DEMO)
    add_executable(NovaShowcase demo/main_linux.cpp demo/showcase.cpp
        "${NOVA_IMGUI_DIR}/backends/imgui_impl_sdl2.cpp"
        "${NOVA_IMGUI_DIR}/backends/imgui_impl_opengl3.cpp")
    target_include_directories(NovaShowcase PRIVATE "${NOVA_IMGUI_DIR}/backends")
    target_link_libraries(NovaShowcase PRIVATE Nova::UI Nova::Linux PkgConfig::SDL2 ${CMAKE_DL_LIBS})
endif()

if(NOVA_BUILD_TESTS)
    enable_testing()
    add_executable(nova_tests tests/test_nova.cpp demo/showcase.cpp)
    target_include_directories(nova_tests PRIVATE demo)
    target_link_libraries(nova_tests PRIVATE Nova::UI)
    add_test(NAME NovaUI.Interaction COMMAND nova_tests)
endif()
if(NOVA_BUILD_TESTS)
    add_executable(nova_rounding_tests tests/test_rounding.cpp)
    target_compile_features(nova_rounding_tests PRIVATE cxx_std_17)
    target_include_directories(nova_rounding_tests PRIVATE include)
    add_test(NAME NovaUI.RoundedMask COMMAND nova_rounding_tests)
endif()

option(NOVA_BUILD_EXTRAS_TESTS "Build C++20 optional module tests" OFF)
if(NOVA_BUILD_EXTRAS_TESTS)
    enable_testing()
    add_executable(nova_extras_tests tests/test_extras.cpp)
    target_compile_features(nova_extras_tests PRIVATE cxx_std_20)
    target_link_libraries(nova_extras_tests PRIVATE Nova::UI)
    add_test(NAME NovaUI.Extras COMMAND nova_extras_tests)
endif()
