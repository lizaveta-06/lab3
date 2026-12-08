#pragma once
#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class MyVector
{
public:
    // итератор
    struct iterator
    {
        T* ptr; //обычный указатель на эл-т массива
        iterator(T* p) : ptr(p) {} // конструктор, создающий этот указатель
        
        T& operator*() const { return *ptr; } // разыменование
        iterator& operator++() { ++ptr; return *this; } // переход к след элементу
        bool operator!=(const iterator& other) const { return ptr != other.ptr; } // сравнение адресов, на кот. они указывают
        bool operator==(const iterator& other) const { return ptr == other.ptr; }
    };

    iterator begin() { return iterator(m_data); } // возвращает итератор, указывающий на 1ый эл-т
    iterator end()   { return iterator(m_data + m_size); } // возвращает итератор, указывающий на элемент, идущий после последнего

    MyVector() = default;
    ~MyVector() { delete[] m_data; }

    MyVector(const MyVector& other) // копирующий конструктор
    {
        reserve(other.m_size); // выделение памяти
        for (size_t i = 0; i < other.m_size; ++i)
            m_data[i] = other.m_data[i];
        m_size = other.m_size; // обновление размера (независимая копия)
    }

    MyVector& operator=(const MyVector& other) // копирующее присваивание 
    {
        if (this != &other) { // проверка на попытку присваивания объекта самому себе
            MyVector tmp(other); // временная копия
            swap(tmp); // меняем местами наши данные с временной копией
        }
        return *this;
    }

    MyVector(MyVector&& other) noexcept // перемещающий конструктор (MyVector&& - r-value ссылка, говорит что объект временный, его ресурсы можно переместить, а не копировать)
        : m_data(other.m_data), m_size(other.m_size), m_capacity(other.m_capacity) // список инициализации
    {
        other.m_data = nullptr; // обнуляем указатель
        other.m_size = 0;
        other.m_capacity = 0;
    }

    MyVector& operator=(MyVector&& other) noexcept // перемещающее присваивание
    {
        if (this != &other) {
            delete[] m_data; // освобождаем память
            m_data = other.m_data; // забираем данные у other
            m_size = other.m_size;
            m_capacity = other.m_capacity;
            other.m_data = nullptr; // обнуляем
            other.m_size = 0;
            other.m_capacity = 0;
        }
        return *this; // возвращает ссылку на себя
    }

    void push_back(const T& value) // добавление в конец
    {
        if (m_size == m_capacity) // есть ли место(если равны - места нет)
            grow(); // приватный метод - увеличивает память в 1.5 раза
        m_data[m_size] = value;
        ++m_size; // увеличение кол-ва эдементов
    }

    void insert(size_t pos, const T& value) // вставка в произвольное место
    {
        if (pos > m_size) // исключение, если вставка за пределами
            throw std::out_of_range("MyVector::insert: pos > size");

        if (m_size == m_capacity)
            grow();

        for (size_t i = m_size; i > pos; --i) // с конца до нужной позиции
            m_data[i] = m_data[i - 1]; // копируем элемент слева направо 

        m_data[pos] = value; // запис новое значение 
        ++m_size; // увеличение размера
    }

    void erase(size_t pos) // удавление элемента
    {
        if (pos >= m_size) // исключение
            throw std::out_of_range("MyVector::erase: pos >= size");

        for (size_t i = pos; i < m_size - 1; ++i) // сдвигаем элементы влево, чтобы закрыть дырку
            m_data[i] = m_data[i + 1];

        --m_size; // размер уменьшается 
    }

    void reserve(size_t new_cap) // резервирование памяти
    {
        if (new_cap <= m_capacity) return; // если нужно меньше, чем ест, ничего не происходит
        T* new_region = (new_cap > 0) ? new T[new_cap] : nullptr; // новая область памяти
        for (size_t i = 0; i < m_size; ++i) // копирование старых данных
            new_region[i] = m_data[i];
        delete[] m_data;
        m_data = new_region; // указатель теперь смотрит на новую, большую память
        m_capacity = new_cap; // обновление, сколько осталось
    }

    // быстрый доступ (геттеры)
    size_t capacity() const { return m_capacity; } // запас памяти

    T&       operator[](size_t i)       { return m_data[i]; } // возвращает ссылку, можно не только читать, но и писать
    const T& operator[](size_t i) const { return m_data[i]; }

    size_t size()  const { return m_size; } // реальное кол-во элементов
    bool   empty() const { return m_size == 0; } // истина, если вектор пуст

    void swap(MyVector& other) noexcept // обмен
    { // просто меняем 3 поля местами с другим вектором(не трогаем сами данные, меняем указатели)
        std::swap(m_data, other.m_data);
        std::swap(m_size, other.m_size);
        std::swap(m_capacity, other.m_capacity);
    }

private: // приватный рост
    void grow()
    {
        size_t new_cap = (m_capacity == 0) ? 1 : m_capacity * 1.5; // вычисляем новый размер
        if (new_cap == m_capacity) new_cap = m_capacity + 1; // страховка
        reserve(new_cap); // вызов метода выделения памяти
    }

    T*     m_data = nullptr; // указатель на начало выделенного массива в памяти
    size_t m_size = 0; // сколько элементов лежит в массиве
    size_t m_capacity = 0; // на сколько элементов выделено памяти
};