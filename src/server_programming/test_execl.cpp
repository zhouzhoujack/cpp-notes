#include <gtest/gtest.h>

#include <cerrno>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include <toolkit/lkGLog.h>

TEST(Exec, ExeclReplacesProcess)
{
    const pid_t child = fork();

    if (child == 0) {
        // execl 成功时不返回，直接替换为 ls 进程，输出打印到当前终端。
        // execl 失败才会返回 -1，这里用 _exit(127) 标记失败。
        ::execl("/bin/ls", "ls", static_cast<char*>(nullptr));
        
        perror("execl failed");
        ::_exit(127);
    }

    int status = 0;
    pid_t waited = 0;
    do {
        waited = waitpid(child, &status, 0);
    } while (waited == -1 && errno == EINTR);

    LOGI << "child exit status: " << status;

    ASSERT_EQ(waited, child);
    ASSERT_TRUE(WIFEXITED(status));
    EXPECT_EQ(WEXITSTATUS(status), EXIT_SUCCESS);
}


