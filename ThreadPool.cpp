#include "ThreadPool.h"
#include "ThreadPool.h"

ThreadPool::ThreadPool(size_t numThreads) : numThreads(numThreads), stop(false), pendingTasks(0) {
	for (size_t i = 0; i < numThreads; i++) {
		workers.push_back(thread([this] {
			while (!stop.load(std::memory_order_acquire)) {
				if (pendingTasks.load(std::memory_order_acquire) > 0) {
					function<void()> task;
					if (tasks.pop(task)) {
						pendingTasks.fetch_sub(1, std::memory_order_acq_rel);
						task();
					}
				} else {
					std::this_thread::yield();
				}
			}
		}));
	}
}

ThreadPool::~ThreadPool() {
	stop.store(true, std::memory_order_release);

	for (auto& worker : workers) {
		worker.join();
	}
}