# Student Record Management System

A robust, console-based Student Record Management System written in C. The application manages student profiles using a modular architectural design, robust console input parsing, and persistent binary file storage.

## Features

- **Add Student**: Record student details including Roll Number, Name, Department, Age, and Marks. Includes duplicate validation to prevent identical roll numbers.
- **Display All Students**: Prints all records in a formatted clean table.
- **Search Student**: Query details of a specific student using their Roll Number.
- **Update Student**: Modify Name, Department, Age, or Marks of any existing record.
- **Delete Student**: Safely remove student records (implemented via a temporary swap process to prevent file corruption).
- **Persistent Storage**: Saves all records to a binary file `students.dat` so details are kept even after closing the program.
- **Console Input Security**: Built using robust `fgets` input parsing helpers to prevent infinite choice loops and terminal crashes from invalid or accidental characters.

---

## File Structure

- `student.h`: Declares the `Student` structure and signatures for operations and console validators.
- `student.c`: Implements validations, file writing/reading streams, and CRUD operations.
- `main.c`: Contains the entry point and interactive CLI menu loop.
- `Makefile`: Script to automate clean compiles using GCC.
- `.gitignore`: Excludes compiled object files, local executables, and local binary databases.

---

## Getting Started

### Prerequisites

You need GCC and Make installed on your system.

### Build and Run

1. Clone or download the repository.
2. Compile the application using the Makefile:
   ```bash
   make
   ```
3. Run the executable:
   ```bash
   ./student_app
   ```
4. Clear build object files and binaries when finished:
   ```bash
   make clean
   ```
