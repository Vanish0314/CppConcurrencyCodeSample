#pragma once

#include <atomic>
#include <memory>

namespace Vanish {

template <typename T>
class LockFreeQueue {
    struct Node {
        std::shared_ptr<T> data;
        std::atomic<Node*> next;
        Node() : next(nullptr) {}
    };

    std::atomic<Node*> head;
    std::atomic<Node*> tail;

public:
    LockFreeQueue() : head(new Node), tail(head.load()) {}

    ~LockFreeQueue() {
        while (Node* old_head = head.load()) {
            head.store(old_head->next);
            delete old_head;
        }
    }

    void push(T new_value) {
        std::shared_ptr<T> new_data = std::make_shared<T>(new_value);
        Node* p = new Node;
        Node* old_tail = tail.load();
        while (true) {
            Node* next = old_tail->next.load();
            if (next == nullptr) {
                if (old_tail->next.compare_exchange_weak(next, p)) {
                    break;
                }
            } else {
                tail.compare_exchange_weak(old_tail, next);
            }
        }
        p->data = new_data;
        tail.compare_exchange_weak(old_tail, p);
    }

    std::shared_ptr<T> pop() {
        Node* old_head = head.load();
        while (true) {
            Node* old_tail = tail.load();
            Node* next = old_head->next.load();
            if (old_head == head.load()) {
                if (old_head == old_tail) {
                    if (next == nullptr) {
                        return nullptr;
                    }
                    tail.compare_exchange_weak(old_tail, next);
                } else {
                    std::shared_ptr<T> res = next->data;
                    if (head.compare_exchange_weak(old_head, next)) {
                        return res;
                    }
                }
            }
        }
    }
};

} // namespace LF
