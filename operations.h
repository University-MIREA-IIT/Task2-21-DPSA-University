#ifndef TASK2_21_DPSA_UNIVERSITY_OPERATIONS_H
#define TASK2_21_DPSA_UNIVERSITY_OPERATIONS_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

using namespace std;

void displayFileContents(const string &filename);
void appendToFile(const string &filename, int number);
int readNumberFromFile(const string &filename, int position);
int countNumbersInFile(const string &filename);
void splitFile(const string &filename, const string &outFilename1, const string &outFilename2);

#endif //TASK2_21_DPSA_UNIVERSITY_OPERATIONS_H
