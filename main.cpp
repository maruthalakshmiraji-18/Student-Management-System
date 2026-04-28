#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;

class Student {
public:
    int id, age;
    string name, course;

    void input() {
        cout << "Enter ID: ";
        cin >> id;
        cin.ignore();

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Age: ";
        cin >> age;
        cin.ignore();

        cout << "Enter Course: ";
        getline(cin, course);
    }

    void display() {
        cout << "\nID: " << id
             << "\nName: " << name
             << "\nAge: " << age
             << "\nCourse: " << course << endl;
    }

    string toFileFormat() {
        return to_string(id) + "," + name + "," + to_string(age) + "," + course;
    }
};

vector<Student> loadStudents() {
    vector<Student> students;
    ifstream file("students.txt");
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string temp;
        Student s;

        getline(ss, temp, ','); s.id = stoi(temp);
        getline(ss, s.name, ',');
        getline(ss, temp, ','); s.age = stoi(temp);
        getline(ss, s.course, ',');

        students.push_back(s);
    }

    file.close();
    return students;
}

// 💾 Save all students
void saveStudents(vector<Student>& students) {
    ofstream file("students.txt");

    for (auto& s : students) {
        file << s.toFileFormat() << endl;
    }

    file.close();
}

// ➕ Add student
void addStudent() {
    vector<Student> students = loadStudents();
    Student s;
    s.input();

    for (auto& st : students) {
        if (st.id == s.id) {
            cout << "Error: ID already exists!\n";
            return;
        }
    }

    students.push_back(s);
    saveStudents(students);
    cout << "Student added successfully!\n";
}

void displayStudents() {
    vector<Student> students = loadStudents();

    cout << "\n--- Student Records ---\n";
    for (auto& s : students) {
        s.display();
    }
}

void searchStudent() {
    int id;
    cout << "Enter ID to search: ";
    cin >> id;

    vector<Student> students = loadStudents();
    for (auto& s : students) {
        if (s.id == id) {
            cout << "\nStudent Found:\n";
            s.display();
            return;
        }
    }

    cout << "Student not found!\n";
}

void updateStudent() {
    int id;
    cout << "Enter ID to update: ";
    cin >> id;

    vector<Student> students = loadStudents();
    bool found = false;

    for (auto& s : students) {
        if (s.id == id) {
            cout << "Enter new details:\n";
            s.input();
            s.id = id; // prevent ID change
            found = true;
            break;
        }
    }

    if (found) {
        saveStudents(students);
        cout << "Student updated!\n";
    } else {
        cout << "Student not found!\n";
    }
}

void deleteStudent() {
    int id;
    cout << "Enter ID to delete: ";
    cin >> id;

    vector<Student> students = loadStudents();
    vector<Student> newList;

    bool found = false;

    for (auto& s : students) {
        if (s.id != id) {
            newList.push_back(s);
        } else {
            found = true;
        }
    }

    if (found) {
        saveStudents(newList);
        cout << "Student deleted!\n";
    } else {
        cout << "Student not found!\n";
    }
}

int main() {
    int choice;

    do {
        cout << "\n--- Student Management System ---\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}