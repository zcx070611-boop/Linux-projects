# Linux-projects

我的 Linux 系统编程练习项目合集，每个项目一个文件夹，只提交源码。

## 项目列表

| 目录 | 项目 | 说明 |
| --- | --- | --- |
| myshell/ | 手写 Shell | C++ 实现的简易 shell：命令解析与执行（fork/execvp）、内建命令 cd/echo、输出重定向 |
| mystdio/ | 手写 stdio | 模拟 C 标准 IO：基于 fd 系统调用的 mFILE 流与用户级缓冲，mfopen/mfwrite/mfflush/mfclose |
| process-pool/ | 手写进程池 | pipe + fork 创建子进程，轮询派发任务码，关闭写端后 waitpid 回收 |
