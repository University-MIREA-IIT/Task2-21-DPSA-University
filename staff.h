#ifndef TASK2_21_DPSA_UNIVERSITY_STAFF_H
#define TASK2_21_DPSA_UNIVERSITY_STAFF_H

#include <iostream>
#include <fstream>
#include <cstring>
#include <vector>
#include <iomanip>
#include <unistd.h>

using namespace std;

struct Employee {
    int personnel_number;
    char position[30];
    double salary;
    int number_of_children;
};

bool fileExists(const string& filename);
void textToBinary(const string& textFile, const string& binaryFile);
void displayAllRecords(const string& binaryFile);
void doubleSalaryByPosition(const string& binaryFile, const string& positionToIncrease);
void deleteByPersonnelNumber(const string& binaryFile, int personnelNumberToDelete);


#endif //TASK2_21_DPSA_UNIVERSITY_STAFF_H
