#include <iostream>
#include <vector>
#include <string>
using namespace std;

//Everything about a single subject
// Basically a kind of a new data type defined by me 
struct Subject {
    string name;
    int gpa;
    int credits;
};

int main() {
    // PAST ACADEMIC RECORD 
    double pastCgpa;
    int pastCredits;

    cout << "=== GLOBAL CGPA FORECASTER ===" << endl;
    cout << "Enter your current CGPA (before this semester): ";
    cin >> pastCgpa;
    cout << "Enter total credits completed in past semesters: ";
    cin >> pastCredits;

    // Calculate how many total points I accumulated in the past
    double pastTotalPoints = pastCgpa * pastCredits;

    // --- MY EXISTING SEMESTER INPUT LOOP ---
    vector<Subject> semester;
    int numSubjects;
    cout << "\nHow many subjects did you have this current semester? ";
    cin >> numSubjects;

    for (int i = 0; i < numSubjects; i++) {
        Subject tempSubject;
        cout << "\n--- Subject #" << i + 1 << " ---" << endl;
        cout << "Enter Subject Code: ";
        cin >> tempSubject.name;
        cout << "Enter your GPA: ";
        cin >> tempSubject.gpa;
        cout << "Enter Subject Credits: ";
        cin >> tempSubject.credits;
        semester.push_back(tempSubject);
    }

    // --- MY EXISTING MATH PROCESSING LOOP ---
    int currentSemesterPoints = 0;
    int currentSemesterCredits = 0;

    for (int i = 0; i < semester.size(); i++) {
        int pointsForThisSubject = semester[i].gpa * semester[i].credits;
        currentSemesterPoints += pointsForThisSubject;
        currentSemesterCredits += semester[i].credits;
    }
    
    // ---  FINAL DISPLAY OF CGPA ---
    cout << "\n===============================" << endl;
    if (currentSemesterCredits > 0) {
        // Calculate this semester's SGPA
        double sgpa = double(currentSemesterPoints) / currentSemesterCredits;
        cout << "THIS SEMESTER SGPA: " << sgpa << endl;

        // COMBINED GLOBAL MATH:
        int globalTotalCredits = pastCredits + currentSemesterCredits;
        double globalTotalPoints = pastTotalPoints + currentSemesterPoints;
        
        // Calculate the brand new cumulative CGPA
        double newCgpa = globalTotalPoints / globalTotalCredits;

        cout << "TOTAL UNIVERSITY CREDITS: " << globalTotalCredits << endl;
        cout << "YOUR NEW UPDATED CGPA IS: " << newCgpa << endl;
    } else {
        cout << "No credits entered." << endl;
    }
    cout << "===============================" << endl;

    return 0;
}