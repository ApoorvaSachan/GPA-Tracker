# Multi-Semester CGPA Calculater 

A clean, text-based C++ Command Line Interface (CLI) application built to track individual semester courses and forecast long-term cumulative academic performance.

## Features
- **Dynamic Course Logging:** Utilizes custom `struct` definitions and dynamic `std::vector` containers to record an arbitrary number of subjects per semester without hardcoded limits.
- **Precision Calculation:** Implements explicit data-type casting during GPA calculation to protect floating-point precision and avoid integer truncation errors.
- **Weighted Cumulative Forecasting:** Computes real-time global CGPA updates across multiple semesters by analyzing historical credit weightage rather than simple averaging.

## Core Concepts Applied
- Structured Data Types (`struct`)
- Dynamic Arrays (`std::vector`)
- User Input/Output Streams (`iostream`)
- Type Casting & Mathematical Precision Management

## How to Run
Compile and run the source code using any standard C++ compiler:

```bash
g++ CGPAtracker.cpp -o forecaster
./forecaster
