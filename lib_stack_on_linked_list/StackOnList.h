// Copyright 2026 Lebedev Vladislav
#ifndef LIB_STACK_ON_LINKED_LIST_STACKONLIST_H_
#define LIB_STACK_ON_LINKED_LIST_STACKONLIST_H_

#include <stdexcept>
#include "../lib_stack_on_linked_list/StackOnList.h"

template<typename T>
class StackOnList {
    List<T> _data;
    size_t _size;

 public:
    explicit StackOnList(size_t size) : _size(size) {}
    StackOnList(const StackOnList& other);
    ~StackOnList() = default;

    size_t get_size() const noexcept { return _size; }
    int get_top() const noexcept { return static_cast<int>(_data.size()) - 1; }

    void push(const T& num);
    inline T pop();
    inline T& top();
    inline bool is_empty() const noexcept { return _data.is_empty(); }
    inline bool is_full() const noexcept { return _data.size() >= _size; }
};

template<typename T>
StackOnList<T>::StackOnList(const StackOnList& other)
    : _size(other._size) {
    for (auto it = other._data.begin(); it != other._data.end(); ++it) {
        _data.push_back(*it);
    }
}

template<typename T>
void StackOnList<T>::push(const T& num) {
    if (is_full()) {
        throw std::out_of_range("StackOnList::push(): stack is full");
    }
    _data.push_front(num);
}

template<typename T>
inline T StackOnList<T>::pop() {
    if (is_empty()) {
        throw std::out_of_range("StackOnList::pop(): stack is empty");
    }
    return _data.pop_front().data_;
}

template<typename T>
inline T& StackOnList<T>::top() {
    if (is_empty()) {
        throw std::out_of_range("StackOnList::top(): stack is empty");
    }
    return _data.front()->data_;
}

#endif  // LIB_STACK_ON_LINKED_LIST_STACKONLIST_H_
