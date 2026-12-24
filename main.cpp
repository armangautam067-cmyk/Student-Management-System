#include <iostream>
#include <fstream>
#include <algorithm>
#include <string>
#include <vector>
using namespace std;

class Student {
public:
    int roll;
    string name;
    float marks;
};

vector<Student> students;

// Returns the student's position in the list, or -1 if not found
int findStudent(int roll) {
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].roll == roll) return i;
    }
    return -1;
}

int askRoll() {
    int roll;
    cout << "Enter roll number: ";
    cin >> roll;
    return roll;
}
float readMarks() {
    float marks;
    while (!(cin >> marks) || marks < 0 || marks > 100) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid. Enter marks from 0 to 100: ";
    }
    return marks;
}
void enterDetails(Student& s) {
    cin.ignore();
    cout << "Enter name: ";
    getline(cin, s.name);
    cout << "Enter marks: ";
    s.marks = readMarks();
}

void addStudent() {
    Student s;
    s.roll = askRoll();
    if (findStudent(s.roll) != -1) {
        cout << "This roll number already exists.\n";
        return;
    }
    enterDetails(s);
    students.push_back(s);
    cout << "Student added!\n";
}

void displayStudents() {
    if (students.empty()) {
        cout << "No students found.\n";
        return;
    }
    cout << "\nRoll\tMarks\tName\n";
    for (const Student& s : students) {
        cout << s.roll << "\t" << s.marks << "\t" << s.name << "\n";
    }
}

void searchStudent() {
    int i = findStudent(askRoll());
    if (i == -1) {
        cout << "Student not found.\n";
        return;
    }
    cout << "Name: " << students[i].name << "\nMarks: " << students[i].marks << "\n";
}

void updateStudent() {
    int i = findStudent(askRoll());
    if (i == -1) {
        cout << "Student not found.\n";
        return;
    }
    enterDetails(students[i]);
    cout << "Student updated!\n";
}

void deleteStudent() {
    int i = findStudent(askRoll());
    if (i == -1) {
        cout << "Student not found.\n";
        return;
    }
    students.erase(students.begin() + i);
    cout << "Student deleted!\n";
}

void saveToFile() {
    ofstream file("students.txt");
    for (const Student& s : students) {
        file << s.roll << " " << s.marks << " " << s.name << "\n";
    }
}

void loadFromFile() {
    ifstream file("students.txt");
    Student s;
    while (file >> s.roll >> s.marks) {
        file.ignore();
        getline(file, s.name);
        students.push_back(s);
    }
}

bool higherMarks(const Student& a, const Student& b) {
    return a.marks > b.marks;
}

void showRanking() {
    if (students.empty()) {
        cout << "No students found.\n";
        return;
    }
    vector<Student> sorted = students;
    sort(sorted.begin(), sorted.end(), higherMarks);

    cout << "\nNo.\tRoll\tMarks\tName\n";
    for (int i = 0; i < (int)sorted.size(); i++) {
        cout << i + 1 << "\t" << sorted[i].roll << "\t" << sorted[i].marks << "\t" << sorted[i].name << "\n";
    }
}

void showStats() {
    if (students.empty()) {
        cout << "No students found.\n";
        return;
    }
    float total = 0;
    Student topper = students[0];
    for (const Student& s : students) {
        total += s.marks;
        if (s.marks > topper.marks) topper = s;
    }
    cout << "Topper: " << topper.name << " (" << topper.marks << ")\n";
    cout << "Class average: " << total / students.size() << "\n";
}

int main() {
    loadFromFile();
    int choice = 0;
    while (choice != 8) {
        cout << "\n1. Add\n2. Display\n3. Search\n4. Update\n5. Delete\n6. Sort by marks\n7. Topper and average\n8. Exit\nEnter choice: ";
        if (!(cin >> choice)) break;

        if (choice == 1) addStudent();
        else if (choice == 2) displayStudents();
        else if (choice == 3) searchStudent();
        else if (choice == 4) updateStudent();
        else if (choice == 5) deleteStudent();
        else if (choice == 6) showRanking();
        else if (choice == 7) showStats();
        else if (choice != 8) cout << "Invalid choice.\n";

        saveToFile();
    }
    return 0;
}