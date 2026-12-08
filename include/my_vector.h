#pragma once
#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class MyVector
{
public:
    // --- ИТЕРАТОР ---
    struct iterator
    {
        T* ptr;
        iterator(T* p) : ptr(p) {}
        
        T& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
        bool operator==(const iterator& other) const { return ptr == other.ptr; }
    };

    iterator begin() { return iterator(m_data); }
    iterator end()   { return iterator(m_data + m_size); }
    // -----------------

    MyVector() = default;
    ~MyVector() { delete[] m_data; }

    MyVector(const MyVector& other)
    {
        reserve(other.m_size);
        for (size_t i = 0; i < other.m_size; ++i)
            m_data[i] = other.m_data[i];
        m_size = other.m_size;
    }

    MyVector& operator=(const MyVector& other)
    {
        if (this != &other) {
            MyVector tmp(other);
            swap(tmp);
        }
        return *this;
    }

    MyVector(MyVector&& other) noexcept
        : m_data(other.m_data), m_size(other.m_size), m_capacity(other.m_capacity)
    {
        other.m_data = nullptr;
        other.m_size = 0;
        other.m_capacity = 0;
    }

    MyVector& operator=(MyVector&& other) noexcept
    {
        if (this != &other) {
            delete[] m_data;
            m_data = other.m_data;
            m_size = other.m_size;
            m_capacity = other.m_capacity;
            other.m_data = nullptr;
            other.m_size = 0;
            other.m_capacity = 0;
        }
        return *this;
    }

    void push_back(const T& value)
    {
        if (m_size == m_capacity)
            grow();
        m_data[m_size] = value;
        ++m_size;
    }

    void insert(size_t pos, const T& value)
    {
        if (pos > m_size)
            throw std::out_of_range("MyVector::insert: pos > size");

        if (m_size == m_capacity)
            grow();

        for (size_t i = m_size; i > pos; --i)
            m_data[i] = m_data[i - 1];

        m_data[pos] = value;
        ++m_size;
    }

    void erase(size_t pos)
    {
        if (pos >= m_size)
            throw std::out_of_range("MyVector::erase: pos >= size");

        for (size_t i = pos; i < m_size - 1; ++i)
            m_data[i] = m_data[i + 1];

        --m_size;
    }

    void reserve(size_t new_cap)
    {
        if (new_cap <= m_capacity) return;
        T* new_region = (new_cap > 0) ? new T[new_cap] : nullptr;
        for (size_t i = 0; i < m_size; ++i)
            new_region[i] = m_data[i];
        delete[] m_data;
        m_data = new_region;
        m_capacity = new_cap;
    }

    size_t capacity() const { return m_capacity; }

    T&       operator[](size_t i)       { return m_data[i]; }
    const T& operator[](size_t i) const { return m_data[i]; }

    size_t size()  const { return m_size; }
    bool   empty() const { return m_size == 0; }

    void swap(MyVector& other) noexcept
    {
        std::swap(m_data, other.m_data);
        std::swap(m_size, other.m_size);
        std::swap(m_capacity, other.m_capacity);
    }

private:
    void grow()
    {
        size_t new_cap = (m_capacity == 0) ? 1 : m_capacity * 1.5;
        if (new_cap == m_capacity) new_cap = m_capacity + 1;
        reserve(new_cap);
    }

    T*     m_data = nullptr;
    size_t m_size = 0;
    size_t m_capacity = 0;
};