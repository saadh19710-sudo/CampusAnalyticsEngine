#include "reports.h"
#include "student_ops.h"
#include "attendance.h"
#include "fee_tracker.h"
#include "grades.h"
#include "filehandler.h"
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

void printMeritList()
{
    string students[MAX_ROWS][MAX_COLS];
    int count = listActiveStudents(students);

    for (int i = 0; i < count - 1; i++)
    {
        int best = i;
        for (int j = i + 1; j < count; j++)
        {
            if (atof(students[j][3].c_str()) > atof(students[best][3].c_str()))
            {
                best = j;
            }
        }
        for (int c = 0; c < 5; c++)
        {
            string temp = students[i][c];
            students[i][c] = students[best][c];
            students[best][c] = temp;
        }
    }

    cout << left << setw(6) << "Rank" << setw(12) << "Roll" << setw(24) << "Name"
         << setw(10) << "Dept" << setw(8) << "CGPA" << endl;

    for (int i = 0; i < count; i++)
    {
        cout << left << setw(6) << i + 1 << setw(12) << students[i][0]
             << setw(24) << students[i][1] << setw(10) << students[i][2]
             << setw(8) << students[i][3] << endl;
    }
}

void printAttendanceDefaulters(string courseCode, string semester)
{
    string results[MAX_ROWS][MAX_COLS];
    int count = getShortageList(courseCode, semester, results);

    cout << left << setw(12) << "Roll" << setw(24) << "Name"
         << setw(12) << "Course" << setw(10) << "Percent" << endl;

    for (int i = 0; i < count; i++)
    {
        cout << left << setw(12) << results[i][0] << setw(24) << results[i][1]
             << setw(12) << courseCode << setw(10) << fixed << setprecision(2)
             << getAttendancePct(results[i][0], courseCode) << endl;
    }
}

void printFeeDefaulters(string today)
{
    string results[MAX_ROWS][MAX_COLS];
    int count = getDefaulters(today, results);

    cout << left << setw(12) << "Roll" << setw(10) << "Sem"
         << setw(14) << "Outstanding" << setw(14) << "Due Date"
         << setw(14) << "Weeks Late" << endl;

    for (int i = 0; i < count; i++)
    {
        int weeks = daysBetween(results[i][4], today) / 7;
        cout << left << setw(12) << results[i][0] << setw(10) << results[i][1]
             << setw(14) << results[i][6] << setw(14) << results[i][4]
             << setw(14) << weeks << endl;
    }
}

void printSemesterResult(string semester)
{
    string grades[MAX_ROWS][MAX_COLS];
    int rows = 0, cols = 0;
    readTXT("grades.txt", grades, rows, cols);

    cout << "+------------+------------+----------+----------+-------+" << endl;
    cout << "| Roll       | Course     | Total    | Grade    | GPA   |" << endl;
    cout << "+------------+------------+----------+----------+-------+" << endl;

    for (int i = 0; i < rows; i++)
    {
        if (grades[i][2] == semester)
        {
            cout << "| " << left << setw(10) << grades[i][0]
                 << " | " << setw(10) << grades[i][1]
                 << " | " << setw(8) << grades[i][7]
                 << " | " << setw(8) << grades[i][8]
                 << " | " << setw(5) << fixed << setprecision(2) << computeGPA(grades[i][0], semester)
                 << " |" << endl;
        }
    }

    cout << "+------------+------------+----------+----------+-------+" << endl;
}

void printDepartmentSummary()
{
    string students[MAX_ROWS][MAX_COLS];
    string deptNames[MAX_ROWS];
    int deptCounts[MAX_ROWS];
    double cgpaSums[MAX_ROWS];
    int count = listActiveStudents(students);
    int deptTotal = 0;

    for (int i = 0; i < MAX_ROWS; i++)
    {
        deptCounts[i] = 0;
        cgpaSums[i] = 0.0;
    }

    for (int i = 0; i < count; i++)
    {
        int index = -1;
        for (int d = 0; d < deptTotal; d++)
        {
            if (deptNames[d] == students[i][2])
            {
                index = d;
            }
        }

        if (index == -1)
        {
            index = deptTotal;
            deptNames[deptTotal] = students[i][2];
            deptTotal++;
        }

        deptCounts[index]++;
        cgpaSums[index] += atof(students[i][3].c_str());
    }

    cout << left << setw(12) << "Dept" << setw(10) << "Count"
         << setw(12) << "Avg CGPA" << setw(12) << "Pass Rate" << endl;

    for (int i = 0; i < deptTotal; i++)
    {
        double avg = cgpaSums[i] / deptCounts[i];
        cout << left << setw(12) << deptNames[i] << setw(10) << deptCounts[i]
             << setw(12) << fixed << setprecision(2) << avg
             << setw(12) << "N/A" << endl;
    }
}

void exportReportToFile(int choice)
{
    ofstream out("exported_report.txt");
    streambuf *oldBuffer = cout.rdbuf(out.rdbuf());

    if (choice == 1)
    {
        printMeritList();
    }
    else if (choice == 2)
    {
        printDepartmentSummary();
    }
    else
    {
        cout << "Selected report is not configured for export." << endl;
    }

    cout.rdbuf(oldBuffer);
    out.close();
    cout << "Report exported to exported_report.txt" << endl;
}
