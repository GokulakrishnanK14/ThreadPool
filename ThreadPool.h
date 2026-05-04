#include <queue>
#include <vector>
#include <thread>
#include <mutex>
#include <functional>
#include <future>
#include <condition_variable>
#include <type_traits>

using namespace std;

class ThreadPool {
private:
	vector<thread> workers;
	queue<function<void()>> tasks;
	size_t numThreads;
	mutex queueMutex;
	condition_variable condition;
	bool stop;

public:
	ThreadPool(size_t numThreads);
	~ThreadPool();

	template<typename F, typename... Args>
	auto submit_task(F&& f, Args&&... args)
		-> std::future<std::invoke_result_t<F, Args...>>;

};