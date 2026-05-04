#include "ThreadPool.h"

ThreadPool::ThreadPool(size_t numThreads) : numThreads(numThreads) {
	for (int i = 0; i < numThreads; i++) {
		workers.push_back(thread([this] {
			while (true) {
				function<void()> task;
				{
					unique_lock<mutex> lock(this->queueMutex);
					this->condition.wait(lock,
						([this] { return !this->tasks.empty()
							|| this->stop;
						}));

					if (this->stop)
					{
						return;
					}
					task = move(this->tasks.front());
					this->tasks.pop();
				}
				task();
			}
			}));
	}
}

ThreadPool::~ThreadPool() {
	for(auto & worker : workers) {
		worker.join();
	}
}

template<typename F, typename... Args>
auto ThreadPool::submit_task(F&& f, Args&&... args)
-> std::future<std::invoke_result_t<F, Args...>>
{
	using return_type = std::invoke_result_t<F, Args...>;

	//Packs the task and give the future to the caller
	auto task = std::make_shared<std::packaged_task<return_type()>>(
		std::bind(std::forward<F>(f), std::forward<Args>(args)...)
	);

	std::future<return_type> res = task->get_future();

	{
		std::unique_lock<std::mutex> lock(queueMutex);
		tasks.emplace([task]() { (*task)(); });
	}

	condition.notify_one();

	return res;
}