// Copyright 2026 Lebedev Vladislav
#ifndef LIB_QUEUE_ON_LINKED_LIST_QUEUEONLIST_H_
#define LIB_QUEUE_ON_LINKED_LIST_QUEUEONLIST_H_

#include <cstddef>
#include <stdexcept>

#include "../lib_linked_list/linked_list.h"

template <typename T>
class Queue {
    List<T> data_;

 public:
    Queue() = default;
    Queue(const Queue& other);
    Queue& operator=(const Queue& other);
    ~Queue() = default;

    inline size_t size() const noexcept;
    T& front();
    inline bool is_empty() const noexcept;
    void push(const T& elem);
    T pop();

    bool operator==(const Queue& other) const;
    bool operator!=(const Queue& other) const;
};

template <typename T>
Queue<T>::Queue(const Queue& other) {
    for (auto it = other.data_.begin(); it != other.data_.end(); ++it) {
        data_.push_back(*it);
    }
}

template <typename T>
Queue<T>& Queue<T>::operator=(const Queue& other) {
    if (this != &other) {
        while (!is_empty()) {
            data_.pop_front();
        }
        for (auto it = other.data_.begin(); it != other.data_.end(); ++it) {
            data_.push_back(*it);
        }
    }
    return *this;
}

template <typename T>
void Queue<T>::push(const T& elem) {
    data_.push_back(elem);
}

template <typename T>
T Queue<T>::pop() {
    if (is_empty()) {
        throw std::out_of_range("Queue is empty");
    }
    return data_.pop_front().data_;
}

template <typename T>
inline bool Queue<T>::is_empty() const noexcept {
    return data_.is_empty();
}

template <typename T>
inline size_t Queue<T>::size() const noexcept {
    return data_.size();
}

template <typename T>
T& Queue<T>::front() {
    if (is_empty()) {
        throw std::out_of_range("Queue is empty");
    }
    return data_.front()->data_;
}

template <typename T>
bool Queue<T>::operator==(const Queue& other) const {
    if (data_.size() != other.data_.size()) {
        return false;
    }
    auto it1 = data_.begin();
    auto it2 = other.data_.begin();
    while (it1 != data_.end()) {
        if (*it1 != *it2) {
            return false;
        }
        ++it1;
        ++it2;
    }
    return true;
}

template <typename T>
bool Queue<T>::operator!=(const Queue& other) const {
    return !(*this == other);
}

#endif  // LIB_QUEUE_ON_LINKED_LIST_QUEUEONLIST_H_
