#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <map>

using namespace std;

// ─────────────────────────────────────────────
//  Data Model
// ─────────────────────────────────────────────
struct Student {
    int    id;
    string name;
    int    age;
    string course;
    double gpa;
};

// ─────────────────────────────────────────────
//  File helpers
// ─────────────────────────────────────────────
const string DATA_FILE = "students.dat";

// Serialize one student to a CSV line
string serialize(const Student& s) {
    ostringstream oss;
    oss << s.id << ","
        << s.name << ","
        << s.age << ","
        << s.course << ","
        << fixed << setprecision(2) << s.gpa;
    return oss.str();
}

// Parse one CSV line into a Student
bool deserialize(const string& line, Student& s) {
    istringstream iss(line);
    string tok;
    try {
        getline(iss, tok, ','); s.id     = stoi(tok);
        getline(iss, tok, ','); s.name   = tok;
        getline(iss, tok, ','); s.age    = stoi(tok);
        getline(iss, tok, ','); s.course = tok;
        getline(iss, tok, ','); s.gpa    = stod(tok);
        return true;
    } catch (...) {
        return false;
    }
}

// Load all records from file
vector<Student> loadAll() {
    vector<Student> students;
    ifstream fin(DATA_FILE);
    if (!fin.is_open()) return students;      // first run – no file yet

    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        Student s;
        if (deserialize(line, s))
            students.push_back(s);
    }
    return students;
}

// Overwrite the file with the current vector
void saveAll(const vector<Student>& students) {
    ofstream fout(DATA_FILE, ios::trunc);
    for (const auto& s : students)
        fout << serialize(s) << "\n";
}

// ─────────────────────────────────────────────
//  UI utilities
// ─────────────────────────────────────────────
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void printHeader(const string& title) {
    cout << "\n";
    cout << "╔══════════════════════════════════════════════════════╗\n";
    cout << "║        STUDENT MANAGEMENT SYSTEM  v1.0               ║\n";
    cout << "╠══════════════════════════════════════════════════════╣\n";
    cout << "║  " << left << setw(52) << title << "║\n";
    cout << "╚══════════════════════════════════════════════════════╝\n";
}

void pause() {
    cout << "\n  Press Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void printTableHeader() {
    cout << "\n";
    cout << left
         << setw(6)  << "ID"
         << setw(22) << "Name"
         << setw(6)  << "Age"
         << setw(20) << "Course"
         << setw(6)  << "GPA"
         << "\n";
    cout << string(60, '-') << "\n";
}

void printRow(const Student& s) {
    cout << left
         << setw(6)  << s.id
         << setw(22) << s.name
         << setw(6)  << s.age
         << setw(20) << s.course
         << fixed << setprecision(2) << s.gpa
         << "\n";
}

// Safe integer input
int getInt(const string& prompt) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val) { cin.ignore(); return val; }
        cout << "  ✗ Invalid input. Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Safe double input
double getDouble(const string& prompt) {
    double val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= 0.0 && val <= 10.0) { cin.ignore(); return val; }
        cout << "  ✗ Invalid input. Enter a GPA between 0.0 and 10.0.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string getString(const string& prompt) {
    string val;
    cout << prompt;
    getline(cin, val);
    return val;
}

// ─────────────────────────────────────────────
//  ID generation
// ─────────────────────────────────────────────
int nextId(const vector<Student>& students) {
    int maxId = 0;
    for (const auto& s : students)
        maxId = max(maxId, s.id);
    return maxId + 1;
}

// ─────────────────────────────────────────────
//  CRUD operations
// ─────────────────────────────────────────────
void addStudent() {
    clearScreen();
    printHeader("ADD NEW STUDENT");

    vector<Student> students = loadAll();

    Student s;
    s.id     = nextId(students);
    s.name   = getString("  Name   : ");
    s.age    = getInt   ("  Age    : ");
    s.course = getString("  Course : ");
    s.gpa    = getDouble("  GPA (0-10): ");

    students.push_back(s);
    saveAll(students);

    cout << "\n  ✓ Student added successfully! (ID = " << s.id << ")\n";
    pause();
}

void displayAll() {
    clearScreen();
    printHeader("ALL STUDENTS");

    vector<Student> students = loadAll();

    if (students.empty()) {
        cout << "\n  No records found.\n";
    } else {
        printTableHeader();
        for (const auto& s : students)
            printRow(s);
        cout << "\n  Total records: " << students.size() << "\n";
    }
    pause();
}

void searchStudent() {
    clearScreen();
    printHeader("SEARCH STUDENT");

    cout << "  Search by:\n";
    cout << "  1. Student ID\n";
    cout << "  2. Name\n";
    int choice = getInt("  Choose (1/2): ");

    vector<Student> students = loadAll();
    vector<Student> results;

    if (choice == 1) {
        int id = getInt("  Enter ID: ");
        for (const auto& s : students)
            if (s.id == id) results.push_back(s);
    } else {
        string name = getString("  Enter name (partial OK): ");
        string lower_name = name;
        transform(lower_name.begin(), lower_name.end(), lower_name.begin(), ::tolower);
        for (const auto& s : students) {
            string sn = s.name;
            transform(sn.begin(), sn.end(), sn.begin(), ::tolower);
            if (sn.find(lower_name) != string::npos)
                results.push_back(s);
        }
    }

    if (results.empty()) {
        cout << "\n  ✗ No matching records found.\n";
    } else {
        printTableHeader();
        for (const auto& s : results)
            printRow(s);
        cout << "\n  Found: " << results.size() << " record(s).\n";
    }
    pause();
}

void updateStudent() {
    clearScreen();
    printHeader("UPDATE STUDENT");

    int id = getInt("  Enter Student ID to update: ");
    vector<Student> students = loadAll();

    bool found = false;
    for (auto& s : students) {
        if (s.id == id) {
            found = true;
            cout << "\n  Current record:\n";
            printTableHeader();
            printRow(s);

            cout << "\n  Enter new values (leave blank to keep current):\n";

            string tmp;

            cout << "  Name   [" << s.name << "]: ";
            getline(cin, tmp);
            if (!tmp.empty()) s.name = tmp;

            tmp = to_string(s.age);
            int newAge = getInt("  Age    [" + to_string(s.age) + "]: ");
            s.age = newAge;

            cout << "  Course [" << s.course << "]: ";
            getline(cin, tmp);
            if (!tmp.empty()) s.course = tmp;

            s.gpa = getDouble("  GPA    [" + to_string(s.gpa) + "]: ");

            break;
        }
    }

    if (!found) {
        cout << "\n  ✗ Student with ID " << id << " not found.\n";
    } else {
        saveAll(students);
        cout << "\n  ✓ Record updated successfully!\n";
    }
    pause();
}

void deleteStudent() {
    clearScreen();
    printHeader("DELETE STUDENT");

    int id = getInt("  Enter Student ID to delete: ");
    vector<Student> students = loadAll();

    auto it = remove_if(students.begin(), students.end(),
                        [id](const Student& s){ return s.id == id; });

    if (it == students.end()) {
        cout << "\n  ✗ Student with ID " << id << " not found.\n";
    } else {
        cout << "\n  Record to delete:\n";
        printTableHeader();
        printRow(*it);
        string confirm = getString("\n  Confirm delete? (yes/no): ");
        if (confirm == "yes" || confirm == "y") {
            students.erase(it, students.end());
            saveAll(students);
            cout << "  ✓ Record deleted.\n";
        } else {
            cout << "  – Deletion cancelled.\n";
        }
    }
    pause();
}

void showStats() {
    clearScreen();
    printHeader("STATISTICS");

    vector<Student> students = loadAll();
    if (students.empty()) {
        cout << "\n  No records to analyse.\n";
        pause();
        return;
    }

    double totalGpa = 0, minGpa = students[0].gpa, maxGpa = students[0].gpa;
    for (const auto& s : students) {
        totalGpa += s.gpa;
        minGpa = min(minGpa, s.gpa);
        maxGpa = max(maxGpa, s.gpa);
    }
    double avgGpa = totalGpa / students.size();

    cout << "\n"
         << "  Total Students : " << students.size() << "\n"
         << fixed << setprecision(2)
         << "  Average GPA    : " << avgGpa  << "\n"
         << "  Highest GPA    : " << maxGpa  << "\n"
         << "  Lowest GPA     : " << minGpa  << "\n";

    // Count per course
    cout << "\n  Students per course:\n";
    map<string,int> courseCount;
    for (const auto& s : students)
        courseCount[s.course]++;
    for (const auto& kv : courseCount)
        cout << "    " << left << setw(25) << kv.first << ": " << kv.second << "\n";

    pause();
}

// ─────────────────────────────────────────────
//  Main menu
// ─────────────────────────────────────────────
void showMenu() {
    clearScreen();
    printHeader("MAIN MENU");
    cout << "\n"
         << "  1.  Add Student\n"
         << "  2.  Display All Students\n"
         << "  3.  Search Student\n"
         << "  4.  Update Student\n"
         << "  5.  Delete Student\n"
         << "  6.  Statistics\n"
         << "  0.  Exit\n"
         << "\n";
}

int main() {
    int choice;
    do {
        showMenu();
        choice = getInt("  Enter choice: ");
        switch (choice) {
            case 1: addStudent();    break;
            case 2: displayAll();   break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: showStats();    break;
            case 0:
                clearScreen();
                cout << "\n  Goodbye! Data saved to '" << DATA_FILE << "'.\n\n";
                break;
            default:
                cout << "\n  ✗ Invalid option. Try again.\n";
                pause();
        }
    } while (choice != 0);

    return 0;
}
