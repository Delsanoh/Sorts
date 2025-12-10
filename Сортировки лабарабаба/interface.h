#ifndef INTERFACE_H
#define INTERFACE_H

#include <vector>
#include <string>

enum class DataType { INT, DOUBLE, CHAR, STRING, STUDENT };
enum class SortAlgorithm { BUBBLE, SHAKER, COMB, INSERTION, SELECTION, QUICK, MERGE, COUNTING, BOGO, HEAP };

void showMainMenu();
void showDataTypeMenu();
void showAlgorithmMenu();

void manualInputMode();
void randomInputMode();
void fileInputMode();

void processSorting(DataType dataType, SortAlgorithm algorithm, bool verbose);

#endif