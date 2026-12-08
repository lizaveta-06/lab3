#pragma once
#include <cstddef>
#include <stdexcept>
#include <utility>
//односвязный список
// почти все как у двусвязного списка, но есть нюансы
template <typename T>
class MySinglyList
{
private:
    struct Node
    {
        T data; // данные 
        Node* next; // указатель только на след узел
        Node(const T& val) : data(val), next(nullptr) {} // конструктор 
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

    void push_back(const T& value) // добавление в конец
    {
        Node* new_node = new Node(value);
        if (!m_head) {
            m_head = m_tail = new_node;
        } else {
            m_tail->next = new_node; // хвост смотрит на новый узел
            m_tail = new_node; // новый узел становится хвостом
        }
        ++m_size;
    }

    void insert(size_t pos, const T& value) // вставка на позицию 
    {
        if (pos > m_size) throw std::out_of_range("pos > size");
        
        if (pos == 0) { // в начало
            Node* new_node = new Node(value);
            new_node->next = m_head; // новый узел смотрит на старую голову
            m_head = new_node; // новый узел становится головой 
            if (m_size == 0) m_tail = new_node; // если был пуст - он же и хвост 
            ++m_size;
            return;
        }

        if (pos == m_size) {
            push_back(value);
            return;
        }

        // ищем узел перед которым нужно вставить (pos - 1)
        Node* current = m_head;
        for (size_t i = 0; i < pos - 1; ++i)
            current = current->next;

        Node* new_node = new Node(value);
        new_node->next = current->next; // новый смотрит туда же, куда и текущий
        current->next = new_node; // текущий смотрит на новый
        ++m_size;
    }

    void erase(size_t pos) // удаление
    {
        if (pos >= m_size) throw std::out_of_range("pos >= size");

        if (pos == 0) { // если удаляем голову 
            Node* to_delete = m_head;
            m_head = m_head->next; // сдвигаем голову
            if (m_size == 1) m_tail = nullptr; // если был единственным - хвост в nullptr
            delete to_delete;
            --m_size;
            return;
        }

        // ищем узел перед удаляемым (pos - 1)
        Node* current = m_head;
        for (size_t i = 0; i < pos - 1; ++i)
            current = current->next;

        Node* to_delete = current->next; // удаляемый узел
        current->next = to_delete->next; // перкидываем указатель через удаляемый
        if (to_delete == m_tail) m_tail = current; // если удалили хвост - сдвигаем хвост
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