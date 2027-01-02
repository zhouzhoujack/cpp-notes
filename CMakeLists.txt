cmake_minimum_required(VERSION 3.16)

project(cpp-notes LANGUAGES CXX)

# ---------------------------------------------------------------------------
# 单元测试（GoogleTest + CTest）
# 运行：ctest --test-dir build --output-on-failure
# ---------------------------------------------------------------------------
enable_testing()

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include("/home/hz/toolchain/cmake/toolchain.cmake")

find_package(GTest CONFIG REQUIRED)
find_package(toolkit REQUIRED COMPONENTS logkit)
find_package(Threads REQUIRED)

include(GoogleTest)

# 统一注册单元测试：main.cpp + <dir>/test_<name>.cpp
# 用法：add_unit_test(<name> <dir> [SOURCES ...] [LIBS ...])
function(add_unit_test name dir)
    cmake_parse_arguments(ARG "" "" "SOURCES;LIBS" ${ARGN})

    add_executable(test_${name}
        main.cpp
        ${dir}/test_${name}.cpp
        ${ARG_SOURCES})

    target_link_libraries(test_${name} PRIVATE
        GTest::gtest
        toolkit::logkit
        ${ARG_LIBS})

    gtest_discover_tests(test_${name})
endfunction()

# cpp_basic
foreach(name IN ITEMS static raii map pimpl const smart_ptr)
    add_unit_test(${name} cpp_basic)
endforeach()

# design_pattern
foreach(name IN ITEMS simple_factory abstract_factory observer signal_slot)
    add_unit_test(${name} design_pattern)
endforeach()

# singleton 需要额外的实现文件
add_unit_test(singleton design_pattern
    SOURCES design_pattern/eager_singleton.cpp)

# server_programming
foreach(name IN ITEMS fork thread atomic mutex execl)
    add_unit_test(${name} server_programming)
endforeach()

# 需要链接线程库的测试
foreach(name IN ITEMS thread atomic mutex)
    target_link_libraries(test_${name} PRIVATE Threads::Threads)
endforeach()
