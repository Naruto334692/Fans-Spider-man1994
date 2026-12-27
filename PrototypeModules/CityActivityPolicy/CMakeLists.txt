cmake_minimum_required(VERSION 3.16)
project(WebCityCityActivityPolicy LANGUAGES CXX)
include(CTest)

add_library(CityActivityPolicy
    src/CityActivityPolicy.cpp
    src/CityActivityRuntime.cpp
    src/CityAgentPolicy.cpp
)
target_include_directories(CityActivityPolicy PUBLIC include)
target_compile_features(CityActivityPolicy PUBLIC cxx_std_17)

if(MSVC)
    set(WEB_CITY_WARNING_FLAGS /W4 /WX)
else()
    set(WEB_CITY_WARNING_FLAGS -Wall -Wextra -Wpedantic -Werror)
endif()

target_compile_options(CityActivityPolicy PRIVATE ${WEB_CITY_WARNING_FLAGS})

if(BUILD_TESTING)
    add_executable(CityActivityPolicyTests tests/CityActivityPolicyTests.cpp)
    target_link_libraries(CityActivityPolicyTests PRIVATE CityActivityPolicy)
    target_compile_options(CityActivityPolicyTests PRIVATE ${WEB_CITY_WARNING_FLAGS})
    add_test(NAME CityActivityPolicyTests COMMAND CityActivityPolicyTests)

    add_executable(CityActivityRuntimeTests tests/CityActivityRuntimeTests.cpp)
    target_link_libraries(CityActivityRuntimeTests PRIVATE CityActivityPolicy)
    target_compile_options(CityActivityRuntimeTests PRIVATE ${WEB_CITY_WARNING_FLAGS})
    add_test(NAME CityActivityRuntimeTests COMMAND CityActivityRuntimeTests)

    add_executable(CityAgentPolicyTests tests/CityAgentPolicyTests.cpp)
    target_link_libraries(CityAgentPolicyTests PRIVATE CityActivityPolicy)
    target_compile_options(CityAgentPolicyTests PRIVATE ${WEB_CITY_WARNING_FLAGS})
    add_test(NAME CityAgentPolicyTests COMMAND CityAgentPolicyTests)
endif()
