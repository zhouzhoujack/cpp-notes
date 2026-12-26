#include <gtest/gtest.h>

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include <toolkit/lkGLog.h>

namespace {

// 调试辅助：打印子进程 PID 并等待调试器 attach（通过 /proc/self/status 的 TracerPid 判断）。
void wait_for_debugger()
{
    LOGI << "in the child process, waiting for debugger...";
    std::fflush(nullptr);

    while (true) {
        std::ifstream status("/proc/self/status");
        std::string line;
        while (std::getline(status, line)) {
            if (line.rfind("TracerPid:", 0) == 0) {
                if (std::atoi(line.c_str() + 10) != 0) {
                    return;
                }
                break;
            }
        }
        ::usleep(100 * 1000);
    }
}

}  // namespace

TEST(Fork, ParentAndChildHaveIndependentMemory)
{
    LOGI << "Starting test Fork.ParentAndChildHaveIndependentMemory";
    int value = 7;
    const pid_t child = fork();

    if (child == 0) {
        LOGI << "forked child with PID: " << getpid();
        LOGI << "parent pid: " <<getppid();

        // 调试辅助：TEST_FORK_PAUSE_CHILD=1（debug 启动）时等待独立调试器 attach；
        // 直接运行（0 或未设置）不等待。
        const char* pause_child = std::getenv("TEST_FORK_PAUSE_CHILD");
        LOGI << "TEST_FORK_PAUSE_CHILD: " << (pause_child != nullptr ? pause_child : "(null)");
        if (pause_child != nullptr && std::string(pause_child) == "1") {
            wait_for_debugger();
        }

        value = 42;
        LOGI << "In child process, setting value to " << value;
        _exit(value == 42 ? EXIT_SUCCESS : EXIT_FAILURE);
    }

    int status = 0;
    pid_t waited;
    do {
        waited = waitpid(child, &status, 0);
    } while (waited == -1 && errno == EINTR);

    LOGI << "current process pid: " << getpid();
    LOGI << "wait child pid: " << waited;

    ASSERT_EQ(waited, child);
    EXPECT_EQ(value, 7);
}
