# Student Management System (C++)

A console-based Student Management System built in C++ with file-based persistent storage.

## Features

| Feature | Details |
|---|---|
| **Add** | Register a new student with auto-incremented ID |
| **Display All** | Tabular view of every student on record |
| **Search** | Find students by ID or partial name match |
| **Update** | Edit any field of an existing record |
| **Delete** | Remove a record with confirmation prompt |
| **Statistics** | Total count, average / min / max GPA, enrolment per course |
| **Persistence** | All data saved to `students.dat` (CSV format) between runs |

## Build & Run

### Prerequisites
- A C++17-compatible compiler (g++ 7+ or clang++ 5+)

### Compile
```bash
make          # uses the provided Makefile
# — or —
g++ -std=c++17 -Wall -O2 -o student_management student_management.cpp
```

### Run
```bash
./student_management   # Linux / macOS
student_management.exe # Windows
```

### Clean
```bash
make clean   # removes the binary and students.dat
```

## Data Storage

Records are persisted in `students.dat` in the same directory as the executable.  
Format (one record per line):

```
id,name,age,course,gpa
1,Alice Johnson,20,Computer Science,9.20
2,Bob Smith,22,Electronics,8.75
```

## Menu Reference

```
1. Add Student       – enter name, age, course, GPA
2. Display All       – sorted table of all records
3. Search Student    – by ID or partial name
4. Update Student    – select by ID then edit fields
5. Delete Student    – select by ID, confirm before delete
6. Statistics        – summary analytics
0. Exit              – saves and quits
```

## File Structure

```
student_management/
├── student_management.cpp   # full source (single-file project)
├── Makefile
├── README.md
└── students.dat             # created on first run
```
