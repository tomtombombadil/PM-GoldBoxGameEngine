#include "task.h"

#include <atomic>
#include <cstdio>
#include <mutex>
#include <cerrno>
#include <csignal>
#include <sys/wait.h>
#include <unistd.h>
#include <thread>

namespace task {
namespace {

std::thread       worker;
std::mutex        lock;
std::string       out;
int               rc = 0;
std::atomic<bool> busy{false}, ready{false};

std::atomic<pid_t> child{0};              // (the running command's process - its own group's leader)

void run(std::string command)
{
    std::string got;
    int code = 127;
    int fds[2];
    if (pipe(fds) == 0) {
        const pid_t pid = fork();
        if (pid == 0) {
            // (the child: a group of its own, so stop() reaches the script's curl too; stdout into the pipe)
            setpgid(0, 0);
            dup2(fds[1], STDOUT_FILENO);
            close(fds[0]);
            close(fds[1]);
            execl("/bin/sh", "sh", "-c", command.c_str(), static_cast<char*>(nullptr));
            _exit(127);
        }
        close(fds[1]);
        if (pid > 0) {
            setpgid(pid, pid);          // (also from here: no window before the child's own call)
            child = pid;
            char buf[512];
            for (;;) {
                const ssize_t n = read(fds[0], buf, sizeof buf);
                if (n > 0) got.append(buf, static_cast<size_t>(n));
                else if (n < 0 && errno == EINTR) continue;
                else break;
            }
            int st = 0;
            while (waitpid(pid, &st, 0) < 0 && errno == EINTR) {}
            child = 0;
            code = WIFEXITED(st) ? WEXITSTATUS(st) : 126;
        }
        close(fds[0]);
    }
    {
        std::lock_guard<std::mutex> g(lock);
        out = got;
        rc = code;
    }
    ready = true;
    busy = false;
}

} // namespace

bool start(const std::string& command)
{
    if (busy) return false;
    if (worker.joinable()) worker.join();
    ready = false;
    busy = true;
    worker = std::thread(run, command);
    return true;
}

bool running() { return busy; }

void stop()
{
    if (!worker.joinable()) return;
    if (busy) {
        // (TERM to the whole group; what hasn't gone in 2 s gets KILL - the pipe then closes and the thread ends)
        if (const pid_t pid = child) kill(-pid, SIGTERM);
        for (int i = 0; i < 200 && busy; ++i) usleep(10000);
        if (const pid_t pid = child) if (busy) kill(-pid, SIGKILL);
    }
    worker.join();
}

bool finished(std::string& output, int& code)
{
    if (!ready) return false;
    if (worker.joinable()) worker.join();
    std::lock_guard<std::mutex> g(lock);
    output = out;
    code = rc;
    ready = false;
    return true;
}

std::string quoted(const std::string& text)
{
    std::string q = "'";
    for (char c : text) {
        if (c == '\'') q += "'\\''";
        else q += c;
    }
    return q + "'";
}

std::string field(const std::string& output, const char* key)
{
    const std::string k = std::string(key) + " ";
    size_t p = 0;
    while (p < output.size()) {
        size_t e = output.find('\n', p);
        if (e == std::string::npos) e = output.size();
        if (output.compare(p, k.size(), k) == 0) return output.substr(p + k.size(), e - p - k.size());
        p = e + 1;
    }
    return "";
}

} // namespace task
