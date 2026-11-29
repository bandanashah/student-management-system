# Student Management System (C++)

A menu-driven console application for managing student records, written in C++.

## Features

- Add students with input validation (unique numeric ID, age between 1 and 100)
- View all records
- Search by ID, or by name (case-insensitive)
- Update and delete records (with confirmation)
- Sort students alphabetically by name
- Statistics: total students, average, youngest and oldest age
- Records are saved to `students.txt` and loaded automatically on start

## Build and run

```bash
g++ final.cpp -o student_management
./student_management
```

On Windows, run `student_management.exe`. Use a terminal with UTF-8 support so the menu icons display correctly.

## Author

Bandana Shah · [bandanashah.github.io](https://bandanashah.github.io)
