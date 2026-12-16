// Copyright 2026 Lebedev Vladislav
#ifndef LIB_MULTISTACK_MULTISTACK_H_
#define LIB_MULTISTACK_MULTISTACK_H_


#include <cstddef>
#include <stdexcept>

template<typename T>
class Multistack {
    T* data_;
    int* right_;
    int* left_;
    int* tops_;
    size_t count_;
    size_t size_;
    size_t stackCount_;
public:
    Multistack(size_t count_stack, size_t size) : count_(0), size_(size), stackCount_(count_stack) {
        if (count_stack == 0 || size == 0 || size < count_stack) {
            throw std::invalid_argument("Invalid size or stack count");
        }
        data_ = new T[size];
        left_ = new int[count_stack];
        right_ = new int[count_stack];
        tops_ = new int[count_stack];
        int motion = (size / count_stack) + (size % count_stack != 0);
        for (size_t i = 0; i < count_stack; i++) {
            left_[i] = i * motion;
            right_[i] = left_[i] + motion - 1;
            tops_[i] = left_[i] - 1;
        }
        right_[count_stack - 1] = size - 1;
    }

    ~Multistack() {
        delete[] data_;
        delete[] left_;
        delete[] right_;
        delete[] tops_;
    }

    void Repack(int index) {
        if (count_ == size_) {
            throw std::overflow_error("Multistack is full");
        }
        int donor = -1;
        int donorSize = 0;
        for (int i = 0; i < static_cast<int>(stackCount_); i++) {
            if (right_[i] - tops_[i] > 1 && right_[i] - tops_[i] > donorSize) {
                donor = i;
                donorSize = right_[i] - tops_[i];
            }
        }
        int shift = 0;
        if (donor != -1) {
            shift = donorSize - 1;
        }
        else {
            for (int i = 0; i < static_cast<int>(stackCount_); i++) {
                if (right_[i] - tops_[i] == 1) {
                    donor = i;
                    shift = 1;
                    break;
                }
            }
        }
        if (index > donor) {

            for (int i = left_[donor + 1]; i <= tops_[index]; i++) {
                data_[i - shift] = data_[i];
            }
            for (int i = donor + 1; i < index; i++) {
                left_[i] -= shift;
                right_[i] -= shift;
                tops_[i] -= shift;
            }
            right_[donor] -= shift;
            left_[index] -= shift;
            tops_[index] -= shift;
        }
        else if (index < donor) {
            for (int i = tops_[donor]; i >= left_[index + 1]; i--) {
                data_[i + shift] = data_[i];
            }
            right_[index] += shift;
            for (int i = index + 1; i < donor; i++) {
                left_[i] += shift;
                right_[i] += shift;
                tops_[i] += shift;
            }
            left_[donor] += shift;
            tops_[donor] += shift;
        }
    }

    void push(size_t index, const T& value) {
        if (index >= stackCount_) {
            throw std::out_of_range("Invalid stack index");
        }
        if (count_ == size_) {
            throw std::overflow_error("Multistack is full");
        }
        if (tops_[index] == right_[index]) {
            Repack(static_cast<int>(index));
        }
        tops_[index]++;
        data_[tops_[index]] = value;
        count_++;
    }

    void pop(size_t index) {
        if (index >= stackCount_) {
            throw std::out_of_range("Invalid stack index");
        }
        if (isEmpty(index)) {
            throw std::underflow_error("Stack is empty");
        }
        tops_[index]--;
        count_--;
    }

    T top(size_t index) const {
        if (index >= stackCount_) {
            throw std::out_of_range("Invalid stack index");
        }
        if (isEmpty(index)) {
            throw std::underflow_error("Stack is empty");
        }
        return data_[tops_[index]];
    }

    inline size_t get_count() const { return count_; }
    bool isEmpty() const { return count_ == 0; }
    bool isEmpty(size_t index) const {
        if (index >= stackCount_) {
            throw std::out_of_range("Invalid stack index");
        }
        return tops_[index] < left_[index];
    }
};

#endif  // LIB_MULTISTACK_MULTISTACK_H_
