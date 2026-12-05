# KUET ECE Management System

A menu-driven **C++17 console application** for managing academic records in a university department. This project was developed as an Object-Oriented Programming (OOP) lab project and models student, faculty, course and enrollment workflows.

> **Data & privacy:** The original archive included a student roster containing personal contact details and other identifying information. That roster is intentionally excluded from this public-ready package. `students.txt` is an empty starter file; add only records you have permission to use. The included faculty file is a snapshot of information listed on KUET's public ECE faculty pages when collected (2026-10-26); verify it before relying on it.
>
> **Academic grading note:** The GPA conversion in the source is a sample mapping, not a verified KUET grading policy. Do not use it for official academic decisions without replacing it with the applicable approved grading scale.

## Features

- Student management: add, edit, delete, list and search
- Faculty management: add, edit, delete, list and search
- Course management: add, edit, delete and list courses
- Enrollment and drop operations with duplicate and capacity checks
- Record marks for enrolled students and generate a credit-weighted GPA report
- Department profile display and university summary
- Text-file persistence for students, teachers, courses and enrollments
- OOP demonstration using a `Person` base class, derived classes, virtual functions, runtime polymorphism, multiple inheritance and `std::unique_ptr`

## OOP concepts

| Concept | Where it appears |
|---|---|
| Encapsulation | `University` keeps its collections private and exposes operations |
| Inheritance | `Student` and `Employee` derive virtually from `Person`; `Teacher` derives from `Employee` |
| Multiple inheritance | `TeachingAssistant` derives from `Student` and `Employee` |
| Polymorphism | Virtual `display()` and overridden implementations |
| Composition / aggregation-style modeling | Profile data structures are held by `Student` and `Teacher`; `University` coordinates records |
| Abstraction | Domain classes represent people, courses and enrollments |

See [`docs/uml-class-diagram.png`](docs/uml-class-diagram.png) for the project's UML class diagram.

## Project structure

```text
kuet-ece-management-system/
├── kuet_ece_management.cpp
├── CMakeLists.txt
├── students.txt          # empty starter file; add authorized data
├── teachers.txt          # public faculty-directory snapshot
├── courses.txt           # starts empty
├── enrollments.txt       # starts empty
├── department.txt        # department profile text
├── smoke_test.sh
├── .gitignore
├── LICENSE
└── docs/
    ├── project-overview.md
    └── uml-class-diagram.png
```

## Requirements

- A C++17-compatible compiler (GCC, Clang or MSVC)
- Optional: CMake 3.16+

## Build and run

### Linux / macOS / Git Bash (GCC)

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic kuet_ece_management.cpp -o kuet_ece_management
./kuet_ece_management
```

### Windows PowerShell (MinGW-w64 / g++)

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic kuet_ece_management.cpp -o kuet_ece_management.exe
.\kuet_ece_management.exe
```

### CMake

```bash
cmake -S . -B build
cmake --build build
```

Run the executable **from the repository root**, because the program reads and writes the `.txt` data files using relative paths.

## Menu overview

| Menu option | Operation |
|---:|---|
| 1–5 | List, search, add, edit and delete students |
| 6–10 | List, search, add, edit and delete teachers |
| 11 | Display the department profile |
| 12–15 | Add, edit, delete and list courses |
| 16–18 | Enroll, drop enrollment and add course marks |
| 19 | Generate a student's GPA report |
| 20 | Display system summary |
| 21 | Run OOP / runtime-polymorphism demonstration |
| 0 | Exit (updates are persisted by each operation) |

## Data format

The application uses pipe-delimited text files (`|`) and writes changes after add/edit/delete/enrollment/mark operations. Keep the header row and field order intact. Do not place a pipe or newline inside a field. The app creates missing data files when started in a fresh project folder.

- `students.txt`: roll, registration number, name, nickname, blood group, phone, email, hometown, previous college
- `teachers.txt`: name, designation, email, office phone, office, research, profile URL, status/source note
- `courses.txt`: course code, title, credits, capacity
- `enrollments.txt`: registration number, course code, comma-separated marks

## Testing

Run the smoke test from the project root:

```bash
bash smoke_test.sh
```

The test compiles with warnings enabled and checks that the application starts, reads the faculty data, displays the summary, and runs the polymorphism demonstration. It is a smoke test, not exhaustive unit or integration coverage.

## Known limitations / next steps

- Data is stored in local text files rather than a database.
- There is no authentication or role-based access control.
- The current GPA mark-to-grade-point mapping is illustrative and must be checked against the official grading policy.
- The faculty dataset is a dated public-directory snapshot and may become outdated.
- Add automated tests for CRUD edge cases, malformed input files, enrollment limits and GPA calculations.
- Consider a database layer, input validation improvements and a graphical/web interface as future extensions.

## Sources

- KUET ECE public faculty directory: https://kuet.ac.bd/ece/faculty (snapshot noted in `teachers.txt`, collected 2026-10-26)
- UML class design: supplied OOP lab project diagram, reproduced in `docs/uml-class-diagram.png`

## Author

**Sumaiya Jahan Mitu**  
Object-Oriented Programming Lab Project  
Department of Electronics and Communication Engineering, KUET
