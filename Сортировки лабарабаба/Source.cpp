#include "interface.h"
#include <iostream>
#include <windows.h>

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::cout << "=== ПРОГРАММА ДЛЯ ИЗУЧЕНИЯ АЛГОРИТМОВ СОРТИРОВКИ ===" << std::endl;

    int choice;
    do
    {
        showMainMenu();
        std::cin >> choice;

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            continue;
        }

        switch (choice)
        {
        case 1:
        {
            manualInputMode();
            break;
        }
        case 2:
        {
            randomInputMode();
            break;
        }
        case 3:
        {
            std::cin.ignore();
            fileInputMode();
            break;
        }
        case 0:
        {
            std::cout << "Выход из программы" << std::endl;
            break;
        }
        default:
        {
            std::cout << "Неверный выбор" << std::endl;
        }
        }
    } while (choice != 0);

    return 0;
}