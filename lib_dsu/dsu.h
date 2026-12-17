// Copyright 2026 Lebedev Vladislav

#ifndef LIB_DSU_DSU_H_
#define LIB_DSU_DSU_H_


#include <iostream>
#include <stdexcept>

class DSU {
    size_t* _parent;
    size_t* _rank;
    size_t _size;

    size_t find_internal(size_t idx) {
        if (_parent[idx] == idx) {
            return idx;
        }
        _parent[idx] = find_internal(_parent[idx]);
        return _parent[idx];
    }

 public:
    explicit DSU(size_t size) : _size(size) {
        if (size == 0) {
            _parent = nullptr;
            _rank = nullptr;
            return;
        }
        _parent = new size_t[_size];
        _rank = new size_t[_size];

        for (size_t i = 0; i < _size; ++i) {
            _parent[i] = i;
            _rank[i] = 0;
        }
    }

    ~DSU() {
        delete[] _parent;
        delete[] _rank;
    }

    DSU(const DSU&) = delete;
    DSU& operator=(const DSU&) = delete;

    size_t find(size_t x) {
        if (x == 0 || x > _size) {
            throw std::out_of_range("Element is out of range");
        }
        return find_internal(x - 1) + 1;
    }

    void unite(size_t x, size_t y) {
        if (x == 0 || x > _size || y == 0 || y > _size) {
            throw std::out_of_range("Element is out of range");
        }

        size_t root1 = find_internal(x - 1);
        size_t root2 = find_internal(y - 1);

        if (root1 == root2) {
            return;
        }

        if (_rank[root1] < _rank[root2]) {
            _parent[root1] = root2;
        } else if (_rank[root1] > _rank[root2]) {
            _parent[root2] = root1;
        } else {
            _parent[root2] = root1;
            _rank[root1]++;
        }
    }

    void print_state() const {
        std::cout << "_parent: ";
        for (size_t i = 0; i < _size; ++i) std::cout << "["
            << _parent[i] << "]";
        std::cout << "\n_rank:   ";
        for (size_t i = 0; i < _size; ++i) std::cout << "["
            << _rank[i] << "]";
        std::cout << "\n\n";
    }
};

#endif  // LIB_DSU_DSU_H_
