#include "logger.h"
#include "thread_pool.h"
#include <chrono>

// 测试任务1：带返回值
int Calc(int x, int y)
{
    LOG_INFO("计算任务：" + std::to_string(x) + " + " + std::to_string(y));
    std::this_thread::sleep_for(std::chrono::milliseconds(80));
    return x + y;
}

// 测试任务2：无返回值
void PrintInfo(int num)
{
    LOG_WARN("普通任务执行，序号：" + std::to_string(num));
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
}

int main()
{
    LOG_INFO("程序启动");
    auto& pool = ThreadPool::Instance();

    // 保存带返回任务的future
    std::vector<std::future<int>> res_list;

    // 提交10个任务
    for (int i = 1; i <= 10; i++)
    {
        res_list.emplace_back(pool.Submit(Calc, i, i * 2));
        pool.Submit(PrintInfo, i);
    }

    // 获取所有计算结果
    for (auto& f : res_list)
    {
        LOG_INFO("计算结果：" + std::to_string(f.get()));
    }

    LOG_INFO("所有任务提交并执行完毕，准备关闭线程池");
    pool.Shutdown();
    LOG_INFO("程序正常退出");
    return 0;
}