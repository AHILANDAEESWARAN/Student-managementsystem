#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

class Student {
private:
    int rollNumber;
    string name;
    string course;
    double gpa;

public:
    Student(int roll = 0, string n = "", string c = "", double g = 0.0) {
        rollNumber = roll;
        name = n;
        course = c;
        gpa = g;
    }

    int getRollNumber() const { return rollNumber; }
    string getName() const { return name; }
    string getCourse() const { return course; }
    double getGPA() const { return gpa; }

    void setName(string n) { name = n; }
    void setCourse(string c) { course = c; }
    void setGPA(double g) { gpa = g; }

    void display() const {
        cout << "Roll Number: " << rollNumber << "\n";
        cout << "Name:        " << name << "\n";
        cout << "Course:      " << course << "\n";
        cout << "GPA:         " << gpa << "\n";
        cout << "-----------------------\n";
    }

    void writeToFile(ofstream &out) const {
        out << rollNumber << "\n" << name << "\n" << course << "\n" << gpa << "\n";
    }

    void readFromFile(ifstream &in) {
        in >> rollNumber;
        in.ignore();
        getline(in, name);
        getline(in, course);
        in >> gpa;
    }
};

class StudentManager {
private:
    string filename;

    bool studentExists(int roll) {
        ifstream in(filename);
        if (!in) return false;

        Student temp;
        while (in.peek() != EOF) {
            temp.readFromFile(in);
            if (temp.getRollNumber() == roll) {
                in.close();
                return true;
            }
            in.ignore();
        }
        in.close();
        return false;
    }

public:
    StudentManager(string dbFile) {
        filename = dbFile;
    }

    void addStudent(int roll, string name, string course, double gpa) {
        if (studentExists(roll)) {
            cout << "Error: Student with Roll Number " << roll << " already exists.\n";
            return;
        }

        Student newStudent(roll, name, course, gpa);
        ofstream out(filename, ios::app);
        if (!out) {
            cout << "Error saving record to file.\n";
            return;
        }
        newStudent.writeToFile(out);
        out.close();
        cout << "Student record added successfully!\n";
    }

    void displayAll() {
        ifstream in(filename);
        if (!in) {
            cout << "No student records found.\n";
            return;
        }

        Student temp;
        bool hasData = false;
        cout << "\n--- Student Directory ---\n";
        while (in.peek() != EOF) {
            temp.readFromFile(in);
            temp.display();
            hasData = true;
            in.ignore();
        }
        in.close();

        if (!hasData) {
            cout << "No records currently exist in the database.\n";
        }
    }

    void updateStudent(int roll) {
        ifstream in(filename);
        if (!in) {
            cout << "Error opening database.\n";
            return;
        }

        vector<Student> students;
        Student temp;
        bool found = false;

        while (in.peek() != EOF) {
            temp.readFromFile(in);
            if (temp.getRollNumber() == roll) {
                string newName, newCourse;
                double newGpa;
                cin.ignore();
                cout << "Enter New Name: "; getline(cin, newName);
                cout << "Enter New Course: "; getline(cin, newCourse);
                cout << "Enter New GPA: "; cin >> newGpa;
                
                temp.setName(newName);
                temp.setCourse(newCourse);
                temp.setGPA(newGpa);
                found = true;
            }
            students.push_back(temp);
            in.ignore();
        }
        in.close();

        if (!found) {
            cout << "Error: Student with Roll Number " << roll << " not found.\n";
            return;
        }

        ofstream out(filename, ios::trunc);
        for (const auto &s : students) {
            s.writeToFile(out);
        }
        out.close();
        cout << "Student record updated successfully!\n";
    }

    void deleteStudent(int roll) {
        ifstream in(filename);
        if (!in) {
            cout << "Error opening database.\n";
            return;
        }

        vector<Student> students;
        Student temp;
        bool found = false;

        while (in.peek() != EOF) {
            temp.readFromFile(in);
            if (temp.getRollNumber() == roll) {
                found = true;
            } else {
                students.push_back(temp);
            }
            in.ignore();
        }
        in.close();

        if (!found) {
            cout << "Error: Student with Roll Number " << roll << " not found.\n";
            return;
        }

        ofstream out(filename, ios::trunc);
        for (const auto &s : students) {
            s.writeToFile(out);
        }
        out.close();
        cout << "Student record deleted successfully!\n";
    }
};

int main() {
    StudentManager sm("student_records.txt");
    int choice;

    while (true) {
        cout << "\n===============================\n";
        cout << "   STUDENT MANAGEMENT SYSTEM   \n";
        cout << "===============================\n";
        cout << "1. Add Student Record\n";
        cout << "2. Display All Student Records\n";
        cout << "3. Update Student Record\n";
        cout << "4. Delete Student Record\n";
        cout << "5. Exit\n";
        cout << "Enter choice (1-5): ";
        cin >> choice;

        if (choice == 5) {
            cout << "Exiting management console. Goodbye!\n";
            break;
        }

        switch (choice) {
            case 1: {
                int roll;
                string name, course;
                double gpa;
                cout << "Enter Roll Number: "; cin >> roll;
                cin.ignore();
                cout << "Enter Student Name: "; getline(cin, name);
                cout << "Enter Course/Major: "; getline(cin, course);
                cout << "Enter Current GPA: "; cin >> gpa;
                sm.addStudent(roll, name, course, gpa);
                break;
            }
            case 2:
                sm.displayAll();
                break;
            case 3: {
                int roll;
                cout << "Enter Roll Number to update: "; cin >> roll;
                sm.updateStudent(roll);
                break;
            }
            case 4: {
                int roll;
                cout << "Enter Roll Number to delete: "; cin >> roll;
                sm.deleteStudent(roll);
                break;
            }
            default:
                cout << "Invalid selection! Choose between 1 and 5.\n";
        }
    }
    return 0;
}
