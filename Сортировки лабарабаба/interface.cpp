#include "interface.h"
#include "sorting.h"
#include "student.h"
#include <iostream>
#include <fstream>
#include <limits>

// Удаляем старый файл sorting.cpp

void showMainMenu() {
    std::cout << "\n=== ГЛАВНОЕ МЕНЮ ===" << std::endl;
    std::cout << "1. Непосредственный ввод" << std::endl;
    std::cout << "2. Генерация случайных данных" << std::endl;
    std::cout << "3. Ввод из файла" << std::endl;
    std::cout << "0. Выход" << std::endl;
    std::cout << "Выберите режим: ";
}

void showDataTypeMenu() {
    std::cout << "\n=== ВЫБОР ТИПА ДАННЫХ ===" << std::endl;
    std::cout << "1. Целые числа" << std::endl;
    std::cout << "2. Вещественные числа" << std::endl;
    std::cout << "3. Символы" << std::endl;
    std::cout << "4. Строки" << std::endl;
    std::cout << "5. Студенты" << std::endl;
    std::cout << "Выберите тип данных: ";
}

void showAlgorithmMenu() {
    std::cout << "\n=== ВЫБОР АЛГОРИТМА ===" << std::endl;
    std::cout << "1. Сортировка пузырьком" << std::endl;
    std::cout << "2. Шейкерная сортировка" << std::endl;
    std::cout << "3. Сортировка расчёской" << std::endl;
    std::cout << "4. Сортировка вставками" << std::endl;
    std::cout << "5. Сортировка выбором" << std::endl;
    std::cout << "6. Быстрая сортировка" << std::endl;
    std::cout << "7. Сортировка слиянием" << std::endl;
    std::cout << "8. Сортировка подсчётом" << std::endl;
    std::cout << "9. BogoSort" << std::endl;
    std::cout << "10. Пирамидальная" << std::endl;
    std::cout << "Выберите алгоритм: ";
}

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void manualInputMode() {
    // Упрощенная версия
    std::cout << "Режим ручного ввода" << std::endl;

    showDataTypeMenu();
    int dataChoice;
    std::cin >> dataChoice;
    clearInput();

    showAlgorithmMenu();
    int algChoice;
    std::cin >> algChoice;
    clearInput();

    DataType dataType = static_cast<DataType>(dataChoice - 1);
    SortAlgorithm algorithm = static_cast<SortAlgorithm>(algChoice - 1);

    // Тестовые данные
    std::cout << "Используем тестовые данные..." << std::endl;
    processSorting(dataType, algorithm, true);
}

void randomInputMode() {
    std::cout << "Режим генерации случайных данных" << std::endl;

    showDataTypeMenu();
    int dataChoice;
    std::cin >> dataChoice;
    clearInput();

    showAlgorithmMenu();
    int algChoice;
    std::cin >> algChoice;
    clearInput();

    DataType dataType = static_cast<DataType>(dataChoice - 1);
    SortAlgorithm algorithm = static_cast<SortAlgorithm>(algChoice - 1);

    std::cout << "Используем случайные данные..." << std::endl;
    processSorting(dataType, algorithm, true);
}

void fileInputMode() {
    std::cout << "Режим ввода из файла" << std::endl;
    std::cout << "Введите имя файла: ";
    std::string filename;
    std::getline(std::cin, filename);

    showDataTypeMenu();
    int dataChoice;
    std::cin >> dataChoice;
    clearInput();

    showAlgorithmMenu();
    int algChoice;
    std::cin >> algChoice;
    clearInput();

    DataType dataType = static_cast<DataType>(dataChoice - 1);
    SortAlgorithm algorithm = static_cast<SortAlgorithm>(algChoice - 1);

    std::cout << "Чтение данных из файла..." << std::endl;
    processSorting(dataType, algorithm, true);
}

void processSorting(DataType dataType, SortAlgorithm algorithm, bool verbose) {
    // Создаем тестовые данные в зависимости от типа
    switch (dataType) {
    case DataType::INT: {
        std::vector<int> data = { 5, 3, 8, 1, 9, 2, 7, 4, 6 };
        std::cout << "Исходные данные (целые числа): ";
        printStep(data);

        auto start = std::chrono::high_resolution_clock::now();

        switch (algorithm) {
        case SortAlgorithm::BUBBLE: bubbleSort(data, verbose); break;
        case SortAlgorithm::SHAKER: shakerSort(data, verbose); break;
        case SortAlgorithm::COMB: combSort(data, verbose); break;
        case SortAlgorithm::INSERTION: insertionSort(data, verbose); break;
        case SortAlgorithm::SELECTION: selectionSort(data, verbose); break;
        case SortAlgorithm::QUICK: quickSort(data, verbose); break;
        case SortAlgorithm::MERGE: mergeSort(data, verbose); break;
        case SortAlgorithm::COUNTING: countingSort(data, verbose); break;
        case SortAlgorithm::BOGO: bogoSort(data, verbose); break;
        case SortAlgorithm::HEAP: heapSort(data, verbose); break;
        }

        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        std::cout << "Время выполнения: " << duration.count() << " мс" << std::endl;
        std::cout << "Результат: ";
        printStep(data);
        break;
    }

    case DataType::DOUBLE: {
        std::vector<double> data = { 5.5, 3.3, 8.8, 1.1, 9.9, 2.2, 7.7, 4.4, 6.6 };
        std::cout << "Исходные данные (вещественные числа): ";
        printStep(data);

        auto start = std::chrono::high_resolution_clock::now();

        switch (algorithm) {
        case SortAlgorithm::BUBBLE: bubbleSort(data, verbose); break;
        case SortAlgorithm::SHAKER: shakerSort(data, verbose); break;
        case SortAlgorithm::COMB: combSort(data, verbose); break;
        case SortAlgorithm::INSERTION: insertionSort(data, verbose); break;
        case SortAlgorithm::SELECTION: selectionSort(data, verbose); break;
        case SortAlgorithm::QUICK: quickSort(data, verbose); break;
        case SortAlgorithm::MERGE: mergeSort(data, verbose); break;
        case SortAlgorithm::BOGO: bogoSort(data, verbose); break;
        case SortAlgorithm::HEAP: heapSort(data, verbose); break;
        default: std::cout << "Алгоритм не поддерживается" << std::endl;
        }

        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        std::cout << "Время выполнения: " << duration.count() << " мс" << std::endl;
        std::cout << "Результат: ";
        printStep(data);
        break;
    }

    case DataType::CHAR: {
        std::vector<char> data = { 'z', 'a', 'm', 'b', 'c', 'x', 'y', 'd', 'e' };
        std::cout << "Исходные данные (символы): ";
        printStep(data);

        auto start = std::chrono::high_resolution_clock::now();

        switch (algorithm) {
        case SortAlgorithm::BUBBLE: bubbleSort(data, verbose); break;
        case SortAlgorithm::SHAKER: shakerSort(data, verbose); break;
        case SortAlgorithm::COMB: combSort(data, verbose); break;
        case SortAlgorithm::INSERTION: insertionSort(data, verbose); break;
        case SortAlgorithm::SELECTION: selectionSort(data, verbose); break;
        case SortAlgorithm::QUICK: quickSort(data, verbose); break;
        case SortAlgorithm::MERGE: mergeSort(data, verbose); break;
        case SortAlgorithm::BOGO: bogoSort(data, verbose); break;
        case SortAlgorithm::HEAP: heapSort(data, verbose); break;
        }

        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        std::cout << "Время выполнения: " << duration.count() << " мс" << std::endl;
        std::cout << "Результат: ";
        printStep(data);
        break;
    }

    case DataType::STRING: {
        std::vector<std::string> data = { "banana", "apple", "cherry", "date", "elderberry" };
        std::cout << "Исходные данные (строки): ";
        printStep(data);

        auto start = std::chrono::high_resolution_clock::now();

        switch (algorithm) {
        case SortAlgorithm::BUBBLE: bubbleSort(data, verbose); break;
        case SortAlgorithm::SHAKER: shakerSort(data, verbose); break;
        case SortAlgorithm::COMB: combSort(data, verbose); break;
        case SortAlgorithm::INSERTION: insertionSort(data, verbose); break;
        case SortAlgorithm::SELECTION: selectionSort(data, verbose); break;
        case SortAlgorithm::QUICK: quickSort(data, verbose); break;
        case SortAlgorithm::MERGE: mergeSort(data, verbose); break;
        case SortAlgorithm::BOGO: bogoSort(data, verbose); break;
        case SortAlgorithm::HEAP: heapSort(data, verbose); break;
        }

        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        std::cout << "Время выполнения: " << duration.count() << " мс" << std::endl;
        std::cout << "Результат: ";
        printStep(data);
        break;
    }

    case DataType::STUDENT: {
        std::vector<Student> data = generateRandomStudents(5);
        std::cout << "Исходные данные (студенты):" << std::endl;
        printStudents(data);

        auto start = std::chrono::high_resolution_clock::now();

        switch (algorithm) {
        case SortAlgorithm::BUBBLE: bubbleSort(data, verbose); break;
        case SortAlgorithm::SHAKER: shakerSort(data, verbose); break;
        case SortAlgorithm::COMB: combSort(data, verbose); break;
        case SortAlgorithm::INSERTION: insertionSort(data, verbose); break;
        case SortAlgorithm::SELECTION: selectionSort(data, verbose); break;
        case SortAlgorithm::QUICK: quickSort(data, verbose); break;
        case SortAlgorithm::MERGE: mergeSort(data, verbose); break;
        case SortAlgorithm::BOGO: bogoSort(data, verbose); break;
        case SortAlgorithm::HEAP: heapSort(data, verbose); break;
        }

        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        std::cout << "Время выполнения: " << duration.count() << " мс" << std::endl;
        std::cout << "Результат:" << std::endl;
        printStudents(data);
        break;
    }
    }
}