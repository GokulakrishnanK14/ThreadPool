#pragma once
#include <atomic>
#include <functional>

template<typename T>
class LockFreeQueue {
private:
    struct Node {
        T data;
        std::atomic<Node*> next;
        Node() : next(nullptr) {}
        Node(T val) : data(std::move(val)), next(nullptr) {}
    };

    std::atomic<Node*> head;
    std::atomic<Node*> tail;

public:
    LockFreeQueue() {
        Node* dummy = new Node();
        head.store(dummy);
        tail.store(dummy);
    }

    ~LockFreeQueue() {
        while (Node* node = head.load()) {
            head.store(node->next.load());
            delete node;
        }
    }

    void push(T value) {
        Node* newNode = new Node(std::move(value));
        Node* prevTail = tail.exchange(newNode, std::memory_order_acq_rel);
        prevTail->next.store(newNode, std::memory_order_release);
    }

    bool pop(T& value) {
		//First node will always be dummy node, so we need to check the next node
        Node* oldHead = head.load(std::memory_order_relaxed);
        Node* next;
        do {
            next = oldHead->next.load(std::memory_order_acquire);
            if (next == nullptr) {
                return false;
            }
        } while (!head.compare_exchange_weak(oldHead, next,
            std::memory_order_acq_rel, std::memory_order_relaxed));

        value = std::move(next->data);
        delete oldHead;
        return true;
    }
};
