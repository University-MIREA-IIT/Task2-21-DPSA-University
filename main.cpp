#include <iostream>

#include "operations.h"
#include "staff.h"

void FirstTask() {
    string filename;
    cout << "Enter the file name: ";
    cin >> filename;

    int choice;
    do {
        cout << endl << "Menu:" << endl;
        cout << "1. Output of the file contents" << endl;
        cout << "2. Adding a new entry" << endl;
        cout << "3. Reading a number by ordinal number" << endl;
        cout << "4. Counting numbers in a file" << endl;
        cout << "5. Splitting a file" << endl;
        cout << "0. Exit" << endl;
        cout << "Select an action: ";
        cin >> choice;

        switch (choice) {
            case 1:
                displayFileContents(filename);
                break;
            case 2: {
                int number;
                cout << "Enter the number to add: ";
                cin >> number;
                appendToFile(filename, number);
                break;
            }
            case 3: {
                int position;
                cout << "Enter the serial number: ";
                cin >> position;
                int result = readNumberFromFile(filename, position);
                if (result != -1) {
                    cout << "The number on the position " << position << ": " << result << endl;
                }
                break;
            }
            case 4: {
                int count = countNumbersInFile(filename);
                if (count != -1) {
                    cout << "The number of numbers in the file: " << count << endl;
                }
                break;
            }
            case 5: {
                string destFilename1, destFilename2;
                cout << "Enter the name of the 1 output file: ";
                cin >> destFilename1;
                cout << "Enter the name of the 2 output file: ";
                cin >> destFilename2;
                splitFile(filename, destFilename1, destFilename2);
                cout << "The file is divided into " << destFilename1 << " and " << destFilename2 << endl;
                break;
            }
            case 0:
                cout << "Exit the program." << endl;
                break;
            default:
                cout << "Wrong choice. Try again." << endl;
        }
    } while (choice != 0);
}

void SecondTask() {
    string binaryFile = "employees.dat";
    string textFile = "employees.txt";

    if (fileExists(textFile)) {
        textToBinary(textFile, binaryFile);
    } else {
        cerr << "The text file with the employees was not found." << endl;
    }

    cout << "Records before changes:" << endl;
    displayAllRecords(binaryFile);

//    doubleSalaryByPosition(binaryFile, "Engineer");
//
//    cout << endl << "Entries after salary increase:" << endl;
//    displayAllRecords(binaryFile);

    deleteByPersonnelNumber(binaryFile, 12345);

    cout << endl << "Records after deleting an employee:" << endl;
    displayAllRecords(binaryFile);
}

int main() {
    // FirstTask();
    SecondTask();

    return 0;
}
