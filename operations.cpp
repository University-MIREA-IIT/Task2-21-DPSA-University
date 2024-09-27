#include "operations.h"

void displayFileContents(const string &filename) {
    ifstream inFile(filename);
    if (!inFile.is_open()) {
        cerr << "Error open file: " << filename << endl;
        return;
    }

    string line;
    while (getline(inFile, line)) {
        cout << line << endl;
    }
    inFile.close();
}

void appendToFile(const string &filename, int number) {
    ofstream outFile(filename, ios::app);
    if (!outFile.is_open()) {
        cerr << "Error open file: " << filename << endl;
        return;
    }

    outFile << " " << number << " ";
    outFile.close();
}

int readNumberFromFile(const string &filename, int position) {
    ifstream inFile(filename);
    if (!inFile.is_open()) {
        cerr << "Error open file: " << filename << endl;
        return -1;
    }

    vector<int> numbers;
    int number;
    while (inFile >> number) {
        numbers.push_back(number);
    }
    inFile.close();

    if (position < 0 || position >= numbers.size()) {
        cerr << "Incorrect ordinal number: " << position << endl;
        return -1;
    }

    return numbers[position];
}

int countNumbersInFile(const string &filename) {
    ifstream inFile(filename);
    if (!inFile.is_open()) {
        cerr << "Error open file: " << filename << endl;
        return -1;
    }

    int count = 0;
    int number;
    while (inFile >> number) {
        count++;
    }
    inFile.close();

    return count;
}

void splitFile(const string &sourceFilename, const string &destFilename1, const string &destFilename2) {
    ifstream inFile(sourceFilename);
    if (!inFile.is_open()) {
        cerr << "Error open file: " << sourceFilename << endl;
        return;
    }

    vector<int> numbers;
    int number;
    while (inFile >> number) {
        numbers.push_back(number);
    }
    inFile.close();

    size_t mid = numbers.size() / 2;

    ofstream outFile1(destFilename1);
    ofstream outFile2(destFilename2);

    if (!outFile1.is_open() || !outFile2.is_open()) {
        cerr << "Error open output files." << endl;
        return;
    }

    outFile1 << numbers.size() / 2 << " ";
    for (size_t i = 0; i < mid; i++) {
        outFile1 << numbers[i] << " ";
    }

    outFile2 << (numbers.size() - mid) << " ";
    for (size_t i = mid; i < numbers.size(); i++) {
        outFile2 << numbers[i] << " ";
    }

    outFile1.close();
    outFile2.close();
}