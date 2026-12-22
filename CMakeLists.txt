cmake_minimum_required(VERSION 3.16)

project(cpp-notes LANGUAGES CXX)

# ---------------------------------------------------------------------------
# 单元测试（GoogleTest + CTest）
# 运行：ctest --test-dir build --output-on-failure
# ---------------------------------------------------------------------------
enable_testing()

add_subdirectory(src)
