cmake_minimum_required(VERSION 3.16)
project(WebCityCityActivityPolicy LANGUAGES CXX)
include(CTest)

add_library(CityActivityPolicy
    src/CityActivityPolicy.cpp
    src/CityActivityRuntime.cpp
)
target_include_directories(CityActivityPolicy PUBLIC include)
target_compile_features(CityActivityPolicy PUBLIC cxx_std_17)
target_compile_options(CityActivityPolicy PRIVATE -Wall -Wextra -Wpedantic -Werror)

if(BUILD_TESTING)
    add_executable(CityActivityPolicyTests tests/CityActivityPolicyTests.cpp)
    target_link_libraries(CityActivityPolicyTests PRIVATE CityActivityPolicy)
    target_compile_options(CityActivityPolicyTests PRIVATE -Wall -Wextra -Wpedantic -Werror)
    add_test(NAME CityActivityPolicyTests COMMAND CityActivityPolicyTests)

    add_executable(CityActivityRuntimeTests tests/CityActivityRuntimeTests.cpp)
    target_link_libraries(CityActivityRuntimeTests PRIVATE CityActivityPolicy)
    target_compile_options(CityActivityRuntimeTests PRIVATE -Wall -Wextra -Wpedantic -Werror)
    add_test(NAME CityActivityRuntimeTests COMMAND CityActivityRuntimeTests)
endif()
