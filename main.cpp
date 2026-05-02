#include <bits/stdc++.h>
using namespace std;

class Student {
public:
    string name;
    int rollNo;
    map<string, float> subjects;

    Student() {}
    Student(string n, int r) : name(n), rollNo(r) {}

    void addMarks(string subject, float marks) {
        subjects[subject] = marks;
    }

    float getPercentage() {
        if (subjects.empty()) return 0;
        float total = 0;
        for (auto& s : subjects) 
        {
            total += s.second;
        }
        return total / subjects.size();
    }

    string getGrade() {
        float p = getPercentage();
        if (p >= 90) return "A+";
        else if (p >= 80) return "A";
        else if (p >= 70) return "B";
        else if (p >= 60) return "C";
        else if (p >= 50) return "D";
        else return "F";
    }

    void display() {
        cout << "\n--- Result Card ---" << endl;
        cout << "Name    : " << name << endl;
        cout << "Roll No : " << rollNo << endl;
        cout << fixed << setprecision(2);
        cout << "Subjects:" << endl;
        for (auto& s : subjects)
            cout << "  " << s.first << " : " << s.second << endl;
        cout << "Percentage : " << getPercentage() << "%" << endl;
        cout << "Grade      : " << getGrade() << endl;
        cout << "-------------------" << endl;
    }
};

class ResultManager {
    map<int, Student> students;

public:
    void addStudent() {
        string name;
        int roll;
        cout << "Enter Name: "; 
        cin.ignore(); 
        getline(cin, name);
        cout << "Enter Roll No: "; 
        cin >> roll;
        if (students.count(roll)) {
            cout << "Roll No already exists!\n";
            return;
        }
        students[roll] = Student(name, roll);
        cout << "Student added successfully!\n";
    }

    void addMarks() {
        int roll, n;
        cout << "Enter Roll No: "; 
        cin >> roll;
        if (!students.count(roll)) 
        { 
            cout << "Student not found!\n"; return; 
        }
        cout << "How many subjects? "; 
        cin >> n;
        cin.ignore();
        for (int i = 0; i < n; i++) 
        {
            string sub; float marks;
            cout << "Subject name: "; 
            getline(cin, sub);
            cout << "Marks (out of 100): "; 
            cin >> marks;
            cin.ignore();
            students[roll].addMarks(sub, marks);
        }
        cout << "Marks added!\n";
    }

    void viewResult() {
        int roll;
        cout << "Enter Roll No: "; 
        cin >> roll;
        if (!students.count(roll)) 
        { 
            cout << "Student not found!\n"; return; 
        }
        students[roll].display();
    }

    void viewAll() {
        if (students.empty()) 
        { 
            cout << "No students found!\n"; return; 
        }
        for (auto& s : students) s.second.display();
    }

    void deleteStudent() 
    {
        int roll;
        cout << "Enter Roll No to delete: "; 
        cin >> roll;
        if (!students.count(roll)) 
        { 
            cout << "Student not found!\n"; return; 
        }
        students.erase(roll);
        cout << "Student deleted successfully!\n";
    }

    void searchByName() {
        string name;
        cout << "Enter Name to search: ";
        cin.ignore();
        getline(cin, name);
        bool found = false;
        for (auto& s : students) 
        {
            if (s.second.name == name) 
            {
                s.second.display();
                found = true;
            }
        }
        if (!found) cout << "No student found with that name!\n";
    }
};

int main() {
    ResultManager rm;
    int choice;
    do {
        cout << "\n=== Student Result Management System ===\n";
        cout << "1. Add Student\n";
        cout << "2. Add Marks\n";
        cout << "3. View Result\n";
        cout << "4. View All Results\n";
        cout << "5. Delete Student\n";
        cout << "6. Search by Name\n";
        cout << "0. Exit\n";
        cout << "Choice: "; 
        cin >> choice;
        switch(choice) 
        {
            case 1: rm.addStudent(); break;
            case 2: rm.addMarks(); break;
            case 3: rm.viewResult(); break;
            case 4: rm.viewAll(); break;
            case 5: rm.deleteStudent(); break;
            case 6: rm.searchByName(); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } 
    while(choice != 0);
    return 0;
}