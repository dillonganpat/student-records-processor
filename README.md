# Student Records Processor 📊

C++ program that processes student examination data using an array of struct pointers and dynamic memory allocation with malloc/free.

## Features
- Reads student records from a file into a dynamically allocated array of struct pointers
- Calculates average scores and assigns letter grades (A-F)
- Flags students with averages below 50 with a WARNING
- Filters students by admission type (N1, CAPE, non-standard)
- Finds the student with the most subjects and highest average
- Full manual memory management using malloc and free

## Tech Stack
C++ · Pointers · Dynamic Memory Allocation · Structs · File I/O

## 🚀 Run
```bash
g++ DGanpat816044402.cpp -o processor
./processor
```

Ensure `students25.txt` is in the same directory.
