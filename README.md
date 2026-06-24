# Campus Analytics Engine

Programming Fundamentals C++ project for a second semester Computer Science student.

## Important Restrictions Followed

- C++ only.
- No `struct`.
- No `class`.
- No STL algorithm library.
- No `map`, `unordered_map`, or `set`.
- No `ctime`.
- Uses functions, arrays, loops, strings, file handling, and manual sorting.

## Files

The project contains 8 `.cpp` files, 7 header files, and the 5 text data files listed in the assignment. When marks are entered, the program creates `grades.txt` automatically for grade storage because the grade/prerequisite functions need it while running.

## Compile

Run from this folder:

```bash
g++ main.cpp filehandler.cpp student_ops.cpp course_ops.cpp attendance.cpp grades.cpp fee_tracker.cpp reports.cpp -o CampusAnalyticsEngine
```

## Run

```bash
./CampusAnalyticsEngine
```

On Windows with MinGW:

```bash
CampusAnalyticsEngine.exe
```

Keep the TXT files in the same folder as the executable so file reading and writing works correctly.
