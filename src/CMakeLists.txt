set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include("/home/hz/toolchain/cmake/toolchain.cmake")

find_package(GTest CONFIG REQUIRED)
find_package(toolkit REQUIRED COMPONENTS logkit)
find_package(Threads REQUIRED)
include(GoogleTest)

add_executable(test_static
    main.cpp
    cpp_basic/test_static.cpp)

target_link_libraries(test_static PRIVATE
    GTest::gtest
    toolkit::logkit)

gtest_discover_tests(test_static)

add_executable(test_raii
    main.cpp
    cpp_basic/test_raii.cpp)

target_link_libraries(test_raii PRIVATE
    GTest::gtest
    toolkit::logkit)

gtest_discover_tests(test_raii)

add_executable(test_map
    main.cpp
    cpp_basic/test_map.cpp)

target_link_libraries(test_map PRIVATE
    GTest::gtest
    toolkit::logkit)

gtest_discover_tests(test_map)

add_executable(test_pimpl
    main.cpp
    cpp_basic/test_pimpl.cpp)

target_link_libraries(test_pimpl PRIVATE
    GTest::gtest
    toolkit::logkit)

gtest_discover_tests(test_pimpl)

add_executable(test_singleton
    main.cpp
    design_pattern/eager_singleton.cpp
    design_pattern/test_singleton.cpp)

target_link_libraries(test_singleton PRIVATE
    GTest::gtest
    toolkit::logkit)

gtest_discover_tests(test_singleton)

add_executable(test_simple_factory
    main.cpp
    design_pattern/test_simple_factory.cpp)

target_link_libraries(test_simple_factory PRIVATE
    GTest::gtest
    toolkit::logkit)

gtest_discover_tests(test_simple_factory)

add_executable(test_abstract_factory
    main.cpp
    design_pattern/test_abstract_factory.cpp)

target_link_libraries(test_abstract_factory PRIVATE
    GTest::gtest
    toolkit::logkit)

gtest_discover_tests(test_abstract_factory)

add_executable(test_observer
    main.cpp
    design_pattern/test_observer.cpp)

target_link_libraries(test_observer PRIVATE
    GTest::gtest
    toolkit::logkit)

gtest_discover_tests(test_observer)

add_executable(test_signal_slot
    main.cpp
    design_pattern/test_signal_slot.cpp)

target_link_libraries(test_signal_slot PRIVATE
    GTest::gtest
    toolkit::logkit)

gtest_discover_tests(test_signal_slot)

add_executable(test_fork
    main.cpp
    server_programming/test_fork.cpp)

target_link_libraries(test_fork PRIVATE
    GTest::gtest
    toolkit::logkit)

gtest_discover_tests(test_fork)

add_executable(test_thread
    main.cpp
    server_programming/test_thread.cpp)

target_link_libraries(test_thread PRIVATE
    GTest::gtest
    toolkit::logkit
    Threads::Threads)

gtest_discover_tests(test_thread)

add_executable(test_execl
    main.cpp
    server_programming/test_execl.cpp)

target_link_libraries(test_execl PRIVATE
    GTest::gtest
    toolkit::logkit)

gtest_discover_tests(test_execl)
