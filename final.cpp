#include <iostream>
#include <fstream>
#include <cstring>
#include <iomanip>
#include <limits>
#include <algorithm>

using namespace std;

const int MAX_STUDENTS = 100;
const int MAX_NAME_LENGTH = 50;
const int MAX_COURSE_LENGTH = 50;

struct Student {
    int id;
    char name[MAX_NAME_LENGTH];
    int age;
    char course[MAX_COURSE_LENGTH];
};

Student students[MAX_STUDENTS];
int studentCount = 0;

// Case-insensitive comparison
int caseInsensitiveCompare(const char* a, const char* b) {
    string strA(a), strB(b);
    transform(strA.begin(), strA.end(), strA.begin(), ::tolower);
    transform(strB.begin(), strB.end(), strB.begin(), ::tolower);
    return strA.compare(strB);
}

void printLine(int length = 80, char symbol = '-') {
    cout << setfill(symbol) << setw(length) << "" << setfill(' ') << endl;
}

void printHeader(const string &text) {
    cout << endl;
    printLine(80, '=');
    cout << setw((80 + text.length()) / 2) << text << endl;
    printLine(80, '=');
    cout << endl;
}

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool isUniqueID(int id) {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id) return false;
    }
    return true;
}

void displayStudent(const Student &s) {
    cout << "┌──────────────────────────────────────────────────────┐" << endl;
    cout << "│ " << left << setw(20) << "ID:" << setw(38) << s.id << "│" << endl;
    cout << "│ " << setw(20) << "Name:" << setw(38) << s.name << "│" << endl;
    cout << "│ " << setw(20) << "Age:" << setw(38) << s.age << "│" << endl;
    cout << "│ " << setw(20) << "Course:" << setw(38) << s.course << "│" << endl;
    cout << "└──────────────────────────────────────────────────────┘" << endl;
}

// File handling
void saveToFile() {
    ofstream outFile("students.txt");
    for (int i = 0; i < studentCount; ++i) {
        outFile << students[i].id << ','
                << students[i].name << ','
                << students[i].age << ','
                << students[i].course << '\n';
    }
    outFile.close();
}

void loadFromFile() {
    ifstream inFile("students.txt");
    studentCount = 0;
    while (inFile && studentCount < MAX_STUDENTS) {
        Student s;
        string line;
        getline(inFile, line);
        if (line.empty()) continue;
        sscanf(line.c_str(), "%d,%49[^,],%d,%49[^\n]", &s.id, s.name, &s.age, s.course);
        students[studentCount++] = s;
    }
    inFile.close();
}

// Functionalities
void insertStudent() {
    printHeader("ADD NEW STUDENT");
    if (studentCount >= MAX_STUDENTS) {
        cout << "⚠️ Student database is full!" << endl;
        return;
    }

    Student newStudent;

    while (true) {
        cout << "➤ Enter Student ID: ";
        cin >> newStudent.id;

        if (cin.fail()) {
            cout << "❌ Invalid input. Use numbers only." << endl;
            clearInputBuffer();
            continue;
        }

        if (!isUniqueID(newStudent.id)) {
            cout << "❌ ID already exists!" << endl;
        } else break;
    }

    clearInputBuffer();
    cout << "➤ Enter Name: ";
    cin.getline(newStudent.name, MAX_NAME_LENGTH);

    while (true) {
        cout << "➤ Enter Age: ";
        cin >> newStudent.age;

        if (cin.fail() || newStudent.age <= 0 || newStudent.age > 100) {
            cout << "❌ Age must be between 1 and 100." << endl;
            clearInputBuffer();
        } else break;
    }

    clearInputBuffer();
    cout << "➤ Enter Course: ";
    cin.getline(newStudent.course, MAX_COURSE_LENGTH);

    students[studentCount++] = newStudent;
    saveToFile();

    cout << "\n✅ Student added successfully!\n";
}

void viewAllStudents() {
    printHeader("STUDENT RECORDS");
    if (studentCount == 0) {
        cout << "📭 No student records available." << endl;
        return;
    }

    cout << "Total students: " << studentCount << endl;
    for (int i = 0; i < studentCount; i++) {
        cout << "\nRecord #" << i + 1 << ":\n";
        displayStudent(students[i]);
    }
}

void searchStudentByID() {
    printHeader("SEARCH BY ID");
    if (studentCount == 0) {
        cout << "📭 No records to search." << endl;
        return;
    }

    int id;
    cout << "Enter ID: ";
    cin >> id;

    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id) {
            cout << "\n🎯 Student Found:\n";
            displayStudent(students[i]);
            return;
        }
    }
    cout << "❌ Student not found." << endl;
}

void searchStudentByName() {
    printHeader("SEARCH BY NAME");
    if (studentCount == 0) {
        cout << "📭 No records to search." << endl;
        return;
    }

    char name[MAX_NAME_LENGTH];
    cout << "Enter Name: ";
    clearInputBuffer();
    cin.getline(name, MAX_NAME_LENGTH);

    bool found = false;
    for (int i = 0; i < studentCount; i++) {
        if (caseInsensitiveCompare(students[i].name, name) == 0) {
            if (!found) cout << "\n🎯 Matches:\n";
            displayStudent(students[i]);
            found = true;
        }
    }
    if (!found) cout << "❌ No match found." << endl;
}

void deleteStudent() {
    printHeader("DELETE STUDENT");
    if (studentCount == 0) {
        cout << "📭 No students to delete." << endl;
        return;
    }

    int id;
    cout << "Enter ID: ";
    cin >> id;

    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id) {
            cout << "\nFound:\n";
            displayStudent(students[i]);

            char confirm;
            cout << "\nDelete this student? (y/n): ";
            cin >> confirm;

            if (tolower(confirm) == 'y') {
                for (int j = i; j < studentCount - 1; j++)
                    students[j] = students[j + 1];
                studentCount--;
                saveToFile();
                cout << "✅ Deleted successfully!" << endl;
            } else {
                cout << "🚫 Deletion canceled." << endl;
            }
            return;
        }
    }
    cout << "❌ Student not found." << endl;
}

void updateStudent() {
    printHeader("UPDATE STUDENT");
    if (studentCount == 0) {
        cout << "📭 No records available." << endl;
        return;
    }

    int id;
    cout << "Enter ID: ";
    cin >> id;

    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id) {
            cout << "Found:\n";
            displayStudent(students[i]);
            clearInputBuffer();

            char name[MAX_NAME_LENGTH];
            cout << "New Name [" << students[i].name << "]: ";
            cin.getline(name, MAX_NAME_LENGTH);
            if (strlen(name) > 0) strcpy(students[i].name, name);

            cout << "New Age [" << students[i].age << "]: ";
            string ageInput;
            getline(cin, ageInput);
            if (!ageInput.empty()) {
                try {
                    int age = stoi(ageInput);
                    if (age > 0 && age <= 100)
                        students[i].age = age;
                } catch (...) {
                    cout << "❌ Invalid age." << endl;
                }
            }

            char course[MAX_COURSE_LENGTH];
            cout << "New Course [" << students[i].course << "]: ";
            cin.getline(course, MAX_COURSE_LENGTH);
            if (strlen(course) > 0) strcpy(students[i].course, course);

            saveToFile();
            cout << "\n✅ Updated successfully!" << endl;
            return;
        }
    }
    cout << "❌ Student not found." << endl;
}

bool compareByName(const Student &a, const Student &b) {
    return caseInsensitiveCompare(a.name, b.name) < 0;
}

void sortStudentsByName() {
    printHeader("SORT BY NAME");
    if (studentCount == 0) {
        cout << "📭 No records to sort." << endl;
        return;
    }
    sort(students, students + studentCount, compareByName);
    cout << "✅ Sorted alphabetically!\n";
    viewAllStudents();
}

void displayStatistics() {
    printHeader("STUDENT STATISTICS");
    if (studentCount == 0) {
        cout << "📭 No data." << endl;
        return;
    }

    int totalAge = 0, minAge = students[0].age, maxAge = students[0].age;
    for (int i = 0; i < studentCount; i++) {
        totalAge += students[i].age;
        minAge = min(minAge, students[i].age);
        maxAge = max(maxAge, students[i].age);
    }

    cout << "\n📊 Total: " << studentCount << "\n";
    cout << "🧮 Average Age: " << fixed << setprecision(1) << (float)totalAge / studentCount << "\n";
    cout << "👶 Youngest Age: " << minAge << "\n";
    cout << "👴 Oldest Age: " << maxAge << "\n";
}

void displayMenu() {
    printHeader("STUDENT MANAGEMENT SYSTEM");
    cout << "1. ➕ Add Student\n2. 👀 View All\n3. 🔍 Search by ID\n4. 🔎 Search by Name\n";
    cout << "5. 🗑️ Delete\n6. ✏️ Update\n7. 🔃 Sort by Name\n8. 📊 Statistics\n9. 🚪 Exit\n";
    printLine(50, '~');
    cout << "Choose (1-9): ";
}

int main() {
    loadFromFile();
    int choice;

    do {
        displayMenu();
        cin >> choice;

        if (cin.fail()) {
            cout << "\n❌ Invalid choice.\n";
            clearInputBuffer();
            continue;
        }

        cout << endl;
        switch (choice) {
            case 1: insertStudent(); break;
            case 2: viewAllStudents(); break;
            case 3: searchStudentByID(); break;
            case 4: searchStudentByName(); break;
            case 5: deleteStudent(); break;
            case 6: updateStudent(); break;
            case 7: sortStudentsByName(); break;
            case 8: displayStatistics(); break;
            case 9:
                printHeader("THANK YOU");
                cout << "👋 Goodbye!\n";
                break;
            default:
                cout << "⚠️ Invalid option.\n";
        }

        if (choice != 9) {
            cout << "\nPress Enter to continue...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }

    } while (choice != 9);

    return 0;
} 