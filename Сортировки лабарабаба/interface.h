#ifndef INTERFACE_H
#define INTERFACE_H

#include "sorting.h"
#include "student.h"
#include <chrono>
#include <fstream>
#include <string>
#include <vector>

enum class DataType { INT, DOUBLE, CHAR, STRING, STUDENT };
enum class SortAlgorithm {
    BUBBLE, SHAKER, COMB, INSERTION, SELECTION,
    QUICK, MERGE, COUNTING, BOGO, HEAP
};


// Функции интерфейса
void showMainMenu();
void showDataTypeMenu();
void showAlgorithmMenu();
void clearInput();
void manualInputMode();
void randomInputMode();
void fileInputMode();

// Шаблонные функции сортировки
template<typename T>
void processSortingTemplate(std::vector<T>& data, SortAlgorithm algorithm, bool verbose);
void processSortingStudents(std::vector<Student>& data, SortAlgorithm algorithm, bool verbose);
// Функции для работы с файлами
bool checkFile(const std::string& filename);
template<typename T>
bool readFromFile(const std::string& filename, std::vector<T>& data);
template<typename T>
void saveToFile(const std::string& filename, const std::vector<T>& data);

#endif // INTERFACE_H