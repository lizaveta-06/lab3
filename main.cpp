#include "my_vector.h"
#include "my_list.h"
#include "my_singly_list.h"
#include <iostream>
#include <utility>

#ifdef _WIN32
#include <windows.h>
#endif

// функция печати через итераторы
template <typename Container>
void print_iter(Container& c, const char* label) // с - ссылка на контейнер
{
    std::cout << label << ": "; 
    bool first = true; // флаг, чтобы не ставить запятую перед 1ым элементом
    for (auto it = c.begin(); it != c.end(); ++it) { // идем итератором от начала до конца
        if (!first) std::cout << ", ";
        std::cout << *it; // разыменование итератора
        first = false; // помечаем, что 1ый элемент напечатан 
    }
    std::cout << "\n";
}

int main()
{

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    // последовательный контейнер - вектор
    std::cout << "MyVector\n";
    MyVector<int> v; // создаем вектор типа int
    for (int i = 0; i < 10; ++i) v.push_back(i); // элементы от 0 до 9
    print_iter(v, "После push_back 0..9");
    std::cout << "Размер: " << v.size() << "\n";
    v.erase(6); v.erase(4); v.erase(2); // удаляем 7-й 5-й и 3-й элементы
    print_iter(v, "Удаление");
    v.insert(0, 10); // 10 вставляем в начало
    print_iter(v, "Вставка в начало");
    v.insert(v.size() / 2, 20);
    print_iter(v, "Добавление в середину");
    v.push_back(30);
    print_iter(v, "Добавление в конец");

    //двусвязный список
    std::cout << "\nMyList (двусвязный список)\n";
    MyList<int> list;
    for (int i = 0; i < 10; ++i) list.push_back(i);
    print_iter(list, "После push_back 0..9");
    std::cout << "Размер: " << list.size() << "\n";
    list.erase(6); list.erase(4); list.erase(2);
    print_iter(list, "Удаление");
    list.insert(0, 10);
    print_iter(list, "Вставка в начало");
    list.insert(list.size() / 2, 20);
    print_iter(list, "Добавление в середину");
    list.push_back(30);
    print_iter(list, "Добавление в конец");

    // односвязный список
    std::cout << "\nMySinglyList (односвязный список)\n";
    MySinglyList<int> flist;
    for (int i = 0; i < 10; ++i) flist.push_back(i);
    print_iter(flist, "После push_back 0..9");
    std::cout << "Размер: " << flist.size() << "\n";
    flist.erase(6); flist.erase(4); flist.erase(2);
    print_iter(flist, "Удаление");
    flist.insert(0, 10);
    print_iter(flist, "Вставка в начало");
    flist.insert(flist.size() / 2, 20);
    print_iter(flist, "Вставка в середину");
    flist.push_back(30);
    print_iter(flist, "Вставка в конец");

    // семантика перемещения
    std::cout << "\nMove Semantics\n";
    
    MyVector<int> vec1; // создаем вектор 
    vec1.push_back(100); // добавляем элементы
    vec1.push_back(200);
    std::cout << "До: vec1 size=" << vec1.size() << "\n";
    
    MyVector<int> vec2 = std::move(vec1);
    std::cout << "После: vec1 size=" << vec1.size() << " (пустой), vec2 size=" << vec2.size() << "\n";
    
    MyList<int> list1;
    list1.push_back(1);
    list1.push_back(2);
    MyList<int> list2 = std::move(list1);
    std::cout << "После: list1 size=" << list1.size() << " (пустой), list2 size=" << list2.size() << "\n";
    
    MySinglyList<int> s_list1;
    s_list1.push_back(5);
    s_list1.push_back(6);
    MySinglyList<int> s_list2 = std::move(s_list1);
    std::cout << "После: s_list1 size=" << s_list1.size() << " (пустой), s_list2 size=" << s_list2.size() << "\n";

    return 0;
}