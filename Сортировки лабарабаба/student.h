#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <vector>

struct Student {
    int course;
    int group;
    std::string lastName;
    std::string firstName;
    std::string middleName;
    std::vector<int> marks;

    Student();
    Student(int crs, int grp, const std::string& ln,
        const std::string& fn, const std::string& mn,
        const std::vector<int>& mks);

    double getAverage() const;
    std::string getFullName() const;
    std::string toString() const;


    bool operator<(const Student & other) const;
    bool operator>(const Student& other) const;
    bool operator<=(const Student& other) const;
    bool operator>=(const Student& other) const;
    bool operator==(const Student& other) const;
    bool operator!=(const Student& other) const;

};

std::ostream& operator<<(std::ostream& os, const Student& student);
std::vector<Student> generateRandomStudents(int count);
std::vector<Student> readStudentsFromFile(const std::string& filename);
void printStudents(const std::vector<Student>& students);

#endif