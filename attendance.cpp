#include "attendance.h"
#include "course_ops.h"
#include <iostream>
#include <iomanip>

using namespace std;

const string ATT_FILE = "attendance_log.txt";
const string ATT_HEADER = "roll,course_code,date,status";

string backupRows[MAX_ROWS][MAX_COLS];
int backupCount = 0;
bool backupReady = false;

bool validAttendanceStatus(string status)
{
    return status == "P" || status == "A" || status == "L";
}

bool markAttendance(string courseCode, string semester, string date)
{
    string current[MAX_ROWS][MAX_COLS];
    int rows = 0, cols = 0;
    readTXT(ATT_FILE, current, rows, cols);

    backupCount = rows;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            backupRows[i][j] = current[i][j];
        }
    }
    backupReady = true;

    string students[MAX_ROWS][MAX_COLS];
    int count = listEnrolledStudents(courseCode, semester, students);

    for (int i = 0; i < count; i++)
    {
        string status;
        do
        {
            cout << students[i][0] << " - " << students[i][1] << " (P/A/L): ";
            cin >> status;
        } while (!validAttendanceStatus(status));

        string row[MAX_COLS];
        row[0] = students[i][0];
        row[1] = courseCode;
        row[2] = date;
        row[3] = status;
        appendTXT(ATT_FILE, row, 4);
    }

    return true;
}

double getAttendancePct(string roll, string courseCode)
{
    string data[MAX_ROWS][MAX_COLS];
    int rows = 0, cols = 0, total = 0;
    double present = 0.0;
    readTXT(ATT_FILE, data, rows, cols);

    for (int i = 0; i < rows; i++)
    {
        if (data[i][0] == roll && data[i][1] == courseCode)
        {
            total++;
            if (data[i][3] == "P")
            {
                present += 1.0;
            }
            else if (data[i][3] == "L")
            {
                present += 0.5;
            }
        }
    }

    if (total == 0)
    {
        return 100.0;
    }
    return (present / total) * 100.0;
}

int getShortageList(string courseCode, string semester, string results[][MAX_COLS])
{
    string students[MAX_ROWS][MAX_COLS];
    int count = listEnrolledStudents(courseCode, semester, students);
    int shortage = 0;

    for (int i = 0; i < count; i++)
    {
        double pct = getAttendancePct(students[i][0], courseCode);
        if (pct < 75.0)
        {
            for (int j = 0; j < 5; j++)
            {
                results[shortage][j] = students[i][j];
            }
            shortage++;
        }
    }

    return shortage;
}

bool undoLastSession()
{
    if (!backupReady)
    {
        return false;
    }

    writeTXT(ATT_FILE, ATT_HEADER, backupRows, backupCount, 4);
    backupReady = false;
    return true;
}

void printDailySheet(string courseCode, string date)
{
    string data[MAX_ROWS][MAX_COLS];
    int rows = 0, cols = 0;
    readTXT(ATT_FILE, data, rows, cols);

    cout << left << setw(12) << "Roll" << setw(12) << "Course"
         << setw(14) << "Date" << setw(8) << "Status" << endl;

    for (int i = 0; i < rows; i++)
    {
        if (data[i][1] == courseCode && data[i][2] == date)
        {
            cout << left << setw(12) << data[i][0] << setw(12) << data[i][1]
                 << setw(14) << data[i][2] << setw(8) << data[i][3] << endl;
        }
    }
}
