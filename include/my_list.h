#pragma once
#include <cstddef>
#include <stdexcept>
#include <utility>
// двусвязный список
template <typename T>
class MyList
{
private:
    struct Node // описывает один элемент(узел)
    {
        T data; // сами данные
        Node* prev; // указатель на предыдущий узел
        Node* next; // указатель на след узел
        Node(const T& val) : data(val), prev(nullptr), next(nullptr) {} // конструктор узла
    };

public:
    struct iterator // итератор
    {
        Node* node; // указатель на узел
        iterator(Node* n) : node(n) {} // конструктор
        T& operator*() const { return node->data; } // разыменование
        iterator& operator++() { node = node->next; return *this; } // переход к след узлу
        bool operator!=(const iterator& other) const { return node != other.node; } // сравнение (для цикла)
        bool operator==(const iterator& other) const { return node == other.node; } // сравнение 
    };

    iterator begin() { return iterator(m_head); } // итератор на первй узел
    iterator end()   { return iterator(nullptr); } // итератор на пустоту после последнего узла

    MyList() = default;
    ~MyList() { clear(); }

    MyList(const MyList& other) : MyList() // делегирующий коструктор
    {
        Node* current = other.m_head; // идем по узлам другого списка
        while (current) {
            push_back(current->data); // копирование данных в свой список 
            current = current->next; // переход вперед
        }
    }

    MyList& operator=(const MyList& other) // копирующее присваивание
    {
        if (this != &other) {
            MyList tmp(other); // копирование во временный
            swap(tmp); // меняемся
        }
        return *this;
    }

    MyList(MyList&& other) noexcept // перемещающий конструктор
        : m_head(other.m_head), m_tail(other.m_tail), m_size(other.m_size) // указатели на голову и хвост
    {
        other.m_head = nullptr; // обнуляем источник
        other.m_tail = nullptr;
        other.m_size = 0;
    }

    MyList& operator=(MyList&& other) noexcept // перемещающее присваивание
    {
        if (this != &other) {
            clear(); // удавление старых узлов
            m_head = other.m_head;// забираем новые
            m_tail = other.m_tail;
            m_size = other.m_size;
            other.m_head = nullptr; // обнуляем источник
            other.m_tail = nullptr;
            other.m_size = 0;
        }
        return *this;
    }
// основные методы
    void push_back(const T& value) // добавление в конец
    {
        Node* new_node = new Node(value); // создание нового узла
        if (!m_head) { // если список пуст
            m_head = m_tail = new_node; // новый узел - и голова, и хвост
        } else {
            new_node->prev = m_tail; // смотрим назад на текущий хвост
            m_tail->next = new_node; // текущий хвост смотрит вперед на новый узел
            m_tail = new_node; // указатель хвоста сдвигается на новый узел
        }
        ++m_size;
    }

    void insert(size_t pos, const T& value) // вставка на позицию
    {
        if (pos > m_size) throw std::out_of_range("pos > size"); // исключение
        
        if (pos == 0) { // если в самом начале
            Node* new_node = new Node(value);
            if (!m_head) {
                m_head = m_tail = new_node;
            } else {
                new_node->next = m_head; // новый узел смотрит на старую голову
                m_head->prev = new_node; // старая голова смотрит назад на новый узел
                m_head = new_node; // новый узел - голова
            }
            ++m_size;
            return;
        }

        if (pos == m_size) { // если в конце
            push_back(value); // просто вызываем метод выше 
            return;
        }

        Node* current = m_head; // ищем узел, перед которым вставлять
        for (size_t i = 0; i < pos; ++i)
            current = current->next;

        Node* new_node = new Node(value);
        new_node->prev = current->prev; // новый узел встает после предыдущего
        new_node->next = current; // новый узел встает перед текущим
        current->prev->next = new_node; // перекидываем указатели у соседей 
        current->prev = new_node;
        ++m_size;
    }

    void erase(size_t pos) // удаление по позиции
    {
        if (pos >= m_size) throw std::out_of_range("pos >= size");

        Node* current = m_head; // ищем удаляемый узел
        for (size_t i = 0; i < pos; ++i)
            current = current->next;

        if (current->prev) current->prev->next = current->next; // перекидываем next у предыдущего
        else m_head = current->next; // если удаляем первый - сдвигаем голову

        if (current->next) current->next->prev = current->prev; // перекидываем prev у следующего
        else m_tail = current->prev; // если удаление в конце - сдвигаем хвост 

        delete current; // освобождаем память узла
        --m_size;
    }

    T& operator[](size_t pos) //доступ по индексу  
    {
        if (pos >= m_size) throw std::out_of_range("pos >= size");
        Node* current = m_head; // идем с начала
        for (size_t i = 0; i < pos; ++i)
            current = current->next;
        return current->data;
    }

    const T& operator[](size_t pos) const // const версия 
    {
        if (pos >= m_size) throw std::out_of_range("pos >= size");
        Node* current = m_head;
        for (size_t i = 0; i < pos; ++i)
            current = current->next;
        return current->data;
    }

    size_t size() const { return m_size; } // реальное колво узлов
    bool empty() const { return m_size == 0; } // истина, если список пуст

    void clear() // очистка списка
    {
        Node* current = m_head;
        while (current) {
            Node* next = current->next; // запоминаем след узел перед удалением текущего
            delete current; // удаляем текущий
            current = next; // переходим к след
        }
        m_head = m_tail = nullptr; // обнуляем указатели
        m_size = 0;
    }

    void swap(MyList& other) noexcept // обмен
    { // меняем местами на новые голову, хвост и размер
        std::swap(m_head, other.m_head);
        std::swap(m_tail, other.m_tail);
        std::swap(m_size, other.m_size);
    }

private:
    Node* m_head = nullptr; // указатель на первый узел
    Node* m_tail = nullptr; // указатель на последний узел
    size_t m_size = 0; // кол-во элементов
};