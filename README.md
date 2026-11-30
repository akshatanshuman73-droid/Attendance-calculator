# Attendance-calculator
College Assignment for Programming in C for making a real world project 
# Attendance Calculator in C

## Overview
Attendance Calculator is a menu-driven, beginner-friendly C program that helps a student check their class attendance. The user enters the total classes held, classes attended, and the required attendance percentage. The program calculates the current attendance percentage and provides useful attendance planning information.

## Features
- Calculates attendance percentage.
- Shows total classes, attended classes, and missed classes.
- Checks whether the required attendance percentage has been met.
- Calculates how many consecutive classes must be attended to reach the target.
- Calculates how many additional classes can be missed while remaining at or above the target.
- Validates user input and prevents invalid class counts.
- Uses a menu so the user can choose different operations.

## Formula Used

### Attendance percentage
\[
\text{Attendance} = \frac{\text{Classes attended}}{\text{Total classes held}} \times 100
\]

### Classes needed to reach a target
Let:
- `A` = classes already attended
- `T` = total classes already held
- `P` = target attendance as a decimal (for example, 75% = 0.75)
- `x` = future classes attended consecutively

The target condition is:
`(A + x) / (T + x) >= P`

Solving for `x`:

`x >= (P*T - A) / (1 - P)`

The program rounds the answer upward because a student cannot attend a fraction of a class.

### Additional classes that can be missed
If `x` future classes are missed:

`A / (T + x) >= P`

Therefore:

`x <= A/P - T`

The program rounds down because the number of missed classes must be a whole number.

## Concepts Applied
1. **Variables and data types** — `int` stores class counts and menu choices; `double` stores percentages and decimal calculations.
2. **Input/output** — `printf()` displays information and `fgets()` reads user input.
3. **Type conversion** — `(double)attended` converts an integer to a decimal value before division, preventing integer division.
4. **Arithmetic operators** — addition, subtraction, multiplication, and division are used in formulas.
5. **Conditional statements** — `if`, `else if`, and `else` check attendance and handle special cases.
6. **Loops** — `while` repeats input validation and keeps the menu running until the user exits.
7. **Functions** — separate functions perform input validation and attendance calculations, making the program modular.
8. **Switch statement** — `switch` executes the menu option selected by the user.
9. **Arrays and strings** — a character array stores the line entered by the user.
10. **Pointers** — `strtol()` uses a pointer to identify where the numeric input ends.
11. **Header files** — `stdio.h` provides input/output, `stdlib.h` provides `strtol()` and `exit()`, `string.h` is included for standard string handling, and `math.h` provides `ceil()` and `floor()`.
12. **Input validation** — the program checks that values are whole numbers and within allowed ranges.
13. **Constants and macros** — `#define INPUT_SIZE 100` defines the input buffer size.
14. **Program control** — `main()` starts the program and `return 0` indicates successful completion.

## How to Compile and Run

### GCC (Linux, macOS, or Windows with GCC)
```bash
gcc attendance_calculator.c -o attendance_calculator -lm
```

Run on Linux/macOS:
```bash
./attendance_calculator
```

Run on Windows:
```bash
attendance_calculator.exe
```

`-lm` links the math library on systems where it is required.

## Example
Suppose:
- Total classes held = 40
- Classes attended = 30
- Required attendance = 75%

Attendance:

`(30 / 40) * 100 = 75%`

The report will show 75.00% and indicate that the requirement is met.

## Limitations
- The program uses the class counts entered by the user; it does not connect to a college attendance database.
- Data is not saved after the program closes.
- It assumes the required percentage remains the same.

## Future Improvements
- Save attendance records to a file.
- Support multiple subjects.
- Add a student name and subject name.
- Create a graphical user interface.
- Generate a report for multiple subjects.

## Author
Student C Programming Project
