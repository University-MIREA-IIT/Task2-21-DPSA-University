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

    outFile << " " << number;
    outFile.close();
}

int readNumberFromFile(const string &filename, int position) {
    ifstream inFile(filename);
    if (!inFile.is_open()) {
        cerr << "Error open file: " << filename << endl;
        return -1;
    }

    int currentPos = 0;
    string line;
    int number;

    while (getline(inFile, line)) {
        istringstream iss(line);

        while (iss >> number) {
            if (currentPos == position) {
                inFile.close();
                return number;
            }
            currentPos++;
        }
    }

    cerr << "Incorrect ordinal number: " << position << endl;
    inFile.close();
    return -1;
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

void splitFile(const string &filename, const string &outFilename1, const string &outFilename2) {
    ifstream inFile(filename);
    if (!inFile.is_open()) {
        cerr << "Error opening file: " << filename << endl;
        return;
    }

    int totalCount = countNumbersInFile(filename);
    int number;

    size_t mid = totalCount / 2;

    ofstream outFile1(outFilename1);
    ofstream outFile2(outFilename2);

    if (!outFile1.is_open() || !outFile2.is_open()) {
        cerr << "Error opening output files." << endl;
        inFile.close();
        return;
    }

    int currentIndex = 0;
    while (inFile >> number) {
        if (currentIndex < mid) {
            outFile1 << number << " ";
        } else {
            outFile2 << number << " ";
        }
        currentIndex++;
    }

    inFile.close();
    outFile1.close();
    outFile2.close();
}