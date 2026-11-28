#pragma once
#include <iostream>
#include <vector>
#include <unistd.h>
#include <cstdlib>
#include <string>
#include <sys/wait.h>
#include "Task.hpp"
// 描述
class Channel
{
public:
    Channel(int wfd, pid_t subid) : _wfd(wfd), _subid(subid)
    {
        _name = "channel-" + std::to_string(_wfd) + "-" + std::to_string(_subid);
    };
    void Close()
    {
        close(_wfd);
        _wfd = -1;
    }
    void Wait()
    {
        pid_t id = waitpid(_subid, nullptr, 0);
    }
    ~Channel() {};
    void Send(int code)
    {
        int n = write(_wfd, &code, sizeof(code));
    }
    int Fd()
    {
        return _wfd;
    }
    pid_t Id()
    {
        return _subid;
    }
    std::string Name()
    {
        return _name;
    }

private:
    int _wfd;
    pid_t _subid;
    std::string _name;
};
// 组织
class ChannelManager
{
public:
    ChannelManager() : _next(0) {};
    bool Insert(int wfd, pid_t subid)
    {
        Channel c(wfd, subid);
        _channels.emplace_back(c);
        return true;
    }
    Channel &Select()
    {
        auto &c = _channels[_next];
        _next++;
        _next %= _channels.size();
        return c;
    }
    void Stopsubprocess()
    {
        for (auto &c : _channels)
        {
            c.Close();
            std::cout << "关闭" << c.Name() << std::endl;
        }
    }
    void Waitsubprocess()
    {
        for (auto &c : _channels)
        {
            c.Wait();
            std::cout << "等待" << c.Name() << std::endl;
        }
    }
    void CloseAllFd()
    {
        for (auto &c : _channels)
        {
            c.Close();
        }
    }
    ~ChannelManager() {};

private:
    std::vector<Channel> _channels;
    int _next;
};
class ProcessPool
{
public:
    ProcessPool(int process_num) : _process_num(process_num)
    {
        _tm.Register(PrintLog);
        _tm.Register(Download);
        _tm.Register(Upload);
    };
    void Work(int rfd)
    {
        while (true)
        {
            int code;
            ssize_t n = read(rfd, &code, sizeof(code));
            if (n < 0)
            {
                std::cout << "读取错误" << std::endl;
                break;
            }
            else if (n == 0)
            {
                std::cout << "子进程退出" << std::endl;
                break;
            }
            else
            {
                if (n != sizeof(code))
                {
                    continue;
                }
                std::cout << "子进程[" << getpid() << "]收到一个任务码";
                _tm.Execute(code);
            }
        }
    }
    void Run()
    {
        // 0.选一个任务码
        int tasknode = _tm.Code();
        // 1.选择一个子进程
        auto &c = _cm.Select();
        std::cout << "选择了一个子进程" << c.Name() << std::endl;
        // 2.发送任务
        c.Send(tasknode);
        std::cout << "发送了一个任务码：" << tasknode << std::endl;
    }
    // 启动进程池
    bool Create()
    {
        for (int i = 0; i < _process_num; i++)
        {
            // 1.创建管道
            int pipefd[2] = {0};
            int n = pipe(pipefd);
            if (n < 0)
            {
                return false;
            }
            // 2.创建子进程
            int subid = fork();
            if (subid < 0)
            {
                return false;
            }
            else if (subid == 0)
            {
                // 子进程(读)
                close(pipefd[1]);
                _cm.CloseAllFd();
                Work(pipefd[0]);
                close(pipefd[0]);
                _exit(0);
            }
            else
            {
                // 父进程（写）
                close(pipefd[0]);
                _cm.Insert(pipefd[1], subid);
            }
        }
        return true;
    }
    void Stop()
    {
        // 关闭所有父进程的wfd接口
        _cm.Stopsubprocess();
        // 回收所有子进程
        _cm.Waitsubprocess();
    }
    ~ProcessPool() {};

private:
    ChannelManager _cm;
    int _process_num;
    Task_manager _tm;
};
