
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include <cmath>
#include <stdexcept>

using namespace std;

// Input validation functions

int getInt(string message, int min, int max) {
    int value;
    string input;

    while (true) {
        cout << message;
        getline(cin, input);

        stringstream ss(input);

        if (ss >> value && (ss >> ws).eof()
            && value >= min && value <= max) {
            return value;
        }

        cout << "Invalid input. Please try again.\n";
    }
}

double getGradePoint() {
    double grade;
    string input;

    while (true) {
        cout << "Enter grade point (0-10): ";
        getline(cin, input);

        stringstream ss(input);

        if (ss >> grade && (ss >> ws).eof()
            && isfinite(grade)
            && grade >= 0 && grade <= 10) {
            return grade;
        }

        cout << "Grade point must be between 0 and 10.\n";
    }
}

string getSubjectName() {
    string name;

    while (true) {
        cout << "Enter subject name: ";
        getline(cin, name);

        if (name.find_first_not_of(" \t") != string::npos) {
            return name;
        }

        cout << "Subject name cannot be empty.\n";
    }
}

// Class 1: Course

class Course {
private:
    string name;
    double gradePoint;
    int credits;

public:
    Course(string n, double gp, int c) {
        if (n.find_first_not_of(" \t") == string::npos ||
            !isfinite(gp) || gp < 0 || gp > 10 || c <= 0) {
            throw invalid_argument("Invalid course details.");
        }

        name = n;
        gradePoint = gp;
        credits = c;
    }

    string getName() const {
        return name;
    }

    double getGradePoint() const {
        return gradePoint;
    }

    int getCredits() const {
        return credits;
    }
};

// Class 2: Semester

class Semester {
private:
    vector<Course> courses;

public:
    void addCourse(const Course& course) {
        courses.push_back(course);
    }

    int getTotalCredits() const {
        int total = 0;

        for (const Course& course : courses) {
            total += course.getCredits();
        }

        return total;
    }

    double getTotalGradePoints() const {
        double total = 0;

        for (const Course& course : courses) {
            total += course.getGradePoint()
                     * course.getCredits();
        }

        return total;
    }

    double calculateSGPA() const {
        int credits = getTotalCredits();

        if (credits == 0) {
            return 0;
        }

        return getTotalGradePoints() / credits;
    }

    void displaySemester(int number) const {
        cout << fixed << setprecision(2);
        cout << "\nSemester " << number << "\n";

        cout << left << setw(22) << "Subject"
             << setw(15) << "Grade Point"
             << setw(10) << "Credits" << "\n";

        cout << string(47, '-') << "\n";

        for (const Course& course : courses) {
            cout << left << setw(22) << course.getName()
                 << setw(15) << course.getGradePoint()
                 << setw(10) << course.getCredits()
                 << "\n";
        }

        cout << "\nTotal Credits: " << getTotalCredits();
        cout << "\nSGPA: " << fixed << setprecision(2)
             << calculateSGPA() << "\n";
    }
};

// Class 3: CGPACalculator

class CGPACalculator {
private:
    vector<Semester> semesters;

public:
    void addSemester(const Semester& semester) {
        semesters.push_back(semester);
    }

    double calculateCGPA() const {
        int totalCredits = 0;
        double totalGradePoints = 0;

        for (const Semester& semester : semesters) {
            totalCredits += semester.getTotalCredits();

            totalGradePoints +=
                semester.getTotalGradePoints();
        }

        if (totalCredits == 0) {
            return 0;
        }

        return totalGradePoints / totalCredits;
    }

    void displayReport() const {
        cout << "\n========== ACADEMIC REPORT ==========\n";

        for (size_t i = 0; i < semesters.size(); i++) {
            semesters[i].displaySemester(
                static_cast<int>(i + 1)
            );
        }

        cout << "\n=====================================\n";
        cout << "Total Semesters: " << semesters.size();
        cout << "\nOverall CGPA: "
             << fixed << setprecision(2)
             << calculateCGPA();
        cout << "\n=====================================\n";
    }
};

// Main function

int main() {
    CGPACalculator calculator;

    cout << "\n=====================================\n";
    cout << "          CGPA CALCULATOR\n";
    cout << "=====================================\n";

    cout << "Grade point scale: 0 to 10\n";

    int totalSemesters = getInt(
        "\nEnter number of semesters: ", 1, 100
    );

    for (int i = 0; i < totalSemesters; i++) {
        Semester semester;

        cout << "\n--- Semester " << i + 1 << " ---\n";

        int totalCourses = getInt(
            "Enter number of subjects: ", 1, 100
        );

        for (int j = 0; j < totalCourses; j++) {
            cout << "\nSubject " << j + 1 << "\n";

            string name = getSubjectName();
            double grade = getGradePoint();

            int credits = getInt(
                "Enter credit hours: ", 1, 100
            );

            Course course(name, grade, credits);
            semester.addCourse(course);

            cout << "Subject added successfully!\n";
        }

        calculator.addSemester(semester);
        cout << "\nSemester recorded successfully!\n";
    }

    calculator.displayReport();

    cout << "\nThank you for using CGPA Calculator!\n";

    return 0;
}
