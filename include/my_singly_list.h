#pragma once
#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class MySinglyList
{
private:
    struct Node
    {
        T data;
        Node* next;
        Node(const T& val) : data(val), next(nullptr) {}
    };

public:
    struct iterator
    {
        Node* node;
        iterator(Node* n) : node(n) {}
        
        T& operator*() const { return node->data; }
        iterator& operator++() { node = node->next; return *this; }
        bool operator!=(const iterator& other) const { return node != other.node; }
        bool operator==(const iterator& other) const { return node == other.node; }
    };

    iterator begin() { return iterator(m_head); }
    iterator end()   { return iterator(nullptr); }

    MySinglyList() = default;
    ~MySinglyList() { clear(); }

    MySinglyList(const MySinglyList& other) : MySinglyList()
    {
        Node* current = other.m_head;
        while (current) {
            push_back(current->data);
            current = current->next;
        }
    }

    MySinglyList& operator=(const MySinglyList& other)
    {
        if (this != &other) {
            MySinglyList tmp(other);
            swap(tmp);
        }
        return *this;
    }

    MySinglyList(MySinglyList&& other) noexcept
        : m_head(other.m_head), m_tail(other.m_tail), m_size(other.m_size)
    {
        other.m_head = nullptr;
        other.m_tail = nullptr;
        other.m_size = 0;
    }

    MySinglyList& operator=(MySinglyList&& other) noexcept
    {
        if (this != &other) {
            clear();
            m_head = other.m_head;
            m_tail = other.m_tail;
            m_size = other.m_size;
            other.m_head = nullptr;
            other.m_tail = nullptr;
            other.m_size = 0;
        }
        return *this;
    }

    void push_back(const T& value)
    {
        Node* new_node = new Node(value);
        if (!m_head) {
            m_head = m_tail = new_node;
        } else {
            m_tail->next = new_node;
            m_tail = new_node;
        }
        ++m_size;
    }

    void insert(size_t pos, const T& value)
    {
        if (pos > m_size) throw std::out_of_range("pos > size");
        
        if (pos == 0) {
            Node* new_node = new Node(value);
            new_node->next = m_head;
            m_head = new_node;
            if (m_size == 0) m_tail = new_node;
            ++m_size;
            return;
        }

        if (pos == m_size) {
            push_back(value);
            return;
        }

        Node* current = m_head;
        for (size_t i = 0; i < pos - 1; ++i)
            current = current->next;

        Node* new_node = new Node(value);
        new_node->next = current->next;
        current->next = new_node;
        ++m_size;
    }

    void erase(size_t pos)
    {
        if (pos >= m_size) throw std::out_of_range("pos >= size");

        if (pos == 0) {
            Node* to_delete = m_head;
            m_head = m_head->next;
            if (m_size == 1) m_tail = nullptr;
            delete to_delete;
            --m_size;
            return;
        }

        Node* current = m_head;
        for (size_t i = 0; i < pos - 1; ++i)
            current = current->next;

        Node* to_delete = current->next;
        current->next = to_delete->next;
        if (to_delete == m_tail) m_tail = current;
        delete to_delete;
        --m_size;
    }

    T& operator[](size_t pos)
    {
        if (pos >= m_size) throw std::out_of_range("pos >= size");
        Node* current = m_head;
        for (size_t i = 0; i < pos; ++i)
            current = current->next;
        return current->data;
    }

    const T& operator[](size_t pos) const
    {
        if (pos >= m_size) throw std::out_of_range("pos >= size");
        Node* current = m_head;
        for (size_t i = 0; i < pos; ++i)
            current = current->next;
        return current->data;
    }

    size_t size() const { return m_size; }
    bool empty() const { return m_size == 0; }

    void clear()
    {
        Node* current = m_head;
        while (current) {
            Node* next = current->next;
            delete current;
            current = next;
        }
        m_head = m_tail = nullptr;
        m_size = 0;
    }

    void swap(MySinglyList& other) noexcept
    {
        std::swap(m_head, other.m_head);
        std::swap(m_tail, other.m_tail);
        std::swap(m_size, other.m_size);
    }

private:
    Node* m_head = nullptr;
    Node* m_tail = nullptr;
    size_t m_size = 0;
};