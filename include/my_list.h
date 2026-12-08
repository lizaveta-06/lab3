#pragma once
#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class MyList
{
private:
    struct Node
    {
        T data;
        Node* prev;
        Node* next;
        Node(const T& val) : data(val), prev(nullptr), next(nullptr) {}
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

    MyList() = default;
    ~MyList() { clear(); }

    MyList(const MyList& other) : MyList()
    {
        Node* current = other.m_head;
        while (current) {
            push_back(current->data);
            current = current->next;
        }
    }

    MyList& operator=(const MyList& other)
    {
        if (this != &other) {
            MyList tmp(other);
            swap(tmp);
        }
        return *this;
    }

    MyList(MyList&& other) noexcept
        : m_head(other.m_head), m_tail(other.m_tail), m_size(other.m_size)
    {
        other.m_head = nullptr;
        other.m_tail = nullptr;
        other.m_size = 0;
    }

    MyList& operator=(MyList&& other) noexcept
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
            new_node->prev = m_tail;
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
            if (!m_head) {
                m_head = m_tail = new_node;
            } else {
                new_node->next = m_head;
                m_head->prev = new_node;
                m_head = new_node;
            }
            ++m_size;
            return;
        }

        if (pos == m_size) {
            push_back(value);
            return;
        }

        Node* current = m_head;
        for (size_t i = 0; i < pos; ++i)
            current = current->next;

        Node* new_node = new Node(value);
        new_node->prev = current->prev;
        new_node->next = current;
        current->prev->next = new_node;
        current->prev = new_node;
        ++m_size;
    }

    void erase(size_t pos)
    {
        if (pos >= m_size) throw std::out_of_range("pos >= size");

        Node* current = m_head;
        for (size_t i = 0; i < pos; ++i)
            current = current->next;

        if (current->prev) current->prev->next = current->next;
        else m_head = current->next;

        if (current->next) current->next->prev = current->prev;
        else m_tail = current->prev;

        delete current;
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

    void swap(MyList& other) noexcept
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