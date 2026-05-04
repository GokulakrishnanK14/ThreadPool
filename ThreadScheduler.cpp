// ThreadScheduler.cpp : This file contains the 'main' function. Program execution begins and ends there.
#include <iostream>
#include <vector>
#include <chrono>
#include "ThreadPool.h"

using namespace std;

// Sample task functions
int add(int a, int b) {
    cout << "Task: Adding " << a << " + " << b << " = " << (a + b) << endl;
    return a + b;
}

int multiply(int a, int b) {
    this_thread::sleep_for(chrono::milliseconds(100)); // Simulate work
    cout << "Task: Multiplying " << a << " * " << b << " = " << (a * b) << endl;
    return a * b;
}

void print_message(const string& msg) {
    cout << "Task: " << msg << endl;
}

int factorial(int n) {
    int result = 1;
    for (int i = 1; i <= n; i++) {
        result *= i;
    }
    cout << "Task: Factorial of " << n << " = " << result << endl;
    return result;
}

int main()
{
    cout << "=== Thread Pool Demo ===" << endl;
    cout << "Creating thread pool with 4 threads..." << endl;

    ThreadPool pool(4);

    cout << "\nSubmitting tasks..." << endl;

    // Submit various tasks and collect futures
    vector<future<int>> results;

    results.push_back(pool.submit_task(add, 10, 20));
    results.push_back(pool.submit_task(multiply, 5, 6));
    results.push_back(pool.submit_task(factorial, 5));
    results.push_back(pool.submit_task(add, 100, 200));
    results.push_back(pool.submit_task(multiply, 7, 8));
    results.push_back(pool.submit_task(factorial, 6));

    // Submit lambda tasks
    auto lambda_result = pool.submit_task([]() {
        cout << "Task: Lambda function executing" << endl;
        return 42;
    });

    // Submit void tasks (no return value)
    pool.submit_task(print_message, "Hello from thread pool!");
    pool.submit_task([]() {
        cout << "Task: Another lambda task" << endl;
    });

    // Wait for all results
    cout << "\nWaiting for task results..." << endl;
    for (auto& result : results) {
        int value = result.get();
        cout << "Retrieved result: " << value << endl;
    }

    cout << "Lambda result: " << lambda_result.get() << endl;

    cout << "\nAll tasks completed!" << endl;
    cout << "Thread pool will be destroyed when going out of scope..." << endl;

    return 0;
}
