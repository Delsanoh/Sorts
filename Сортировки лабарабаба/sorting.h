#ifndef SORTING_H
#define SORTING_H

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <random>
#include <chrono>




// Вспомогательная функция для вывода
template<typename T>
void printStep(const std::vector<T>& arr, const std::string& message = "") {
    if (!message.empty()) {
        std::cout << message << ": ";
    }
    std::cout << "[";
    for (size_t i = 0; i < arr.size(); i++) {
        std::cout << arr[i];
        if (i < arr.size() - 1) std::cout << ", ";
    }
    std::cout << "]" << std::endl;
}

// ==================== АЛГОРИТМЫ СОРТИРОВКИ ====================

// 1. Сортировка пузырьком
template<typename T>
void bubbleSort(std::vector<T>& arr, bool verbose = false) {
    if (verbose) {
        std::cout << "\n=== СОРТИРОВКА ПУЗЫРЬКОМ ===" << std::endl;
        printStep(arr, "Начальный массив");
    }

    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                if (verbose && j % 3 == 0) {
                    std::cout << "Шаг " << i << "." << j << ": ";
                    printStep(arr);
                }
            }
        }
    }
    if (verbose) printStep(arr, "Отсортированный массив");
}

// 2. Шейкерная сортировка
template<typename T>
void shakerSort(std::vector<T>& arr, bool verbose = false) {
    if (verbose) {
        std::cout << "\n=== ШЕЙКЕРНАЯ СОРТИРОВКА ===" << std::endl;
        printStep(arr, "Начальный массив");
    }

    int left = 0, right = arr.size() - 1;
    while (left < right) {
        for (int i = left; i < right; i++) {
            if (arr[i] > arr[i + 1]) {
                std::swap(arr[i], arr[i + 1]);
            }
        }
        right--;

        for (int i = right; i > left; i--) {
            if (arr[i - 1] > arr[i]) {
                std::swap(arr[i - 1], arr[i]);
            }
        }
        left++;
    }
    if (verbose) printStep(arr, "Отсортированный массив");
}

// 3. Сортировка расчёской
template<typename T>
void combSort(std::vector<T>& arr, bool verbose = false) {
    if (verbose) {
        std::cout << "\n=== СОРТИРОВКА РАСЧЁСКОЙ ===" << std::endl;
        printStep(arr, "Начальный массив");
    }

    int n = arr.size();
    int gap = n;
    bool swapped = true;

    while (gap > 1 || swapped) {
        gap = std::max(1, (gap * 10) / 13);
        swapped = false;

        for (int i = 0; i + gap < n; i++) {
            if (arr[i] > arr[i + gap]) {
                std::swap(arr[i], arr[i + gap]);
                swapped = true;
            }
        }
    }
    if (verbose) printStep(arr, "Отсортированный массив");
}

// 4. Сортировка вставками
template<typename T>
void insertionSort(std::vector<T>& arr, bool verbose = false) {
    if (verbose) {
        std::cout << "\n=== СОРТИРОВКА ВСТАВКАМИ ===" << std::endl;
        printStep(arr, "Начальный массив");
    }

    for (size_t i = 1; i < arr.size(); i++) {
        T key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
    if (verbose) printStep(arr, "Отсортированный массив");
}

// 5. Сортировка выбором
template<typename T>
void selectionSort(std::vector<T>& arr, bool verbose = false) {
    if (verbose) {
        std::cout << "\n=== СОРТИРОВКА ВЫБОРОМ ===" << std::endl;
        printStep(arr, "Начальный массив");
    }

    for (size_t i = 0; i < arr.size() - 1; i++) {
        size_t minIndex = i;
        for (size_t j = i + 1; j < arr.size(); j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            std::swap(arr[i], arr[minIndex]);
        }
    }
    if (verbose) printStep(arr, "Отсортированный массив");
}

// 6. Быстрая сортировка
template<typename T>
int partition(std::vector<T>& arr, int low, int high) {
    T pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            std::swap(arr[i], arr[j]);
        }
    }
    std::swap(arr[i + 1], arr[high]);
    return i + 1;
}

template<typename T>
void quickSortHelper(std::vector<T>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSortHelper(arr, low, pi - 1);
        quickSortHelper(arr, pi + 1, high);
    }
}

template<typename T>
void quickSort(std::vector<T>& arr, bool verbose = false) {
    if (verbose) {
        std::cout << "\n=== БЫСТРАЯ СОРТИРОВКА ===" << std::endl;
        printStep(arr, "Начальный массив");
    }

    quickSortHelper(arr, 0, arr.size() - 1);
    if (verbose) printStep(arr, "Отсортированный массив");
}

// 7. Сортировка слиянием
template<typename T>
void merge(std::vector<T>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    std::vector<T> L(n1), R(n2);

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        }
        else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

template<typename T>
void mergeSortHelper(std::vector<T>& arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortHelper(arr, left, mid);
        mergeSortHelper(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

template<typename T>
void mergeSort(std::vector<T>& arr, bool verbose = false) {
    if (verbose) {
        std::cout << "\n=== СОРТИРОВКА СЛИЯНИЕМ ===" << std::endl;
        printStep(arr, "Начальный массив");
    }

    mergeSortHelper(arr, 0, arr.size() - 1);
    if (verbose) printStep(arr, "Отсортированный массив");
}

// 8. Сортировка подсчётом (только для int)
inline void countingSort(std::vector<int>& arr, bool verbose = false) {
    if (verbose) {
        std::cout << "\n=== СОРТИРОВКА ПОДСЧЁТОМ ===" << std::endl;
        printStep(arr, "Начальный массив");
    }

    if (arr.empty()) return;

    int maxVal = *std::max_element(arr.begin(), arr.end());
    int minVal = *std::min_element(arr.begin(), arr.end());
    int range = maxVal - minVal + 1;

    std::vector<int> count(range, 0);
    std::vector<int> output(arr.size());

    for (int num : arr) count[num - minVal]++;
    for (int i = 1; i < range; i++) count[i] += count[i - 1];

    for (int i = arr.size() - 1; i >= 0; i--) {
        output[count[arr[i] - minVal] - 1] = arr[i];
        count[arr[i] - minVal]--;
    }

    arr = output;
    if (verbose) printStep(arr, "Отсортированный массив");
}

// 9. BogoSort
template<typename T>
void bogoSort(std::vector<T>& arr, bool verbose = false) {
    if (verbose) {
        std::cout << "\n=== BOGOSORT ===" << std::endl;
        printStep(arr, "Начальный массив");
    }

    std::random_device rd;
    std::mt19937 g(rd());
    int attempts = 0;

    while (!std::is_sorted(arr.begin(), arr.end()) && attempts < 10000) {
        std::shuffle(arr.begin(), arr.end(), g);
        attempts++;
    }
    if (verbose) printStep(arr, "Отсортированный массив");
}

// 10. Пирамидальная сортировка
template<typename T>
void heapify(std::vector<T>& arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest]) largest = left;
    if (right < n && arr[right] > arr[largest]) largest = right;

    if (largest != i) {
        std::swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

template<typename T>
void heapSort(std::vector<T>& arr, bool verbose = false) {
    if (verbose) {
        std::cout << "\n=== ПИРАМИДАЛЬНАЯ СОРТИРОВКА ===" << std::endl;
        printStep(arr, "Начальный массив");
    }

    int n = arr.size();
    for (int i = n / 2 - 1; i >= 0; i--) heapify(arr, n, i);
    for (int i = n - 1; i > 0; i--) {
        std::swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
    if (verbose) printStep(arr, "Отсортированный массив");
}

// ==================== ГЕНЕРАЦИЯ ДАННЫХ ====================

// Генерация случайных целых чисел
inline std::vector<int> generateRandomInts(int count, int min = 0, int max = 100) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(min, max);

    std::vector<int> result(count);
    for (int i = 0; i < count; i++) result[i] = dis(gen);
    return result;
}

// Генерация случайных вещественных чисел
inline std::vector<double> generateRandomDoubles(int count, double min = 0.0, double max = 100.0) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(min, max);

    std::vector<double> result(count);
    for (int i = 0; i < count; i++) result[i] = dis(gen);
    return result;
}

// Генерация случайных строк
inline std::vector<std::string> generateRandomStrings(int count, int minLen = 3, int maxLen = 10) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> charDis('a', 'z');
    std::uniform_int_distribution<int> lenDis(minLen, maxLen);

    std::vector<std::string> result(count);
    for (int i = 0; i < count; i++) {
        int len = lenDis(gen);
        std::string str;
        for (int j = 0; j < len; j++) {
            str += static_cast<char>(charDis(gen));
        }
        result[i] = str;
    }
    return result;
}



#endif // SORTING_H