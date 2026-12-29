cmake_minimum_required(VERSION 3.16)
project(WebCityEnemySquadPolicy LANGUAGES CXX)
include(CTest)

add_library(EnemySquadPolicy src/EnemySquadPolicy.cpp)
target_include_directories(EnemySquadPolicy PUBLIC include)
target_compile_features(EnemySquadPolicy PUBLIC cxx_std_17)

if(MSVC)
    set(WEB_CITY_WARNING_FLAGS /W4 /WX)
else()
    set(WEB_CITY_WARNING_FLAGS -Wall -Wextra -Wpedantic -Werror -fno-exceptions)
endif()

target_compile_options(EnemySquadPolicy PRIVATE ${WEB_CITY_WARNING_FLAGS})

if(BUILD_TESTING)
    add_executable(EnemySquadPolicyTests tests/EnemySquadPolicyTests.cpp)
    target_link_libraries(EnemySquadPolicyTests PRIVATE EnemySquadPolicy)
    target_compile_options(EnemySquadPolicyTests PRIVATE ${WEB_CITY_WARNING_FLAGS})
    add_test(NAME EnemySquadPolicyTests COMMAND EnemySquadPolicyTests)
endif()
