#pragma once
#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <future>
#include <atomic>
#include "logger.h"

class ThreadPool {
public:
    static ThreadPool& Instance();

    template <typename Func, typename... Args>
    auto Submit(Func&& func, Args&&... args) -> std::future<decltype(func(std::forward<Args>(args)...))>;

    void Shutdown();
    size_t GetThreadCount() const { return thread_count_; }

    ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;
    ThreadPool(ThreadPool&&) = delete;
    ThreadPool& operator=(ThreadPool&&) = delete;

private:
    ThreadPool(size_t thread_count = std::thread::hardware_concurrency());
    ~ThreadPool();
    void WorkerLoop();

    std::queue<std::function<void()>> task_queue_;
    std::mutex queue_mutex_;
    std::condition_variable cv_task_;
    std::vector<std::thread> workers_;
    std::atomic_bool stop_;
    size_t thread_count_;
    bool shutdown_flag_ = false;
};

template <typename Func, typename... Args>
auto ThreadPool::Submit(Func&& func, Args&&... args) -> std::future<decltype(func(std::forward<Args>(args)...))> {
    if (stop_) {
        LOG_ERROR("线程池已停止，无法提交新任务");
        throw std::runtime_error("ThreadPool is stopped");
    }

    using ReturnType = decltype(func(std::forward<Args>(args)...));
    auto task = std::make_shared<std::packaged_task<ReturnType()>>(
        std::bind(std::forward<Func>(func), std::forward<Args>(args)...)
    );

    std::future<ReturnType> res = task->get_future();
    {
        std::lock_guard<std::mutex> lock(queue_mutex_);
        task_queue_.emplace([task]() { (*task)(); });
    }

    cv_task_.notify_one();
    LOG_INFO("任务提交成功，当前任务队列大小：" + std::to_string(task_queue_.size()));
    return res;
}
