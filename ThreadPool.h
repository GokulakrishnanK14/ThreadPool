#include <queue>
#pragma once
#include <vector>
#include <thread>
#include <atomic>
#include <functional>
#include <future>
#include <type_traits>
#include <memory>

#include "LockFreeQueue.h"

using namespace std;

class ThreadPool {
private:
	vector<thread> workers;
	LockFreeQueue<function<void()>> tasks;
	size_t numThreads;
	atomic<bool> stop;
	atomic<int> pendingTasks;

public:
	ThreadPool(size_t numThreads);
	~ThreadPool();

	template<typename F, typename... Args>
	auto submit_task(F&& f, Args&&... args)
		-> std::future<std::invoke_result_t<F, Args...>>;

};

template<typename F, typename... Args>
auto ThreadPool::submit_task(F&& f, Args&&... args)
-> std::future<std::invoke_result_t<F, Args...>>
{
	using return_type = std::invoke_result_t<F, Args...>;

	auto task = std::make_shared<std::packaged_task<return_type()>>(
		std::bind(std::forward<F>(f), std::forward<Args>(args)...)
	);

	std::future<return_type> res = task->get_future();

	tasks.push([task]() { (*task)(); });

	pendingTasks.fetch_add(1, std::memory_order_acq_rel);

	return res;
}