#include "thread_pool.h"
ThreadPool& ThreadPool::Instance()
{
    static ThreadPool ins;
    return ins;
}
ThreadPool::ThreadPool(size_t thread_count)
   : stop_(false),thread_count_(thread_count)
{
    LOG_FATAL("初始化线程池，线程数：" + std::to_string(thread_count));
    for(size_t i=0;i<thread_count;++i)
    {
        workers_.emplace_back(&ThreadPool::WorkerLoop,this);
    }
}
ThreadPool::~ThreadPool()
{
    Shutdown();
}
void ThreadPool::WorkerLoop()
{
    while ((true))
    {
        std::function<void()> task;
        {
        std::unique_lock<std::mutex> lock(queue_mutex_);
        cv_task_.wait(lock, [this](){
         return stop_ || !task_queue_.empty();
        });
        if(stop_ &&task_queue_.empty())
        {
            LOG_INFO("一条工作线程退出");
            return;
        }
    task = std::move(task_queue_.front());
    task_queue_.pop();
    LOG_INFO("取出任务，剩余任务：" + std::to_string(task_queue_.size()));
   }
   task();
 }
}
void ThreadPool::Shutdown()
{
    if (shutdown_flag_)
    {
        return;
    }
    stop_.store(true);
    shutdown_flag_ = true;
    LOG_INFO("开始关闭线程池，唤醒所有线程");
    cv_task_.notify_all();
    for(auto& workers : workers_)
    {
        if(workers.joinable())
        {
            workers.join();
        }
    }
    workers_.clear();
    LOG_INFO("线程池关闭完成");
}
