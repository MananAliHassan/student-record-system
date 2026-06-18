#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

// ============================================
// Student Record Management System
// Author: Manan Ali Hassan
// Language: C++
// Concepts: OOP, File Handling, Vectors
// ============================================

class Student {
private:
    int rollNo;
    string name;
    string department;
    float cgpa;

public:
    // Constructor
    Student(int r, string n, string d, float c) {
        rollNo = r;
        name = n;
        department = d;
        cgpa = c;
    }

    // Default Constructor
    Student() {
        rollNo = 0;
        name = "";
        department = "";
        cgpa = 0.0;
    }

    // Setters
    void setRollNo(int r) { rollNo = r; }
    void setName(string n) { name = n; }
    void setDepartment(string d) { department = d; }
    void setCGPA(float c) { cgpa = c; }

    // Getters
    int getRollNo() { return rollNo; }
    string getName() { return name; }
    string getDepartment() { return department; }
    float getCGPA() { return cgpa; }

    // Display student info
    void display() {
        cout << left;
        cout << "| " << setw(8) << rollNo
             << "| " << setw(20) << name
             << "| " << setw(15) << department
             << "| " << setw(6) << fixed << setprecision(2) << cgpa << " |" << endl;
    }
};

class RecordSystem {
private:
    vector<Student> students;

    void printHeader() {
        cout << "\n+--------+--------------------+-----------------+--------+" << endl;
        cout << "| Roll # | Name               | Department      | CGPA   |" << endl;
        cout << "+--------+--------------------+-----------------+--------+" << endl;
    }

    void printFooter() {
        cout << "+--------+--------------------+-----------------+--------+" << endl;
    }

public:
    // Add a new student
    void addStudent() {
        int roll;
        string name, dept;
        float cgpa;

        cout << "\n--- Add New Student ---" << endl;
        cout << "Enter Roll Number: ";
        cin >> roll;
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Department: ";
        getline(cin, dept);
        cout << "Enter CGPA (0.0 - 4.0): ";
        cin >> cgpa;

        if (cgpa < 0.0 || cgpa > 4.0) {
            cout << "Invalid CGPA! Must be between 0.0 and 4.0" << endl;
            return;
        }

        Student s(roll, name, dept, cgpa);
        students.push_back(s);
        cout << "\nStudent added successfully!" << endl;
    }

    // Display all students
    void displayAll() {
        if (students.empty()) {
            cout << "\nNo students found in the system." << endl;
            return;
        }

        cout << "\n--- All Students ---";
        printHeader();
        for (int i = 0; i < students.size(); i++) {
            students[i].display();
        }
        printFooter();
        cout << "Total Students: " << students.size() << endl;
    }

    // Search student by roll number
    void searchStudent() {
        int roll;
        cout << "\nEnter Roll Number to search: ";
        cin >> roll;

        bool found = false;
        for (int i = 0; i < students.size(); i++) {
            if (students[i].getRollNo() == roll) {
                cout << "\nStudent Found!" << endl;
                printHeader();
                students[i].display();
                printFooter();
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "Student with Roll No " << roll << " not found!" << endl;
        }
    }

    // Delete student by roll number
    void deleteStudent() {
        int roll;
        cout << "\nEnter Roll Number to delete: ";
        cin >> roll;

        for (int i = 0; i < students.size(); i++) {
            if (students[i].getRollNo() == roll) {
                students.erase(students.begin() + i);
                cout << "Student deleted successfully!" << endl;
                return;
            }
        }
        cout << "Student not found!" << endl;
    }

    // Display top students (CGPA >= 3.5)
    void topStudents() {
        cout << "\n--- Top Students (CGPA >= 3.5) ---";
        bool found = false;
        printHeader();
        for (int i = 0; i < students.size(); i++) {
            if (students[i].getCGPA() >= 3.5) {
                students[i].display();
                found = true;
            }
        }
        printFooter();
        if (!found) cout << "No students with CGPA >= 3.5 found." << endl;
    }

    // Save to file
    void saveToFile() {
        ofstream file("students.txt");
        if (!file) {
            cout << "Error opening file!" << endl;
            return;
        }
        for (int i = 0; i < students.size(); i++) {
            file << students[i].getRollNo() << ","
                 << students[i].getName() << ","
                 << students[i].getDepartment() << ","
                 << students[i].getCGPA() << "\n";
        }
        file.close();
        cout << "Records saved to students.txt" << endl;
    }

    // Total students count
    int totalStudents() {
        return students.size();
    }
};

// Main menu
void showMenu() {
    cout << "\n========================================" << endl;
    cout << "    STUDENT RECORD MANAGEMENT SYSTEM    " << endl;
    cout << "         Developed by: Manan Ali Hassan " << endl;
    cout << "========================================" << endl;
    cout << "  1. Add Student" << endl;
    cout << "  2. Display All Students" << endl;
    cout << "  3. Search Student" << endl;
    cout << "  4. Delete Student" << endl;
    cout << "  5. View Top Students (CGPA >= 3.5)" << endl;
    cout << "  6. Save Records to File" << endl;
    cout << "  0. Exit" << endl;
    cout << "========================================" << endl;
    cout << "Enter your choice: ";
}

int main() {
    RecordSystem system;
    int choice;

    do {
        showMenu();
        cin >> choice;

        switch (choice) {
            case 1: system.addStudent(); break;
            case 2: system.displayAll(); break;
            case 3: system.searchStudent(); break;
            case 4: system.deleteStudent(); break;
            case 5: system.topStudents(); break;
            case 6: system.saveToFile(); break;
            case 0: cout << "\nExiting... Goodbye!" << endl; break;
            default: cout << "\nInvalid choice! Try again." << endl;
        }

    } while (choice != 0);

    return 0;
}
