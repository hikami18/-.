#pragma once

template <typename T>
class SharedPtr {
private:
    T* ptr;
    int* ref_count;

    void release() {
        if (ref_count != nullptr) {
            (*ref_count)--;
            if (*ref_count == 0) {
                delete ptr;
                delete ref_count;
            }
        }
        ptr = nullptr;
        ref_count = nullptr;
    }

public:
    explicit SharedPtr(T* p = nullptr) : ptr(p), ref_count(nullptr) {
        if (ptr != nullptr) {
            ref_count = new int(1);
        }
    }

    SharedPtr(const SharedPtr& other) : ptr(other.ptr), ref_count(other.ref_count) {
        if (ref_count != nullptr) {
            (*ref_count)++;
        }
    }

    SharedPtr& operator=(const SharedPtr& other) {
        if (this != &other) {
            release();
            ptr = other.ptr;
            ref_count = other.ref_count;
            if (ref_count != nullptr) {
                (*ref_count)++;
            }
        }
        return *this;
    }

    ~SharedPtr() {
        release();
    }

    T& operator*() const {
        return *ptr;
    }

    T* operator->() const {
        return ptr;
    }

    T* get() const {
        return ptr;
    }

    int use_count() const {
        return (ref_count != nullptr) ? *ref_count : 0;
    }

    void reset(T* p = nullptr) {
        release();
        ptr = p;
        if (ptr != nullptr) {
            ref_count = new int(1);
        }
    }
};
