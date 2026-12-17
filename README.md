# lightweight-trace-system

用 C++17 实现的轻量级**链路追踪系统**学习项目（当前处于基础组件阶段）：先搭好全局单例线程池与线程安全日志模块，再逐步扩展 Trace / Span 上下文、采集与展示。

## 当前已实现

| 模块 | 说明 | 文件 |
|---|---|---|
| 线程池 `ThreadPool` | 全局单例；默认线程数为 `hardware_concurrency()`；`Submit` 支持任意可调用对象与参数，返回 `std::future`；`std::mutex` + `std::condition_variable` + 任务队列；支持 `Shutdown` 优雅退出；禁止拷贝与移动 | `include/thread_pool.h`、`src/thread_pool.cpp` |
| 日志 `Logger` | 单例；`INFO / WARN / ERROR / FATAL` 四级日志；`std::mutex` 保护写入；输出带时间戳与级别，写入日志文件；提供 `LOG_INFO` 等宏 | `include/logger.h`、`src/logger.cpp` |
| 示例 | 提交 10 组带返回值任务与无返回值任务，演示 `future.get()` 收集结果与关闭流程 | `main.cpp` |

## 目录结构

```text
lightweight-trace-system/
├── CMakeLists.txt
├── main.cpp
├── include/
│   ├── logger.h
│   └── thread_pool.h
├── src/
│   ├── logger.cpp
│   └── thread_pool.cpp
└── bin/demo            # 已编译的 Linux 可执行文件
```

## 构建与运行

- 环境：Linux，g++（支持 C++17），CMake ≥ 3.14

```bash
cmake -S . -B build
cmake --build build
./bin/demo
```

运行后会向日志文件写入任务提交、告警与计算结果等信息，并正常关闭线程池退出。

## 设计要点

- **返回值支持**：通过 `std::packaged_task` 包装任务，`Submit` 的返回类型由 `decltype(func(args...))` 推导，调用方用 `std::future` 获取结果或异常。
- **生命周期**：`stop_` 为 `std::atomic_bool`，停止后提交任务会记录错误日志并抛出 `std::runtime_error`；析构时通知所有工作线程并 `join`。
- **日志线程安全**：单例内部持有 `std::mutex`，避免多线程写入交错。

## 后续计划

- [ ] 定义 Trace / Span 数据结构与上下文传播（`trace_id` / `span_id` / `parent_id`）
- [ ] 提供 RAII Span 守卫，自动记录开始、结束与耗时
- [ ] 线程池任务携带 Trace 上下文，支持跨线程传递
- [ ] 异步批量上报与本地文件/控制台输出
- [ ] 增加单元测试与压测示例

## License

个人学习项目，未声明开源许可证。
