cmake_minimum_required(VERSION 3.14)

project(laba_6)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(laba6
    include/npc.h
    include/npc_types.h
    include/dungeon.h
    include/factories.h
    include/observer.h
    include/visitor.h
    src/npc.cpp
    src/dungeon.cpp
    src/factories.cpp
    src/observer.cpp
    src/visitor.cpp
    src/main.cpp
)

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.17.0
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(tests 
    tests/main_test.cpp
    tests/battle_test.cpp
    tests/factory_test.cpp
    src/npc.cpp
    src/dungeon.cpp
    src/factories.cpp
    src/observer.cpp
    src/visitor.cpp
)

target_link_libraries(tests GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(tests)