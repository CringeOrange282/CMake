// Copyright 2026 Lebedev Vladislav
#ifndef LIB_DOUBLE_LINKED_LIST_DOUBLE_LINKED_LIST_H_
#define LIB_DOUBLE_LINKED_LIST_DOUBLE_LINKED_LIST_H_

#include <cstddef>
#include <stdexcept>

template <class T>
struct DNode {
    T data_;
    DNode* next_;
    DNode* prev_;

    explicit DNode(const T& val, DNode* next = nullptr, DNode* prev = nullptr);
    DNode(const DNode&) = default;
    DNode(DNode&&) = default;
};

template <class T>
DNode<T>::DNode(const T& val, DNode* next, DNode* prev)
    : data_(val), next_(next), prev_(prev) {
}

template <class T>
class DList {
    DNode<T>* head_;
    DNode<T>* tail_;
    size_t size_;

 public:
    class Iterator {
        DNode<T>* ptr_;

     public:
        explicit Iterator(DNode<T>* ptr = nullptr) : ptr_(ptr) {}
        Iterator(const Iterator&) = default;
        Iterator& operator=(const Iterator&) = default;

        T& operator*() {
            return ptr_->data_;
        }

        bool operator==(const Iterator& other) const {
            return ptr_ == other.ptr_;
        }

        bool operator!=(const Iterator& other) const {
            return ptr_ != other.ptr_;
        }

        Iterator& operator++() {
            if (ptr_ != nullptr) {
                ptr_ = ptr_->next_;
            }
            return *this;
        }

        Iterator operator++(int) {
            Iterator temp = *this;
            ++(*this);
            return temp;
        }

        Iterator& operator+=(size_t n) {
            for (size_t i = 0; i < n && ptr_ != nullptr; ++i) {
                ptr_ = ptr_->next_;
            }
            return *this;
        }

        Iterator operator+(size_t n) const {
            Iterator temp = *this;
            temp += n;
            return temp;
        }

        Iterator& operator-=(size_t n) {
            for (size_t i = 0; i < n && ptr_ != nullptr; ++i) {
                ptr_ = ptr_->prev_;
            }
            return *this;
        }

        Iterator operator-(size_t n) const {
            Iterator temp = *this;
            temp -= n;
            return temp;
        }

        Iterator& operator--() {
            if (ptr_ != nullptr) {
                ptr_ = ptr_->prev_;
            }
            return *this;
        }

        Iterator operator--(int) {
            Iterator temp = *this;
            --(*this);
            return temp;
        }
    };

    Iterator begin() {
        return Iterator(head_);
    }

    Iterator end() {
        return Iterator(nullptr);
    }

    DList() : head_(nullptr), tail_(nullptr), size_(0) {}
    ~DList();

    void push_front(const T& val);
    void push_back(const T& val);
    DNode<T> pop_front();
    DNode<T> pop_back();

    DNode<T>* insert(const T& val, size_t pos);
    void insert(const T& val, DNode<T>* other);
    DNode<T> erase(size_t pos);
    DNode<T>* find(const T& val);

    size_t size() const { return size_; }
    bool is_empty() const { return size_ == 0; }
    DNode<T>* back() { return tail_; }
    DNode<T>* front() { return head_; }
};

template <class T>
DList<T>::~DList() {
    while (!is_empty()) {
        pop_front();
    }
}

template <class T>
void DList<T>::push_front(const T& val) {
    DNode<T>* new_node = new DNode<T>(val, head_);
    if (is_empty()) {
        tail_ = new_node;
    } else {
        head_->prev_ = new_node;
    }
    head_ = new_node;
    ++size_;
}

template <class T>
void DList<T>::push_back(const T& val) {
    DNode<T>* new_node = new DNode<T>(val, nullptr, tail_);
    if (is_empty()) {
        head_ = new_node;
    } else {
        tail_->next_ = new_node;
    }
    tail_ = new_node;
    ++size_;
}

template <class T>
DNode<T> DList<T>::pop_front() {
    if (is_empty()) throw std::out_of_range("List is empty");

    DNode<T>* to_del = head_;
    DNode<T> saved = *to_del;
    saved.next_ = nullptr;

    head_ = head_->next_;
    if (head_ == nullptr) {
        tail_ = nullptr;
    } else {
        head_->prev_ = nullptr;
    }
    delete to_del;
    --size_;
    return saved;
}

template <class T>
DNode<T> DList<T>::pop_back() {
    if (is_empty()) throw std::out_of_range("List is empty");
    if (size_ == 1) return pop_front();

    DNode<T> saved = *tail_;
    saved.prev_ = nullptr;
    saved.next_ = nullptr;
    tail_ = tail_->prev_;
    delete tail_->next_;
    tail_->next_ = nullptr;
    size_--;
    return saved;
}

template <class T>
DNode<T>* DList<T>::insert(const T& val, size_t pos) {
    if (pos > size_) {
        throw std::out_of_range("Position out of range");
    }
    if (pos == 0) {
        push_front(val);
        return head_;
    }
    if (pos == size_) {
        push_back(val);
        return tail_;
    }

    DNode<T>* cur = head_;
    for (size_t i = 0; i < pos - 1; ++i) {
        cur = cur->next_;
    }
    DNode<T>* new_node = new DNode<T>(val, cur->next_, cur);
    cur->next_->prev_ = new_node;
    cur->next_ = new_node;
    ++size_;
    return new_node;
}

template <class T>
void DList<T>::insert(const T& val, DNode<T>* other) {
    if (other == nullptr) return;
    DNode<T>* new_node = new DNode<T>(val, other->next_, other);
    if (other->next_ != nullptr) {
        other->next_->prev_ = new_node;
    }
    other->next_ = new_node;
    if (other == tail_) {
        tail_ = new_node;
    }
    ++size_;
}

template <class T>
DNode<T> DList<T>::erase(size_t pos) {
    if (is_empty() || pos >= size_) {
        throw std::out_of_range("Index out of range");
    }
    if (pos == 0) return pop_front();
    if (pos == size_ - 1) return pop_back();

    DNode<T>* cur = head_;
    for (size_t i = 0; i < pos - 1; ++i) {
        cur = cur->next_;
    }
    DNode<T>* to_del = cur->next_;
    DNode<T> saved = *to_del;
    saved.next_ = nullptr;
    saved.prev_ = nullptr;

    cur->next_ = to_del->next_;
    cur->next_->prev_ = cur;
    delete to_del;
    --size_;
    return saved;
}

template <class T>
DNode<T>* DList<T>::find(const T& val) {
    DNode<T>* cur = head_;
    while (cur != nullptr) {
        if (cur->data_ == val) {
            return cur;
        }
        cur = cur->next_;
    }
    return nullptr;
}

#endif  // LIB_DOUBLE_LINKED_LIST_DOUBLE_LINKED_LIST_H_
