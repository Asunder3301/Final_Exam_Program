//Miguel Bautista
//CISP 1010-W01
//Final Exam Program
//9 December 2025
//Description: This program output a menu: option 1 prints the values read from the file onto the console, option 2 prints only the even numbers, option 3 prints the average of the values, and option 4 quits the program and writes the sorted array onto and output file.
#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

void print(const int arr[], int size);
void sortArray(int arr[], int size);
void evenNumbers(const int arr[], int size);
double calculateAverage(const int arr[], int size);
void writeSortedArrayToFile(const int arr[], int size);

const int MAX_SIZE = 30;

int main() {
    int values[MAX_SIZE];
    int size = 0;

    ifstream inputFile("Values.txt");

    if (inputFile.is_open()) {
        while (size < MAX_SIZE && inputFile >> values[size]) {
            size++;
        }

        inputFile.close();
    }
    else {
        cout << "File not found" << endl;
        return 1;
    }

    sortArray(values, size);

    int choice;
    do {
        cout << "Menu: " << endl;
        cout << "1. Print Values" << endl;
        cout << "2. Print Only Even Numbers" << endl;
        cout << "3. Print Average" << endl;
        cout << "4. Quit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            print(values, size);
            break;
        case 2:
            evenNumbers(values, size);
            break;
        case 3: {
            double average = calculateAverage(values, size);
            cout << "The average of the numbers is " << fixed << setprecision(2) << average << endl;
            break;
        }
        case 4:
            writeSortedArrayToFile(values, size);
            cout << "Exiting program" << endl;
            break;
        default:
            cout << "Invalid Choice" << endl;
        }
    } while (choice != 4);

    return 0;
}

void print(const int arr[], int size) {
    cout << "Array values: ";
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

void sortArray(int arr[], int size) {
    for (int a = 0; a < size - 1; a++) {
        for (int b = 0; b < size - a - 1; b++) {
            if (arr[b] > arr[b + 1]) {
                int temp = arr[b];
                arr[b] = arr[b + 1];
                arr[b + 1] = temp;
            }
        }
    }
}

void evenNumbers(const int arr[], int size) {
    cout << "Even numbers: ";
    for (int i = 0; i < size; ++i) {
        if (arr[i] % 2 == 0) {
            cout << arr[i] << " ";
        }
    }
}

double calculateAverage(const int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; ++i) {
        sum += arr[i];
    }
    return (sum) / size;
}

void writeSortedArrayToFile(const int arr[], int size) {
    ofstream outputFile("SortedArray.txt");
    if (outputFile.is_open()) {
        for (int i = 0; i < size; ++i) {
            outputFile << arr[i] << endl;
        }
        outputFile.close();
    }
    else {
        cout << "Error" << endl;
    }
}