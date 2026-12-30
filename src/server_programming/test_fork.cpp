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
    LOGI << "[OK] child reaped: pid=" << waited;

    EXPECT_EQ(value, 7);
    if (value == 7) {
        LOGI << "[OK] parent value untouched: " << value;
    }
}

// 非阻塞回收子进程：waitpid(pid, &status, WNOHANG)
//   - 子进程还在运行：返回 0（不阻塞调用方）
//   - 子进程已退出：返回子进程 pid，并可取到退出状态
TEST(Fork, NonBlockingWaitReapsChild)
{
    int pipe_fd[2] = {-1, -1};
    ASSERT_EQ(::pipe(pipe_fd), 0) << "pipe failed, errno=" << errno;
    LOGI << "[OK] pipe created: read_fd=" << pipe_fd[0] << ", write_fd=" << pipe_fd[1];

    const pid_t child = ::fork();
    if (child == 0) {
        // 子进程：只保留读端，阻塞等待父进程发「可以退出了」的信号
        LOGI << "child progress starting.";
        ::close(pipe_fd[1]);
        char token = 0;
        const ssize_t n = ::read(pipe_fd[0], &token, 1);
        ::close(pipe_fd[0]);
        LOGI << "child progress ending.";
        _exit(n == 1 ? EXIT_SUCCESS : EXIT_FAILURE);
    }

    ASSERT_GT(child, 0) << "fork failed, errno=" << errno;
    LOGI << "[OK] fork succeeded: child pid=" << child;
    ::close(pipe_fd[0]);  // 父进程只保留写端

    // 子进程阻塞在 read 上，此刻必然还存活：非阻塞回收应返回 0
    int status = 0;
    pid_t waited = ::waitpid(child, &status, WNOHANG);
    EXPECT_EQ(waited, 0) << "child is still running, WNOHANG should return 0";
    LOGI << "[OK] waitpid(WNOHANG) returned 0: child still running, no blocking";
    
    // 通知子进程退出
    const char token = 'x';
    ASSERT_EQ(::write(pipe_fd[1], &token, 1), 1) << "write failed, errno=" << errno;
    LOGI << "[OK] token written to child";
    ::close(pipe_fd[1]);

    // 非阻塞轮询回收，直到子进程退出（设上限，避免用例卡死）
    constexpr int kMaxRetries = 500;  // 500 * 10ms = 5s
    for (int i = 0; i < kMaxRetries; ++i) {
        waited = ::waitpid(child, &status, WNOHANG);
        LOGI << "waitpid returned: " << waited << ", errno=" << errno;
        if (waited == 0) {
            ::usleep(10 * 1000);  // 子进程还没退出，稍后再试
            continue;
        }
        if (waited == -1 && errno == EINTR) {
            continue;
        }
        break;
    }

    ASSERT_EQ(waited, child) << "child was not reaped within timeout";
    LOGI << "[OK] child reaped by waitpid: pid=" << waited;

    ASSERT_TRUE(WIFEXITED(status)) << "child should exit normally";
    LOGI << "[OK] child exited normally";

    EXPECT_EQ(WEXITSTATUS(status), EXIT_SUCCESS);
    LOGI << "[OK] child exit status=" << WEXITSTATUS(status);
}
