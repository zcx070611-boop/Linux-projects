#include"ProcessPool.hpp"
int main()
{
    ProcessPool pp(5);
    pp.Create();
    // pp.Debug();
    int task_code = 0;
    int count=5;
    while(count--)
    {
        pp.Run();
        sleep(1);
    }

    // pp.Wait();
    pp.Stop();
    sleep(1000);
    return 0;
}