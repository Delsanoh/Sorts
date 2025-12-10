#include "student.h"
#include <random>
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>

// Конструкторы
Student::Student() : course(1), group(1) {}

Student::Student(int crs, int grp, const std::string& ln,
    const std::string& fn, const std::string& mn,
    const std::vector<int>& mks)
    : course(crs), group(grp), lastName(ln),
    firstName(fn), middleName(mn), marks(mks) {
    if (marks.size() < 3) marks.resize(3, 0);
}

// Методы
double Student::getAverage() const {
    if (marks.empty()) return 0.0;
    double sum = 0.0;
    for (int mark : marks) sum += mark;
    return sum / marks.size();
}

std::string Student::getFullName() const {
    return lastName + " " + firstName + " " + middleName;
}

std::string Student::toString() const {
    std::stringstream ss;
    ss << course << "," << group << ","
        << lastName << "," << firstName << "," << middleName << ",";
    for (size_t i = 0; i < marks.size(); i++) {
        ss << marks[i];
        if (i < marks.size() - 1) ss << ",";
    }
    return ss.str();
}

// Операторы сравнения
bool Student::operator<(const Student& other) const {
    if (course != other.course) return course < other.course;
    if (group != other.group) return group < other.group;
    if (lastName != other.lastName) return lastName < other.lastName;
    if (firstName != other.firstName) return firstName < other.firstName;
    return middleName < other.middleName;
}

bool Student::operator>(const Student& other) const {
    return other < *this;
}

bool Student::operator<=(const Student& other) const {
    return !(other < *this); // *this <= other если не (other < *this)
}

bool Student::operator>=(const Student& other) const {
    return !(*this < other); // *this >= other если не (*this < other)
}

bool Student::operator==(const Student& other) const {
    return course == other.course &&
        group == other.group &&
        lastName == other.lastName &&
        firstName == other.firstName &&
        middleName == other.middleName;
}

bool Student::operator!=(const Student& other) const {
    return !(*this == other);
}

// Оператор вывода
std::ostream& operator<<(std::ostream& os, const Student& student) {
    os << student.getFullName() << " (курс: " << student.course
        << ", группа: " << student.group
        << ", средний: " << std::fixed << std::setprecision(2) << student.getAverage() << ")";
    return os;
}

// Функции
std::vector<Student> generateRandomStudents(int count) {
    std::vector<std::string> lastNames = { "Ivanov", "Petrov", "Sidorov", "Smirnov", "Kuznetsov" };
    std::vector<std::string> firstNames = { "Ivan", "Petr", "Aleksey", "Dmitriy", "Sergey" };
    std::vector<std::string> middleNames = { "Ivanovich", "Petrovich", "Alekseevich", "Dmitrievich", "Sergeevich" };

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> courseDis(1, 4);
    std::uniform_int_distribution<> groupDis(101, 110);
    std::uniform_int_distribution<> nameDis(0, 4);
    std::uniform_int_distribution<> markDis(3, 5);

    std::vector<Student> students;
    for (int i = 0; i < count; i++) {
        Student student(
            courseDis(gen),
            groupDis(gen),
            lastNames[nameDis(gen)],
            firstNames[nameDis(gen)],
            middleNames[nameDis(gen)],
            { markDis(gen), markDis(gen), markDis(gen) }
        );
        students.push_back(student);
    }
    return students;
}

std::vector<Student> readStudentsFromFile(const std::string& filename) {
    std::vector<Student> students;
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла: " << filename << std::endl;
        return students;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> tokens;

        while (std::getline(ss, token, ',')) {
            tokens.push_back(token);
        }

        if (tokens.size() >= 8) {
            Student student;
            student.course = std::stoi(tokens[0]);
            student.group = std::stoi(tokens[1]);
            student.lastName = tokens[2];
            student.firstName = tokens[3];
            student.middleName = tokens[4];

            std::vector<int> marks;
            for (size_t i = 5; i < tokens.size(); i++) {
                marks.push_back(std::stoi(tokens[i]));
            }
            student.marks = marks;

            students.push_back(student);
        }
    }

    file.close();
    return students;
}

void printStudents(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "Список студентов пуст." << std::endl;
        return;
    }

    std::cout << "\n=== СПИСОК СТУДЕНТОВ ===" << std::endl;
    std::cout << std::left << std::setw(5) << "№"
        << std::setw(25) << "ФИО"
        << std::setw(8) << "Курс"
        << std::setw(8) << "Группа"
        << std::setw(15) << "Оценки"
        << std::setw(10) << "Средний" << std::endl;
    std::cout << std::string(71, '-') << std::endl;

    int counter = 1;
    for (const auto& student : students) {
        std::string marksStr;
        for (size_t i = 0; i < student.marks.size(); i++) {
            marksStr += std::to_string(student.marks[i]);
            if (i < student.marks.size() - 1) marksStr += ", ";
        }

        std::cout << std::left << std::setw(5) << counter++
            << std::setw(25) << student.getFullName()
            << std::setw(8) << student.course
            << std::setw(8) << student.group
            << std::setw(15) << marksStr
            << std::setw(10) << std::fixed << std::setprecision(2) << student.getAverage() << std::endl;
    }
}