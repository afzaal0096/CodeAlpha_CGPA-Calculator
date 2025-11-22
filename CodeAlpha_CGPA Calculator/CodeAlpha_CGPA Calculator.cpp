#include <iostream>
#include <string>   // Used for text inputs
#include <fstream>  // Used for file saving
#include <vector>   // Used to store lists of grades and credits

using namespace std;

int main() {
    // --- 1. DECLARE VARIABLES ---
    string studentName, degreeName;
    int numberOfCourses;

    // Lists to store data for each course to show later
    vector<double> allGrades;
    vector<double> allCredits;

    double grade, creditHours;
    double totalCreditHours = 0.0;
    double totalGradePoints = 0.0;

    // --- 2. GET STUDENT INFO ---
    cout << "======================================" << endl;
    cout << "      GPA CALCULATOR & SAVER" << endl;
    cout << "======================================" << endl;

    cout << "Enter Student Name: ";
    getline(cin, studentName);

    cout << "Enter Degree Name (e.g., BSCS): ";
    getline(cin, degreeName);

    cout << "\nHow many courses did you take this semester? ";
    cin >> numberOfCourses;

    // --- 3. LOOP FOR EACH COURSE ---
    for (int i = 1; i <= numberOfCourses; i++) {
        cout << "\n--- Enter Details for Course " << i << " ---" << endl;

        cout << "Enter Grade Points (e.g., 3.5, 4.0): ";
        cin >> grade;

        cout << "Enter Credit Hours (e.g., 3, 4): ";
        cin >> creditHours;

        // Add these values to our lists so we can display them later
        allGrades.push_back(grade);
        allCredits.push_back(creditHours);

        // Calculate totals right now
        totalCreditHours = totalCreditHours + creditHours;
        totalGradePoints = totalGradePoints + (grade * creditHours);
    }

    // --- 4. CALCULATE FINAL RESULT ---
    if (totalCreditHours > 0) {
        double cgpa = totalGradePoints / totalCreditHours;

        // --- A. DISPLAY ON SCREEN ---
        cout << "\n\n######################################" << endl;
        cout << "           OFFICIAL RESULT" << endl;
        cout << "######################################" << endl;
        cout << "Student Name: " << studentName << endl;
        cout << "Degree:       " << degreeName << endl;

        cout << "\n--- DETAILED SUBJECT LIST ---" << endl;
        // This loop prints the list we saved earlier
        for (int i = 0; i < numberOfCourses; i++) {
            cout << "Course " << (i + 1) << ":  Grade: " << allGrades[i]
                << "  |  Credit Hours: " << allCredits[i] << endl;
        }

        cout << "\n-----------------------------" << endl;
        cout << "Total Credits: " << totalCreditHours << endl;
        cout << "Final CGPA:    " << cgpa << endl;
        cout << "######################################" << endl;

        // --- B. SAVE TO FILE (Result.txt) ---
        ofstream saveFile("Result.txt");

        if (saveFile.is_open()) {
            saveFile << "--- TRANSCRIPT RECORD ---" << endl;
            saveFile << "Student Name: " << studentName << endl;
            saveFile << "Degree:       " << degreeName << endl;

            saveFile << "\n--- DETAILED SUBJECT LIST ---" << endl;
            // Saving the detailed list to file as well
            for (int i = 0; i < numberOfCourses; i++) {
                saveFile << "Course " << (i + 1) << ":  Grade: " << allGrades[i]
                    << "  |  Credit Hours: " << allCredits[i] << endl;
            }

            saveFile << "\n-----------------------------" << endl;
            saveFile << "Total Credits: " << totalCreditHours << endl;
            saveFile << "Final CGPA:    " << cgpa << endl;
            saveFile << "-------------------------" << endl;

            saveFile.close();
            cout << "\n[SUCCESS] Detailed result saved to 'Result.txt'." << endl;
        }
        else {
            cout << "\n[ERROR] Could not save the file." << endl;
        }
    }
    else {
        cout << "Error: Total credit hours cannot be zero." << endl;
    }

    return 0;
}