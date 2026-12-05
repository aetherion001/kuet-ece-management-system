# Project overview and design notes

## Purpose

The KUET ECE Management System is a C++17, menu-driven console program for maintaining student, faculty, course and enrollment records. It is an educational OOP project, not a production university information system.

## Main domain types

- `Person`: shared identity fields and virtual `display()` interface.
- `Student`: student profile, registration number and update/display behavior.
- `Employee`: employee position and salary fields.
- `Teacher`: employee specialization with faculty profile information.
- `GraduateStudent`: student specialization with a research topic.
- `TeachingAssistant`: combines student and employee roles through multiple inheritance. `Person` is virtually inherited to avoid a duplicated base subobject in the diamond.
- `Course`: course code, title, credit value and enrollment capacity.
- `Enrollment`: student registration number, course code and marks.
- `University`: owns the record collections and coordinates persistence and operations.

`StudentInfo` and `TeacherInfo` are profile data structures held by their corresponding classes.

## Main workflow

1. Construct the `University` object; it loads records from the local text files.
2. Add or maintain student, teacher and course records.
3. Enroll a valid student in a valid course, checking duplicate enrollment and capacity.
4. Record marks for an existing enrollment.
5. Generate a credit-weighted GPA report or system summary.
6. Changes are written to the corresponding text file by the relevant operation.

## Persistence

Records use pipe-delimited text files. The header line documents the field order. Since the format is intentionally simple, a pipe character is rejected in user-entered fields. The project should be run from its root directory so relative file paths resolve correctly.

## Important caveats

- The supplied GPA mapping is a sample implementation, not a claim about KUET's official grading rules.
- The faculty file is a point-in-time public information snapshot; check current official sources before reuse.
- The original student roster was removed from this public package because it contained personal information. The empty `students.txt` is a safe starting point.
- The included shell script is a smoke test only; it does not establish complete correctness.
