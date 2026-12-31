cmake_minimum_required(VERSION 3.24)
project(WCCSimulationGDExtension VERSION 0.9.9 LANGUAGES CXX)
include(FetchContent)

set(GODOTCPP_API_VERSION "4.8" CACHE STRING "Godot GDExtension API version" FORCE)
set(GODOTCPP_TARGET "template_debug" CACHE STRING "godot-cpp build target" FORCE)
set(GODOTCPP_PRECISION "single" CACHE STRING "Godot real_t precision" FORCE)
set(GODOTCPP_DISABLE_EXCEPTIONS ON CACHE BOOL "Disable exceptions in godot-cpp" FORCE)

FetchContent_Declare(godot-cpp
    GIT_REPOSITORY https://github.com/godotengine/godot-cpp.git
    GIT_TAG 10.0.1-stable
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(godot-cpp)
if(NOT TARGET godot-cpp)
    message(FATAL_ERROR "godot-cpp target was not created; check the pinned dependency and CMake configuration.")
endif()

add_library(wcc_simulation_extension SHARED
    src/register_types.cpp
    src/wcc_simulation_bridge.cpp
    ../src/simulation_core.cpp
)
target_compile_features(wcc_simulation_extension PRIVATE cxx_std_17)
target_include_directories(wcc_simulation_extension PRIVATE ../include src)
target_link_libraries(wcc_simulation_extension PRIVATE godot-cpp)

set(WCC_EXTENSION_OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/out")
set_target_properties(wcc_simulation_extension PROPERTIES
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
    RUNTIME_OUTPUT_DIRECTORY "${WCC_EXTENSION_OUTPUT_DIR}"
    LIBRARY_OUTPUT_DIRECTORY "${WCC_EXTENSION_OUTPUT_DIR}"
    ARCHIVE_OUTPUT_DIRECTORY "${WCC_EXTENSION_OUTPUT_DIR}"
)
if(WIN32)
    set_target_properties(wcc_simulation_extension PROPERTIES
        PREFIX "" OUTPUT_NAME "wcc_simulation.windows.template_debug.x86_64" SUFFIX ".dll")
elseif(APPLE)
    set_target_properties(wcc_simulation_extension PROPERTIES
        PREFIX "lib" OUTPUT_NAME "wcc_simulation.macos.template_debug" SUFFIX ".dylib")
else()
    set_target_properties(wcc_simulation_extension PROPERTIES
        PREFIX "lib" OUTPUT_NAME "wcc_simulation.linux.template_debug.x86_64" SUFFIX ".so")
endif()
foreach(config DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
    set_target_properties(wcc_simulation_extension PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY_${config} "${WCC_EXTENSION_OUTPUT_DIR}"
        LIBRARY_OUTPUT_DIRECTORY_${config} "${WCC_EXTENSION_OUTPUT_DIR}"
        ARCHIVE_OUTPUT_DIRECTORY_${config} "${WCC_EXTENSION_OUTPUT_DIR}")
endforeach()
