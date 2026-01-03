#include "interface.h"
#include "sorting.h"
#include "student.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
#include <chrono>
#include <random>
#include <filesystem>

void showMainMenu()
{
    std::cout << "\n=== ГЛАВНОЕ МЕНЮ ===" << std::endl;
    std::cout << "1. Непосредственный ввод и запись в файл" << std::endl;
    std::cout << "2. Генерация случайных данных и запись в файл" << std::endl;
    std::cout << "3. Ввод из файла и вывод на консоль" << std::endl;
    std::cout << "0. Выход" << std::endl;
    std::cout << "Выберите режим: ";
}

void showDataTypeMenu()
{
    std::cout << "\n=== ВЫБОР ТИПА ДАННЫХ ===" << std::endl;
    std::cout << "1. Целые числа" << std::endl;
    std::cout << "2. Вещественные числа" << std::endl;
    std::cout << "3. Символы" << std::endl;
    std::cout << "4. Строки" << std::endl;
    std::cout << "5. Студенты" << std::endl;
    std::cout << "Выберите тип данных: ";
}

void showAlgorithmMenu()
{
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

void clearInput()
{
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// ==================== ФУНКЦИИ ДЛЯ РАБОТЫ С ФАЙЛАМИ ====================

// Проверка файла на существование, открытие и пустоту
bool checkFile(const std::string& filename)
{
    // Проверка существования файла
    std::ifstream testFile(filename);
    if (!testFile.is_open())
    {
        std::cout << "Ошибка: файл '" << filename << "' не существует или не может быть открыт!" << std::endl;
        return false;
    }

    // Проверка на пустоту
    testFile.seekg(0, std::ios::end);
    if (testFile.tellg() == 0)
    {
        std::cout << "Ошибка: файл '" << filename << "' пуст!" << std::endl;
        testFile.close();
        return false;
    }

    testFile.close();
    return true;
}

// Шаблонная функция чтения из файла
template<typename T>
bool readFromFile(const std::string& filename, std::vector<T>& data)
{
    if (!checkFile(filename))
    {
        return false;
    }

    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cout << "Ошибка: не удалось открыть файл " << filename << std::endl;
        return false;
    }

    T value;
    while (file >> value)
    {
        data.push_back(value);
    }

    file.close();
    return true;
}

// Специализация для строк (чтение целиком)
template<>
bool readFromFile<std::string>(const std::string& filename, std::vector<std::string>& data)
{
    if (!checkFile(filename))
    {
        return false;
    }

    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cout << "Ошибка: не удалось открыть файл " << filename << std::endl;
        return false;
    }

    std::string line;
    while (std::getline(file, line))
    {
        if (!line.empty())
        {
            data.push_back(line);
        }
    }

    file.close();
    return !data.empty();
}

// Функция сохранения в файл
template<typename T>
void saveToFile(const std::string& filename, const std::vector<T>& data)
{
    std::ofstream file(filename);
    if (!file.is_open())
    {
        std::cout << "Ошибка: не удалось создать файл " << filename << std::endl;
        return;
    }

    for (size_t i = 0; i < data.size(); ++i)
    {
        file << data[i];
        if (i < data.size() - 1)
        {
            file << "\n";
        }
    }

    file.close();
    std::cout << "Результаты сохранены в " << filename << std::endl;
}

// Специализация для студентов
template<>
void saveToFile<Student>(const std::string& filename, const std::vector<Student>& data)
{
    std::ofstream file(filename);
    if (!file.is_open())
    {
        std::cout << "Ошибка: не удалось создать файл " << filename << std::endl;
        return;
    }

    for (size_t i = 0; i < data.size(); ++i)
    {
        file << data[i].toString();
        if (i < data.size() - 1)
        {
            file << "\n";
        }
    }

    file.close();
    std::cout << "Результаты сохранены в " << filename << std::endl;
}

// ==================== РЕЖИМЫ РАБОТЫ ====================

// Режим 1: Непосредственный ввод и запись в файл
void manualInputMode()
{
    std::cout << "\n=== РЕЖИМ НЕПОСРЕДСТВЕННОГО ВВОДА ===" << std::endl;

    showDataTypeMenu();
    int dataChoice;
    std::cin >> dataChoice;
    clearInput();

    if (dataChoice < 1 || dataChoice > 5)
    {
        std::cout << "Неверный выбор типа данных!" << std::endl;
        return;
    }

    DataType dataType = static_cast<DataType>(dataChoice - 1);

    showAlgorithmMenu();
    int algChoice;
    std::cin >> algChoice;
    clearInput();

    if (algChoice < 1 || algChoice > 10)
    {
        std::cout << "Неверный выбор алгоритма!" << std::endl;
        return;
    }

    SortAlgorithm algorithm = static_cast<SortAlgorithm>(algChoice - 1);

    std::cout << "Введите имя файла для сохранения результатов: ";
    std::string outputFilename;
    std::getline(std::cin, outputFilename);

    std::cout << "Показывать подробный вывод шагов? (1 - да, 0 - нет): ";
    int verboseChoice;
    std::cin >> verboseChoice;
    clearInput();
    bool verbose = (verboseChoice == 1);

    // Обработка в зависимости от типа данных
    switch (dataType)
    {
    case DataType::INT:
    {
        std::cout << "Введите целые числа через пробел (для завершения введите любой нечисловой символ):" << std::endl;
        std::vector<int> data;
        int value;
        while (std::cin >> value)
        {
            data.push_back(value);
        }
        clearInput();

        if (!data.empty())
        {
            processSortingTemplate(data, algorithm, verbose);
            saveToFile(outputFilename, data);
        }
        break;
    }
    case DataType::DOUBLE:
    {
        std::cout << "Введите вещественные числа через пробел (для завершения введите любой нечисловой символ):" << std::endl;
        std::vector<double> data;
        double value;
        while (std::cin >> value)
        {
            data.push_back(value);
        }
        clearInput();

        if (!data.empty())
        {
            processSortingTemplate(data, algorithm, verbose);
            saveToFile(outputFilename, data);
        }
        break;
    }
    case DataType::CHAR:
    {
        std::cout << "Введите символы через пробел (для завершения введите '#'):" << std::endl;
        std::vector<char> data;
        char value;
        while (std::cin >> value && value != '#')
        {
            data.push_back(value);
        }
        clearInput();

        if (!data.empty())
        {
            processSortingTemplate(data, algorithm, verbose);
            saveToFile(outputFilename, data);
        }
        break;
    }
    case DataType::STRING:
    {
        std::cout << "Введите строки (по одной в строке, для завершения введите пустую строку):" << std::endl;
        std::vector<std::string> data;
        std::string value;
        clearInput();

        while (std::getline(std::cin, value) && !value.empty())
        {
            data.push_back(value);
        }

        if (!data.empty())
        {
            processSortingTemplate(data, algorithm, verbose);
            saveToFile(outputFilename, data);
        }
        break;
    }
    case DataType::STUDENT:
    {
        std::cout << "Введите количество студентов: ";
        int count;
        std::cin >> count;
        clearInput();

        if (count <= 0)
        {
            std::cout << "Количество должно быть положительным!" << std::endl;
            return;
        }

        std::vector<Student> data;
        for (int i = 0; i < count; i++)
        {
            std::cout << "\nСтудент " << (i + 1) << ":" << std::endl;

            int course, group;
            std::string lastName, firstName, middleName;
            std::vector<int> marks;

            std::cout << "Курс: ";
            std::cin >> course;
            std::cout << "Группа: ";
            std::cin >> group;
            clearInput();

            std::cout << "Фамилия: ";
            std::getline(std::cin, lastName);
            std::cout << "Имя: ";
            std::getline(std::cin, firstName);
            std::cout << "Отчество: ";
            std::getline(std::cin, middleName);

            std::cout << "Введите 3 оценки через пробел: ";
            for (int j = 0; j < 3; j++)
            {
                int mark;
                std::cin >> mark;
                marks.push_back(mark);
            }
            clearInput();

            data.emplace_back(course, group, lastName, firstName, middleName, marks);
        }

        if (!data.empty())
        {
            processSortingStudents(data, algorithm, verbose);
            saveToFile(outputFilename, data);
        }
        break;
    }
    }
}

// Режим 2: Генерация случайных данных и запись в файл
void randomInputMode()
{
    std::cout << "\n=== РЕЖИМ ГЕНЕРАЦИИ СЛУЧАЙНЫХ ДАННЫХ ===" << std::endl;

    showDataTypeMenu();
    int dataChoice;
    std::cin >> dataChoice;
    clearInput();

    if (dataChoice < 1 || dataChoice > 5)
    {
        std::cout << "Неверный выбор типа данных!" << std::endl;
        return;
    }

    DataType dataType = static_cast<DataType>(dataChoice - 1);

    std::cout << "Введите количество элементов: ";
    int count;
    std::cin >> count;
    clearInput();

    if (count <= 0)
    {
        std::cout << "Количество элементов должно быть положительным!" << std::endl;
        return;
    }

    showAlgorithmMenu();
    int algChoice;
    std::cin >> algChoice;
    clearInput();

    if (algChoice < 1 || algChoice > 10)
    {
        std::cout << "Неверный выбор алгоритма!" << std::endl;
        return;
    }

    SortAlgorithm algorithm = static_cast<SortAlgorithm>(algChoice - 1);

    std::cout << "Введите имя файла для сохранения результатов: ";
    std::string outputFilename;
    std::getline(std::cin, outputFilename);

    std::cout << "Показывать подробный вывод шагов? (1 - да, 0 - нет): ";
    int verboseChoice;
    std::cin >> verboseChoice;
    clearInput();
    bool verbose = (verboseChoice == 1);

    switch (dataType)
    {
    case DataType::INT:
    {
        std::vector<int> data = generateRandomInts(count, 0, 1000);
        std::cout << "\nСгенерировано " << count << " случайных целых чисел" << std::endl;
        processSortingTemplate(data, algorithm, verbose);
        saveToFile(outputFilename, data);
        break;
    }
    case DataType::DOUBLE:
    {
        std::vector<double> data = generateRandomDoubles(count, 0.0, 1000.0);
        std::cout << "\nСгенерировано " << count << " случайных вещественных чисел" << std::endl;
        processSortingTemplate(data, algorithm, verbose);
        saveToFile(outputFilename, data);
        break;
    }
    case DataType::CHAR:
    {
        std::vector<char> data;
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis('A', 'z');

        for (int i = 0; i < count; i++)
        {
            data.push_back(static_cast<char>(dis(gen)));
        }
        std::cout << "\nСгенерировано " << count << " случайных символов" << std::endl;
        processSortingTemplate(data, algorithm, verbose);
        saveToFile(outputFilename, data);
        break;
    }
    case DataType::STRING:
    {
        std::vector<std::string> data = generateRandomStrings(count);
        std::cout << "\nСгенерировано " << count << " случайных строк" << std::endl;
        processSortingTemplate(data, algorithm, verbose);
        saveToFile(outputFilename, data);
        break;
    }
    case DataType::STUDENT:
    {
        std::vector<Student> data = generateRandomStudents(count);
        std::cout << "\nСгенерировано " << count << " случайных студентов" << std::endl;
        processSortingStudents(data, algorithm, verbose);
        saveToFile(outputFilename, data);
        break;
    }
    }
}

// Режим 3: Ввод из файла и вывод на консоль
void fileInputMode()
{
    std::cout << "\n=== РЕЖИМ ВВОДА ИЗ ФАЙЛА ===" << std::endl;

    showDataTypeMenu();
    int dataChoice;
    std::cin >> dataChoice;
    clearInput();

    if (dataChoice < 1 || dataChoice > 5)
    {
        std::cout << "Неверный выбор типа данных!" << std::endl;
        return;
    }

    DataType dataType = static_cast<DataType>(dataChoice - 1);

    // Запрос имени файла
    std::cout << "\nВведите имя файла для чтения: ";
    std::string inputFilename;
    std::getline(std::cin, inputFilename);

    showAlgorithmMenu();
    int algChoice;
    std::cin >> algChoice;
    clearInput();

    if (algChoice < 1 || algChoice > 10)
    {
        std::cout << "Неверный выбор алгоритма!" << std::endl;
        return;
    }

    SortAlgorithm algorithm = static_cast<SortAlgorithm>(algChoice - 1);

    std::cout << "Показывать подробный вывод шагов? (1 - да, 0 - нет): ";
    int verboseChoice;
    std::cin >> verboseChoice;
    clearInput();
    bool verbose = (verboseChoice == 1);

    // Обработка в зависимости от типа данных
    switch (dataType)
    {
    case DataType::INT:
    {
        std::vector<int> data;
        if (readFromFile(inputFilename, data))
        {
            std::cout << "\nУспешно загружено " << data.size() << " целых чисел" << std::endl;
            processSortingTemplate(data, algorithm, verbose);
        }
        break;
    }
    case DataType::DOUBLE:
    {
        std::vector<double> data;
        if (readFromFile(inputFilename, data))
        {
            std::cout << "\nУспешно загружено " << data.size() << " вещественных чисел" << std::endl;
            processSortingTemplate(data, algorithm, verbose);
        }
        break;
    }
    case DataType::CHAR:
    {
        std::vector<char> data;
        if (readFromFile(inputFilename, data))
        {
            std::cout << "\nУспешно загружено " << data.size() << " символов" << std::endl;
            processSortingTemplate(data, algorithm, verbose);
        }
        break;
    }
    case DataType::STRING:
    {
        std::vector<std::string> data;
        if (readFromFile(inputFilename, data))
        {
            std::cout << "\nУспешно загружено " << data.size() << " строк" << std::endl;
            processSortingTemplate(data, algorithm, verbose);
        }
        break;
    }
    case DataType::STUDENT:
    {
        std::vector<Student> data = readStudentsFromFile(inputFilename);
        if (!data.empty())
        {
            std::cout << "\nУспешно загружено " << data.size() << " студентов" << std::endl;
            processSortingStudents(data, algorithm, verbose);
        }
        else
        {
            std::cout << "Не удалось загрузить студентов из файла!" << std::endl;
        }
        break;
    }
    }
}

// ==================== ШАБЛОННЫЕ ФУНКЦИИ СОРТИРОВКИ ====================

template<typename T>
void processSortingTemplate(std::vector<T>& data, SortAlgorithm algorithm, bool verbose)
{
    if (data.empty())
    {
        std::cout << "Нет данных для сортировки!" << std::endl;
        return;
    }

    std::cout << "\n=== НАЧАЛО СОРТИРОВКИ ===" << std::endl;
    std::cout << "Элементов: " << data.size() << std::endl;

    if (data.size() <= 20)
    {
        std::cout << "Исходные данные: ";
        printStep(data);
    }
    else
    {
        std::cout << "Первые 10 элементов: ";
        std::vector<T> firstElements(data.begin(), data.begin() + std::min(10, (int)data.size()));
        printStep(firstElements);
    }

    auto start = std::chrono::high_resolution_clock::now();

    // Выполнение сортировки
    switch (algorithm)
    {
    case SortAlgorithm::BUBBLE:
    {
        bubbleSort(data, verbose);
        break;
    }
    case SortAlgorithm::SHAKER:
    {
        shakerSort(data, verbose);
        break;
    }
    case SortAlgorithm::COMB:
    {
        combSort(data, verbose);
        break;
    }
    case SortAlgorithm::INSERTION:
    {
        insertionSort(data, verbose);
        break;
    }
    case SortAlgorithm::SELECTION:
    {
        selectionSort(data, verbose);
        break;
    }
    case SortAlgorithm::QUICK:
    {
        quickSort(data, verbose);
        break;
    }
    case SortAlgorithm::MERGE:
    {
        mergeSort(data, verbose);
        break;
    }
    case SortAlgorithm::COUNTING:
    {
        if constexpr (std::is_same_v<T, int>)
        {
            countingSort(data, verbose);
        }
        else
        {
            std::cout << "Сортировка подсчётом поддерживает только целые числа!" << std::endl;
            return;
        }
        break;
    }
    case SortAlgorithm::BOGO:
    {
        bogoSort(data, verbose);
        break;
    }
    case SortAlgorithm::HEAP:
    {
        heapSort(data, verbose);
        break;
    }
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "\n=== РЕЗУЛЬТАТЫ ===" << std::endl;
    std::cout << "Время выполнения: " << duration.count() << " мс" << std::endl;

    // Проверка отсортированности
    if (std::is_sorted(data.begin(), data.end()))
    {
        std::cout << "Массив корректно отсортирован" << std::endl;
    }
    else
    {
        std::cout << "Массив не отсортирован!" << std::endl;
    }

    if (data.size() <= 20)
    {
        std::cout << "Отсортированные данные: ";
        printStep(data);
    }
    else
    {
        std::cout << "Первые 10 отсортированных элементов: ";
        std::vector<T> firstSorted(data.begin(), data.begin() + std::min(10, (int)data.size()));
        printStep(firstSorted);
    }
}

void processSortingStudents(std::vector<Student>& data, SortAlgorithm algorithm, bool verbose)
{
    if (data.empty())
    {
        std::cout << "Нет данных для сортировки!" << std::endl;
        return;
    }

    std::cout << "\n=== НАЧАЛО СОРТИРОВКИ СТУДЕНТОВ ===" << std::endl;
    std::cout << "Студентов: " << data.size() << std::endl;

    if (data.size() <= 10)
    {
        std::cout << "Исходные данные:" << std::endl;
        printStudents(data);
    }

    auto start = std::chrono::high_resolution_clock::now();

    // Выполнение сортировки
    switch (algorithm)
    {
    case SortAlgorithm::BUBBLE:
    {
        bubbleSort(data, verbose);
        break;
    }
    case SortAlgorithm::SHAKER:
    {
        shakerSort(data, verbose);
        break;
    }
    case SortAlgorithm::COMB:
    {
        combSort(data, verbose);
        break;
    }
    case SortAlgorithm::INSERTION:
    {
        insertionSort(data, verbose);
        break;
    }
    case SortAlgorithm::SELECTION:
    {
        selectionSort(data, verbose);
        break;
    }
    case SortAlgorithm::QUICK:
    {
        quickSort(data, verbose);
        break;
    }
    case SortAlgorithm::MERGE:
    {
        mergeSort(data, verbose);
        break;
    }
    case SortAlgorithm::BOGO:
    {
        bogoSort(data, verbose);
        break;
    }
    case SortAlgorithm::HEAP:
    {
        heapSort(data, verbose);
        break;
    }
    case SortAlgorithm::COUNTING:
    {
        std::cout << "Сортировка подсчётом не поддерживается для студентов!" << std::endl;
        return;
    }
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "\n=== РЕЗУЛЬТАТЫ ===" << std::endl;
    std::cout << "Время выполнения: " << duration.count() << " мс" << std::endl;

    // Проверка отсортированности
    if (std::is_sorted(data.begin(), data.end()))
    {
        std::cout << "✓ Студенты корректно отсортированы" << std::endl;
    }
    else
    {
        std::cout << "✗ Студенты не отсортированы!" << std::endl;
    }

    if (data.size() <= 10)
    {
        std::cout << "\nОтсортированные студенты:" << std::endl;
        printStudents(data);
    }
    else
    {
        std::cout << "\nПервые 5 отсортированных студентов:" << std::endl;
        std::vector<Student> firstStudents(data.begin(), data.begin() + std::min(5, (int)data.size()));
        printStudents(firstStudents);
    }
}
template void processSortingTemplate<int>(std::vector<int>&, SortAlgorithm, bool);
template void processSortingTemplate<double>(std::vector<double>&, SortAlgorithm, bool);
template void processSortingTemplate<char>(std::vector<char>&, SortAlgorithm, bool);
template void processSortingTemplate<std::string>(std::vector<std::string>&, SortAlgorithm, bool);

// Явные специализации для сохранения в файл
template void saveToFile<int>(const std::string&, const std::vector<int>&);
template void saveToFile<double>(const std::string&, const std::vector<double>&);
template void saveToFile<char>(const std::string&, const std::vector<char>&);
template void saveToFile<std::string>(const std::string&, const std::vector<std::string>&);