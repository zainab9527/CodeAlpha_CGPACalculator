/*
 * CGPA Calculator
 * CodeAlpha C++ Programming Internship - Task 1
 *
 * Collects courses for one or more semesters, computes each semester's
 * GPA, and then computes the overall CGPA across all semesters.
 *
 * Grade points use a standard 4.0 scale:
 *   A+/A = 4.0, A- = 3.7, B+ = 3.3, B = 3.0, B- = 2.7,
 *   C+ = 2.3, C = 2.0, C- = 1.7, D+ = 1.3, D = 1.0, F = 0.0
 */

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>
#include <cctype>

using namespace std;

// ---------- Data structures ----------

struct Course {
    string name;
    string grade;
    double creditHours;
    double gradePoint;
    double qualityPoints; // gradePoint * creditHours
};

struct Semester {
    int number;
    vector<Course> courses;
    double totalCredits = 0.0;
    double totalQualityPoints = 0.0;
    double gpa = 0.0;
};

// ---------- Grade conversion ----------

// Converts a letter grade to a grade point on a 4.0 scale.
// Returns -1.0 if the grade is not recognized.
double gradeToPoint(string grade) {
    for (char &c : grade) c = toupper(c);
    if (grade == "A+" || grade == "A") return 4.0;
    if (grade == "A-")                 return 3.7;
    if (grade == "B+")                 return 3.3;
    if (grade == "B")                  return 3.0;
    if (grade == "B-")                 return 2.7;
    if (grade == "C+")                 return 2.3;
    if (grade == "C")                  return 2.0;
    if (grade == "C-")                 return 1.7;
    if (grade == "D+")                 return 1.3;
    if (grade == "D")                  return 1.0;
    if (grade == "F")                  return 0.0;
    return -1.0;
}

// ---------- Input helpers (with validation) ----------

double readPositiveDouble(const string &prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value > 0) break;
        cout << "  Please enter a positive number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return value;
}

int readPositiveInt(const string &prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value > 0) break;
        cout << "  Please enter a positive whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return value;
}

string readValidGrade(const string &prompt) {
    string grade;
    while (true) {
        cout << prompt;
        cin >> grade;
        if (gradeToPoint(grade) >= 0) break;
        cout << "  Unrecognized grade. Valid grades: A+ A A- B+ B B- C+ C C- D+ D F\n";
    }
    for (char &c : grade) c = toupper(c);
    return grade;
}

// ---------- Core logic ----------

Semester collectSemester(int semesterNumber) {
    Semester sem;
    sem.number = semesterNumber;

    cout << "\n--- Semester " << semesterNumber << " ---\n";
    int numCourses = readPositiveInt("Number of courses this semester: ");

    for (int i = 1; i <= numCourses; i++) {
        Course course;
        cout << "\nCourse " << i << ":\n";

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Course name (optional, press Enter to skip): ";
        getline(cin, course.name);
        if (course.name.empty()) course.name = "Course " + to_string(i);

        course.grade = readValidGrade("  Grade (A+ A A- B+ B B- C+ C C- D+ D F): ");
        course.creditHours = readPositiveDouble("  Credit hours: ");
        course.gradePoint = gradeToPoint(course.grade);
        course.qualityPoints = course.gradePoint * course.creditHours;

        sem.courses.push_back(course);
        sem.totalCredits += course.creditHours;
        sem.totalQualityPoints += course.qualityPoints;
    }

    sem.gpa = (sem.totalCredits > 0) ? (sem.totalQualityPoints / sem.totalCredits) : 0.0;
    return sem;
}

void printSemesterReport(const Semester &sem) {
    cout << fixed << setprecision(2);
    cout << "\n=== Semester " << sem.number << " Report ===\n";
    cout << left << setw(20) << "Course" << setw(8) << "Grade"
         << setw(10) << "Credits" << setw(12) << "Points" << "\n";
    cout << string(50, '-') << "\n";
    for (const auto &c : sem.courses) {
        cout << left << setw(20) << c.name << setw(8) << c.grade
             << setw(10) << c.creditHours << setw(12) << c.qualityPoints << "\n";
    }
    cout << string(50, '-') << "\n";
    cout << "Total Credit Hours:   " << sem.totalCredits << "\n";
    cout << "Total Quality Points: " << sem.totalQualityPoints << "\n";
    cout << "Semester GPA:         " << sem.gpa << "\n";
}

int main() {
    cout << "============================================\n";
    cout << "            CGPA CALCULATOR\n";
    cout << "============================================\n";
    cout << "Enter grades as letters (A+, A, A-, B+, ... F).\n";

    int numSemesters = readPositiveInt("\nHow many semesters do you want to enter? ");

    vector<Semester> semesters;
    double cumulativeCredits = 0.0;
    double cumulativeQualityPoints = 0.0;

    for (int s = 1; s <= numSemesters; s++) {
        Semester sem = collectSemester(s);
        semesters.push_back(sem);
        printSemesterReport(sem);

        cumulativeCredits += sem.totalCredits;
        cumulativeQualityPoints += sem.totalQualityPoints;
    }

    double cgpa = (cumulativeCredits > 0) ? (cumulativeQualityPoints / cumulativeCredits) : 0.0;

    cout << fixed << setprecision(2);
    cout << "\n============================================\n";
    cout << "               FINAL SUMMARY\n";
    cout << "============================================\n";
    for (const auto &sem : semesters) {
        cout << "Semester " << sem.number << " GPA: " << sem.gpa
             << "  (Credit Hours: " << sem.totalCredits << ")\n";
    }
    cout << "--------------------------------------------\n";
    cout << "Total Credit Hours (all semesters): " << cumulativeCredits << "\n";
    cout << "Overall CGPA: " << cgpa << "\n";
    cout << "============================================\n";

    return 0;
}
