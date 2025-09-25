// Grade Book.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

const int MAX_STUDENTS = 100; 
const int NUM_TESTS = 5;    

int  readData(const string& filename, string names[], double scores[][NUM_TESTS]);
void computeAverages(const double scores[][NUM_TESTS], int count, double avgs[]);
char letterFromAverage(double avg);
void printReport(const string names[], const double avgs[], int count);


int main() {

    string names[MAX_STUDENTS];
    double scores[MAX_STUDENTS][NUM_TESTS] = { 0.0 };
    double avgs[MAX_STUDENTS] = { 0.0 };

  
    const string infile = "grades.txt";  
    int studentCount = readData(infile, names, scores);

    if (studentCount == 0) {
        cerr << "No student records read. Check the input file.\n";
        return 1;
    }

    computeAverages(scores, studentCount, avgs);

    printReport(names, avgs, studentCount);

    return 0;
}

int readData(const string& filename, string names[], double scores[][NUM_TESTS]) {
    ifstream fin(filename);
    if (!fin) {
        cerr << "Error: could not open '" << filename << "'.\n";
        return 0;
    }

    int count = 0;
    while (count < MAX_STUDENTS) {
        string name;
        if (!(fin >> name)) break;  
        bool ok = true;
        for (int t = 0; t < NUM_TESTS; ++t) {
            if (!(fin >> scores[count][t])) {
                ok = false;
                break;
            }
        }
        if (!ok) break; 

        names[count] = name;
        ++count;
    }
    return count;
}

void computeAverages(const double scores[][NUM_TESTS], int count, double avgs[]) {
    for (int i = 0; i < count; ++i) {
        double sum = 0.0;
        for (int t = 0; t < NUM_TESTS; ++t) {
            sum += scores[i][t];
        }
        avgs[i] = sum / NUM_TESTS;
    }
}

char letterFromAverage(double avg) {
    if (avg >= 90.0) return 'A';
    if (avg >= 80.0) return 'B';
    if (avg >= 70.0) return 'C';
    if (avg >= 60.0) return 'D';
    return 'F';
}

void printReport(const string names[], const double avgs[], int count) {
    cout << fixed << setprecision(2);
    cout << left << setw(20) << "Student"
        << right << setw(12) << "Average"
        << setw(12) << "Letter" << "\n";
    cout << string(44, '-') << "\n";

    for (int i = 0; i < count; ++i) {
        cout << left << setw(20) << names[i]
            << right << setw(12) << avgs[i]
            << setw(12) << letterFromAverage(avgs[i]) << "\n";
    }
}