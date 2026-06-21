#include <iostream>
#include <vector>
#include <iomanip>
#include <string>

using namespace std;

// Class to represent a single Course
class Course {
private:
    string name;
    double grade;
    double credits;

public:
    // Constructor
    Course(string n, double g, double c) {
        name = n;
        grade = g;
        credits = c;
    }

    // Getter methods
    string getName() const { return name; }
    double getGrade() const { return grade; }
    double getCredits() const { return credits; }

    // Calculate grade points
    double getGradePoints() const { return grade * credits; }

    // Determine letter grade based on a standard 4.0 scale
    string getLetterGrade() const {
        if (grade >= 3.7) return "A";
        else if (grade >= 3.3) return "B";
        else if (grade >= 3.0) return "B+";
        else if (grade >= 2.7) return "C";
        else if (grade >= 2.3) return "C-";
        else if (grade >= 2.0) return "D";
        else if (grade >= 1.0) return "E";
        else return "F";
    }
};

// Class to manage multiple courses and calculate CGPA
class CGPACalculator {
private:
    vector<Course> courses;
    double totalCredits;
    double totalGradePoints;

public:
    CGPACalculator() {
        totalCredits = 0.0;
        totalGradePoints = 0.0;
    }

    void addCourse(string name, double grade, double credits) {
        Course newCourse(name, grade, credits);
        courses.push_back(newCourse);
        totalCredits += newCourse.getCredits();
        totalGradePoints += newCourse.getGradePoints();
    }

    void displayTranscript() const {
        cout << "\n======================================================\n";
        cout << "                 ACADEMIC TRANSCRIPT                  \n";
        cout << "======================================================\n";
        
        // Table Header
        cout << left << setw(20) << "Course Name" 
             << setw(10) << "Credits" 
             << setw(10) << "GPA" 
             << setw(10) << "Grade" << endl;
        cout << "------------------------------------------------------\n";
        
        // Table Rows
        for(size_t i = 0; i < courses.size(); ++i) {
            cout << left << setw(20) << courses[i].getName() 
                 << setw(10) << courses[i].getCredits() 
                 << setw(10) << fixed << setprecision(2) << courses[i].getGrade() 
                 << setw(10) << courses[i].getLetterGrade() << endl;
        }

        // Final Calculations
        if(totalCredits > 0) {
            double cgpa = totalGradePoints / totalCredits;
            cout << "------------------------------------------------------\n";
            cout << "Total Credits Taken: " << totalCredits << endl;
            cout << "Total Grade Points : " << totalGradePoints << endl;
            cout << "Final Overall CGPA : " << fixed << setprecision(2) << cgpa << endl;
            cout << "======================================================\n";
        } else {
            cout << "No valid data to generate transcript.\n";
        }
    }
};

int main() {
    CGPACalculator calculator;
    int numCourses;
    
    cout << "--- CGPA Calculator ---\n";
    
    do {
        cout << "Enter the number of courses taken: ";
        cin >> numCourses;
        if (numCourses <= 0) cout << "Please enter a positive number.\n";
    } while (numCourses <= 0);

    // Clear the input buffer before reading strings
    cin.ignore();

    for(int i = 0; i < numCourses; ++i) {
        string name;
        double grade, credits;
        
        cout << "\n--- Enter Details for Course " << i+1 << " ---\n";
        
        cout << "Course Name (e.g., Math): ";
        getline(cin, name);
        
        do {
            cout << "Enter grade (0.0 to 4.0): ";
            cin >> grade;
            if (grade < 0.0 || grade > 4.0) cout << "Invalid input! Grade must be between 0.0 and 4.0.\n";
        } while (grade < 0.0 || grade > 4.0);
        
        do {
            cout << "Enter credit hours: ";
            cin >> credits;
            if (credits <= 0) cout << "Invalid input! Credits must be greater than 0.\n";
        } while (credits <= 0);

        // Clear buffer again for the next loop's getline
        cin.ignore();

        calculator.addCourse(name, grade, credits);
    }

    // Output the formatted transcript
    calculator.displayTranscript();

    return 0;
}