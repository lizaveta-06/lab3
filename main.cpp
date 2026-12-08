#include "my_vector.h"
#include "my_list.h"
#include "my_singly_list.h"
#include <iostream>
#include <utility>

// Подключаем windows.h ТОЛЬКО если собираем на Windows
#ifdef _WIN32
#include <windows.h>
#endif

// Функция печати через ИТЕРАТОРЫ
template <typename Container>
void print_iter(Container& c, const char* label)
{
    std::cout << label << ": ";
    bool first = true;
    for (auto it = c.begin(); it != c.end(); ++it) {
        if (!first) std::cout << ", ";
        std::cout << *it; // разыменование итератора
        first = false;
    }
    std::cout << "\n";
}

int main()
{
    // Включаем UTF-8 ТОЛЬКО на Windows
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    // ==========================================
    // ДЕМОНСТРАЦИЯ ВЕКТОРА
    // ==========================================
    std::cout << "--- Тест MyVector ---\n";
    MyVector<int> v;
    for (int i = 0; i < 10; ++i) v.push_back(i);
    print_iter(v, "После push_back 0..9");
    std::cout << "Размер: " << v.size() << "\n";
    v.erase(6); v.erase(4); v.erase(2);
    print_iter(v, "После удаления 3-го, 5-го, 7-го");
    v.insert(0, 10);
    print_iter(v, "После insert(0, 10)");
    v.insert(v.size() / 2, 20);
    print_iter(v, "После insert(size/2, 20)");
    v.push_back(30);
    print_iter(v, "После push_back(30)");

    // ==========================================
    // ДЕМОНСТРАЦИЯ ДВУСВЯЗНОГО СПИСКА
    // ==========================================
    std::cout << "\n--- Тест MyList (двусвязный) ---\n";
    MyList<int> list;
    for (int i = 0; i < 10; ++i) list.push_back(i);
    print_iter(list, "После push_back 0..9");
    std::cout << "Размер: " << list.size() << "\n";
    list.erase(6); list.erase(4); list.erase(2);
    print_iter(list, "После удаления 3-го, 5-го, 7-го");
    list.insert(0, 10);
    print_iter(list, "После insert(0, 10)");
    list.insert(list.size() / 2, 20);
    print_iter(list, "После insert(size/2, 20)");
    list.push_back(30);
    print_iter(list, "После push_back(30)");

    // ==========================================
    // ДЕМОНСТРАЦИЯ ОДНОСВЯЗНОГО СПИСКА
    // ==========================================
    std::cout << "\n--- Тест MySinglyList (односвязный) ---\n";
    MySinglyList<int> flist;
    for (int i = 0; i < 10; ++i) flist.push_back(i);
    print_iter(flist, "После push_back 0..9");
    std::cout << "Размер: " << flist.size() << "\n";
    flist.erase(6); flist.erase(4); flist.erase(2);
    print_iter(flist, "После удаления 3-го, 5-го, 7-го");
    flist.insert(0, 10);
    print_iter(flist, "После insert(0, 10)");
    flist.insert(flist.size() / 2, 20);
    print_iter(flist, "После insert(size/2, 20)");
    flist.push_back(30);
    print_iter(flist, "После push_back(30)");

    // ==========================================
    // ТЕСТ СЕМАНТИКИ ПЕРЕМЕЩЕНИЯ (MOVE)
    // ==========================================
    std::cout << "\n--- Тест Move Semantics ---\n";
    
    MyVector<int> vec1;
    vec1.push_back(100);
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