#pragma once

#include <cstddef>
#include <functional>
#include <utility>

// Singly linked list used as the primary catalog storage.
// Insertion is O(1); traversal and predicate search are O(n).
template <typename T>
class LinkedList {
    struct Node {
        T value;
        Node* next;
        explicit Node(T item) : value(std::move(item)), next(nullptr) {}
    };

    Node* head_{nullptr};
    Node* tail_{nullptr};
    std::size_t size_{0};

public:
    LinkedList() = default;
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    ~LinkedList() { clear(); }

    void pushBack(T value) {
        auto* node = new Node(std::move(value));
        if (!head_) {
            head_ = tail_ = node;
        } else {
            tail_->next = node;
            tail_ = node;
        }
        ++size_;
    }

    template <typename Predicate>
    T* find(Predicate predicate) {
        for (Node* current = head_; current; current = current->next)
            if (predicate(current->value)) return &current->value;
        return nullptr;
    }

    template <typename Predicate>
    const T* find(Predicate predicate) const {
        for (Node* current = head_; current; current = current->next)
            if (predicate(current->value)) return &current->value;
        return nullptr;
    }

    template <typename Function>
    void forEach(Function function) {
        for (Node* current = head_; current; current = current->next)
            function(current->value);
    }

    template <typename Function>
    void forEach(Function function) const {
        for (Node* current = head_; current; current = current->next)
            function(current->value);
    }

    template <typename Predicate>
    bool removeIf(Predicate predicate) {
        Node* current = head_;
        Node* previous = nullptr;
        while (current) {
            if (predicate(current->value)) {
                if (previous) previous->next = current->next;
                else head_ = current->next;
                if (tail_ == current) tail_ = previous;
                delete current;
                --size_;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }

    [[nodiscard]] std::size_t size() const { return size_; }
    [[nodiscard]] bool empty() const { return size_ == 0; }

    void clear() {
        while (head_) {
            Node* next = head_->next;
            delete head_;
            head_ = next;
        }
        tail_ = nullptr;
        size_ = 0;
    }
};
