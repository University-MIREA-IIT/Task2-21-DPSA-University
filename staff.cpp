#include "staff.h"

bool fileExists(const string& filename) {
    ifstream file(filename);
    return file.good();
}

void textToBinary(const string& textFile, const string& binaryFile) {
    ifstream inFile(textFile);
    ofstream outFile(binaryFile, ios::binary);

    if (!inFile || !outFile) {
        cerr << "Error open file." << endl;
        return;
    }

    Employee employee {};
    while (inFile >> employee.personnel_number >> employee.position >> employee.salary >> employee.number_of_children) {
        outFile.write(reinterpret_cast<char*>(&employee), sizeof(Employee));
    }

    inFile.close();
    outFile.close();
}

void displayAllRecords(const string& binaryFile) {
    ifstream inFile(binaryFile, ios::binary);

    if (!inFile) {
        cerr << "Error open file." << endl;
        return;
    }

    Employee employee {};
    cout << left << setw(15) << "Number"
              << setw(30) << "Position"
              << setw(15) << "Salary"
              << setw(15) << "Childrens" << endl;

    while (inFile.read(reinterpret_cast<char*>(&employee), sizeof(Employee))) {
        cout << left << setw(15) << employee.personnel_number
                  << setw(30) << employee.position
                  << setw(15) << employee.salary
                  << setw(15) << employee.number_of_children << endl;
    }

    inFile.close();
}

void doubleSalaryByPosition(const string& binaryFile, const string& positionToIncrease) {
    fstream file(binaryFile, ios::binary | ios::in | ios::out);

    if (!file) {
        cerr << "Error open file." << endl;
        return;
    }

    Employee employee {};
    while (file.read(reinterpret_cast<char*>(&employee), sizeof(Employee))) {
        if (string(employee.position) == positionToIncrease) {
            employee.salary *= 2;
            file.seekp(-static_cast<int>(sizeof(Employee)), ios::cur);
            file.write(reinterpret_cast<char*>(&employee), sizeof(Employee));
            file.flush();
        }
    }

    file.close();
}

void deleteByPersonnelNumber(const string& binaryFile, int personnelNumberToDelete) {
    fstream file(binaryFile, ios::binary | ios::in | ios::out);

    if (!file) {
        cerr << "Error open file." << endl;
        return;
    }

    int pos = 0;
    bool founded = false;
    Employee employee {};
    while (file.read(reinterpret_cast<char*>(&employee), sizeof(Employee))) {
        if (employee.personnel_number == personnelNumberToDelete) {
            pos = static_cast<int>(file.tellg()) - static_cast<int>(sizeof(Employee));;
            founded = true;
            break;
        }
    }

    if (founded) {
        Employee nextEmployee;
        int sizeToMove = sizeof(Employee);

        pos += sizeToMove;

        file.seekp(pos);

        while (file.read(reinterpret_cast<char*>(&nextEmployee), sizeof(Employee))) {
            file.seekp(pos - sizeToMove);
            file.write(reinterpret_cast<char *>(&nextEmployee), sizeof(Employee));
            pos += sizeToMove;
            file.seekp(pos);
        }

        file.close();

        truncate(binaryFile.c_str(), pos - sizeToMove);
    } else {
        cerr << "Employee with personnel number " << personnelNumberToDelete << " not found." << endl;
    }

    file.close();
}