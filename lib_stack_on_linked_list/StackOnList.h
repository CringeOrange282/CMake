// Copyright 2026 Lebedev Vladislav
#ifndef LIB_STACK_ON_LINKED_LIST_STACKONLIST_H_
#define LIB_STACK_ON_LINKED_LIST_STACKONLIST_H_

#include <cstddef>
#include <stdexcept>

#include "../lib_linked_list/linked_list.h"

template<typename T>
class StackOnList {
    List<T> data_;

 public:
    StackOnList() = default;
    StackOnList(const StackOnList& other);
    ~StackOnList() = default;

    size_t get_size() const noexcept { return data_.size(); }
    int get_top() const noexcept { return static_cast<int>(data_.size()) - 1; }

    void push(const T& num);
    inline T pop();
    inline T& top();
    inline bool is_empty() const noexcept { return data_.is_empty(); }
};

template<typename T>
StackOnList<T>::StackOnList(const StackOnList& other) {
    for (auto it = other.data_.begin(); it != other.data_.end(); ++it) {
        data_.push_back(*it);
    }
}

template<typename T>
void StackOnList<T>::push(const T& num) {
    data_.push_front(num);
}

template<typename T>
inline T StackOnList<T>::pop() {
    if (is_empty()) {
        throw std::out_of_range("StackOnList::pop(): stack is empty");
    }
    return data_.pop_front().data_;
}

template<typename T>
inline T& StackOnList<T>::top() {
    if (is_empty()) {
        throw std::out_of_range("StackOnList::top(): stack is empty");
    }
    return data_.front()->data_;
}

#endif  // LIB_STACK_ON_LINKED_LIST_STACKONLIST_H_
