// Copyright 2026 Lebedev Vladislav
#ifndef LIB_LINKED_LIST_LINKED_LIST_H_
#define LIB_LINKED_LIST_LINKED_LIST_H_

#include <cstddef>
#include <stdexcept>

template <class T>
struct Node {
    T data_;
    Node* next_;

    explicit Node(const T& val, Node* next = nullptr);
    Node(const Node&) = default;
    Node(Node&&) = default;
};

template <class T>
Node<T>::Node(const T& val, Node* next) : data_(val), next_(next) {}

template <class T>
class List {
    Node<T>* head_;
    Node<T>* tail_;
    size_t size_;

 public:
    class Iterator {
        Node<T>* ptr_;

     public:
        explicit Iterator(Node<T>* ptr = nullptr) : ptr_(ptr) {}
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
    };

    Iterator begin() {
        return Iterator(head_);
    }

    Iterator end() {
        return Iterator(nullptr);
    }

    Iterator begin() const { return Iterator(head_); }
    Iterator end() const { return Iterator(nullptr); }

    List() : head_(nullptr), tail_(nullptr), size_(0) {}
    ~List();

    void push_front(const T& val);
    void push_back(const T& val);
    Node<T> pop_front();
    Node<T> pop_back();

    Node<T>* insert(const T& val, size_t pos);
    void insert(const T& val, Node<T>* other);
    Node<T> erase(size_t pos);
    Node<T>* find(const T& val);

    size_t size() const { return size_; }
    bool is_empty() const { return size_ == 0; }
    Node<T>* back() { return tail_; }
    Node<T>* front() { return head_; }
};

template <class T>
List<T>::~List() {
    while (!is_empty()) {
        pop_front();
    }
}

template <class T>
void List<T>::push_front(const T& val) {
    Node<T>* new_node = new Node<T>(val, head_);
    if (is_empty()) tail_ = new_node;
    head_ = new_node;
    ++size_;
}

template <class T>
void List<T>::push_back(const T& val) {
    Node<T>* new_node = new Node<T>(val);
    if (is_empty()) head_ = new_node;
    else tail_->next_ = new_node;
    tail_ = new_node;
    ++size_;
}

template <class T>
Node<T> List<T>::pop_front() {
    if (is_empty()) throw std::out_of_range("List is empty");

    Node<T>* to_del = head_;
    Node<T> saved = *to_del;
    saved.next_ = nullptr;

    head_ = head_->next_;
    if (head_ == nullptr) tail_ = nullptr;

    delete to_del;
    --size_;
    return saved;
}

template <class T>
Node<T> List<T>::pop_back() {
    if (is_empty()) throw std::out_of_range("List is empty");
    if (size_ == 1) return pop_front();

    Node<T>* cur = head_;
    while (cur->next_ != tail_) {
        cur = cur->next_;
    }

    Node<T> saved = *tail_;
    saved.next_ = nullptr;

    delete tail_;
    tail_ = cur;
    tail_->next_ = nullptr;
    --size_;
    return saved;
}

template <class T>
Node<T>* List<T>::insert(const T& val, size_t pos) {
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

    Node<T>* cur = head_;
    for (size_t i = 0; i < pos - 1; ++i) {
        cur = cur->next_;
    }
    Node<T>* new_node = new Node<T>(val, cur->next_);
    cur->next_ = new_node;
    ++size_;
    return new_node;
}

template <class T>
void List<T>::insert(const T& val, Node<T>* other) {
    if (other == nullptr) return;
    Node<T>* new_node = new Node<T>(val, other->next_);
    other->next_ = new_node;
    if (other == tail_) {
        tail_ = new_node;
    }
    ++size_;
}

template <class T>
Node<T> List<T>::erase(size_t pos) {
    if (is_empty() || pos >= size_) {
        throw std::out_of_range("Index out of range");
    }
    if (pos == 0) return pop_front();
    if (pos == size_ - 1) return pop_back();

    Node<T>* cur = head_;
    for (size_t i = 0; i < pos - 1; ++i) {
        cur = cur->next_;
    }
    Node<T>* to_del = cur->next_;
    Node<T> saved = *to_del;
    saved.next_ = nullptr;

    cur->next_ = to_del->next_;
    delete to_del;
    --size_;
    return saved;
}

template <class T>
Node<T>* List<T>::find(const T& val) {
    Node<T>* cur = head_;
    while (cur != nullptr) {
        if (cur->data_ == val) {
            return cur;
        }
        cur = cur->next_;
    }
    return nullptr;
}

#endif  // LIB_LINKED_LIST_LINKED_LIST_H_
