#include <iostream>
#include <iomanip>
#include "student_ops.h"
#include "course_ops.h"
#include "attendance.h"
#include "grades.h"
#include "fee_tracker.h"
#include "reports.h"

using namespace std;

void pauseScreen()
{
    cout << "\nPress ENTER to continue...";
    cin.ignore();
    cin.get();
}

void studentMenu()
{
    int choice;
    do
    {
        cout << "\n--- Student Menu ---" << endl;
        cout << "1. Add student" << endl;
        cout << "2. Search by roll" << endl;
        cout << "3. Search by name" << endl;
        cout << "4. Update student field" << endl;
        cout << "5. Soft delete student" << endl;
        cout << "6. List active students" << endl;
        cout << "7. Search as you type" << endl;
        cout << "0. Back" << endl;
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1)
        {
            string roll, name, dept;
            double cgpa;
            cout << "Roll (BSAI-YY-XXX): ";
            cin >> roll;
            cin.ignore();
            cout << "Name: ";
            getline(cin, name);
            cout << "Department: ";
            cin >> dept;
            cout << "CGPA: ";
            cin >> cgpa;
            cout << (addStudent(roll, name, dept, cgpa) ? "Added." : "Could not add.") << endl;
        }
        else if (choice == 2)
        {
            string roll, row[MAX_COLS];
            cout << "Roll: ";
            cin >> roll;
            if (searchByRoll(roll, row)) printStudentRow(row);
            else cout << "Student not found." << endl;
        }
        else if (choice == 3)
        {
            string part;
            string results[MAX_ROWS][MAX_COLS];
            cout << "Name contains: ";
            cin >> part;
            int count = searchByName(part, results);
            for (int i = 0; i < count; i++) printStudentRow(results[i]);
        }
        else if (choice == 4)
        {
            string roll, value;
            int field;
            cout << "Roll: ";
            cin >> roll;
            cout << "Field 1=name, 2=dept, 3=cgpa, 4=status: ";
            cin >> field;
            cin.ignore();
            cout << "New value: ";
            getline(cin, value);
            cout << (updateStudent(roll, field, value) ? "Updated." : "Update failed.") << endl;
        }
        else if (choice == 5)
        {
            string roll;
            cout << "Roll: ";
            cin >> roll;
            cout << (softDelete(roll) ? "Student set inactive." : "Student not found.") << endl;
        }
        else if (choice == 6)
        {
            string students[MAX_ROWS][MAX_COLS];
            int count = listActiveStudents(students);
            for (int i = 0; i < count; i++) printStudentRow(students[i]);
        }
        else if (choice == 7)
        {
            searchAsYouType();
        }
    } while (choice != 0);
}

void courseMenu()
{
    int choice;
    do
    {
        cout << "\n--- Course Menu ---" << endl;
        cout << "1. Enroll student" << endl;
        cout << "2. Drop course" << endl;
        cout << "3. Credit load" << endl;
        cout << "4. List enrolled students" << endl;
        cout << "0. Back" << endl;
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1)
        {
            string roll, course, sem;
            cout << "Roll: "; cin >> roll;
            cout << "Course code: "; cin >> course;
            cout << "Semester: "; cin >> sem;
            explainEnrollResult(enrollStudent(roll, course, sem));
        }
        else if (choice == 2)
        {
            string roll, course, sem;
            cout << "Roll: "; cin >> roll;
            cout << "Course code: "; cin >> course;
            cout << "Semester: "; cin >> sem;
            cout << (dropCourse(roll, course, sem) ? "Dropped." : "Drop not allowed.") << endl;
        }
        else if (choice == 3)
        {
            string roll, sem;
            cout << "Roll: "; cin >> roll;
            cout << "Semester: "; cin >> sem;
            cout << "Credit load: " << getCreditLoad(roll, sem) << endl;
        }
        else if (choice == 4)
        {
            string course, sem, results[MAX_ROWS][MAX_COLS];
            cout << "Course: "; cin >> course;
            cout << "Semester: "; cin >> sem;
            int count = listEnrolledStudents(course, sem, results);
            for (int i = 0; i < count; i++) printStudentRow(results[i]);
        }
    } while (choice != 0);
}

void academicMenu()
{
    int choice;
    do
    {
        cout << "\n--- Attendance and Grades Menu ---" << endl;
        cout << "1. Mark attendance" << endl;
        cout << "2. Attendance percentage" << endl;
        cout << "3. Undo last attendance session" << endl;
        cout << "4. Print daily sheet" << endl;
        cout << "5. Enter marks" << endl;
        cout << "6. Compute GPA" << endl;
        cout << "0. Back" << endl;
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1)
        {
            string course, sem, date;
            cout << "Course: "; cin >> course;
            cout << "Semester: "; cin >> sem;
            cout << "Date DD-MM-YYYY: "; cin >> date;
            markAttendance(course, sem, date);
        }
        else if (choice == 2)
        {
            string roll, course;
            cout << "Roll: "; cin >> roll;
            cout << "Course: "; cin >> course;
            cout << fixed << setprecision(2) << getAttendancePct(roll, course) << "%" << endl;
        }
        else if (choice == 3)
        {
            cout << (undoLastSession() ? "Undo completed." : "No backup available.") << endl;
        }
        else if (choice == 4)
        {
            string course, date;
            cout << "Course: "; cin >> course;
            cout << "Date: "; cin >> date;
            printDailySheet(course, date);
        }
        else if (choice == 5)
        {
            string roll, course, sem;
            cout << "Roll: "; cin >> roll;
            cout << "Course: "; cin >> course;
            cout << "Semester: "; cin >> sem;
            enterMarks(roll, course, sem);
        }
        else if (choice == 6)
        {
            string roll, sem;
            cout << "Roll: "; cin >> roll;
            cout << "Semester: "; cin >> sem;
            cout << fixed << setprecision(2) << computeGPA(roll, sem) << endl;
        }
    } while (choice != 0);
}

void feeMenu()
{
    int choice;
    do
    {
        cout << "\n--- Fee Menu ---" << endl;
        cout << "1. Record payment" << endl;
        cout << "2. Generate receipt" << endl;
        cout << "3. Fee defaulters" << endl;
        cout << "0. Back" << endl;
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1)
        {
            string roll, sem, date;
            double amount;
            cout << "Roll: "; cin >> roll;
            cout << "Semester: "; cin >> sem;
            cout << "Amount: "; cin >> amount;
            cout << "Paid date DD-MM-YYYY: "; cin >> date;
            cout << (recordPayment(roll, sem, amount, date) ? "Payment saved." : "Payment failed.") << endl;
        }
        else if (choice == 2)
        {
            string roll, sem;
            cout << "Roll: "; cin >> roll;
            cout << "Semester: "; cin >> sem;
            generateReceipt(roll, sem);
        }
        else if (choice == 3)
        {
            string today;
            cout << "Today DD-MM-YYYY: "; cin >> today;
            printFeeDefaulters(today);
        }
    } while (choice != 0);
}

void reportsMenu()
{
    int choice;
    do
    {
        cout << "\n--- Reports Menu ---" << endl;
        cout << "1. Merit list" << endl;
        cout << "2. Attendance defaulters" << endl;
        cout << "3. Semester result" << endl;
        cout << "4. Department summary" << endl;
        cout << "5. Export merit report" << endl;
        cout << "0. Back" << endl;
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) printMeritList();
        else if (choice == 2)
        {
            string course, sem;
            cout << "Course: "; cin >> course;
            cout << "Semester: "; cin >> sem;
            printAttendanceDefaulters(course, sem);
        }
        else if (choice == 3)
        {
            string sem;
            cout << "Semester: "; cin >> sem;
            printSemesterResult(sem);
        }
        else if (choice == 4) printDepartmentSummary();
        else if (choice == 5) exportReportToFile(1);
    } while (choice != 0);
}

int main()
{
    int choice;

    do
    {
        cout << "\n===============================" << endl;
        cout << " Campus Analytics Engine" << endl;
        cout << "===============================" << endl;
        cout << "1. Student Operations" << endl;
        cout << "2. Course Operations" << endl;
        cout << "3. Attendance and Grades" << endl;
        cout << "4. Fee Tracker" << endl;
        cout << "5. Reports" << endl;
        cout << "0. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) studentMenu();
        else if (choice == 2) courseMenu();
        else if (choice == 3) academicMenu();
        else if (choice == 4) feeMenu();
        else if (choice == 5) reportsMenu();

    } while (choice != 0);

    cout << "Program ended." << endl;
    return 0;
}
