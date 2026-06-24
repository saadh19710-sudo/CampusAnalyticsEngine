#include "course_ops.h"
#include "student_ops.h"
#include <cstdlib>
#include <iostream>

using namespace std;

const string COURSE_FILE = "courses.txt";
const string ENROLL_FILE = "enrollments.txt";
const string ENROLL_HEADER = "roll,course_code,semester,status";

bool courseExists(string courseCode)
{
    return rowExists(COURSE_FILE, 0, courseCode);
}

int getCourseCredits(string courseCode)
{
    string row[MAX_COLS];
    int cols = 0;
    if (findRow(COURSE_FILE, 0, courseCode, row, cols))
    {
        return atoi(row[2].c_str());
    }
    return 0;
}

int countEnrolledInCourse(string courseCode, string semester)
{
    string data[MAX_ROWS][MAX_COLS];
    int rows = 0, cols = 0, count = 0;
    readTXT(ENROLL_FILE, data, rows, cols);

    for (int i = 0; i < rows; i++)
    {
        if (data[i][1] == courseCode && data[i][2] == semester && data[i][3] == "enrolled")
        {
            count++;
        }
    }

    return count;
}

bool checkPrerequisite(string roll, string courseCode)
{
    string course[MAX_COLS];
    int cols = 0;
    if (!findRow(COURSE_FILE, 0, courseCode, course, cols))
    {
        return false;
    }

    if (course[4] == "NONE")
    {
        return true;
    }

    string grades[MAX_ROWS][MAX_COLS];
    int rows = 0;
    readTXT("grades.txt", grades, rows, cols);

    for (int i = 0; i < rows; i++)
    {
        if (grades[i][0] == roll && grades[i][1] == course[4] && grades[i][8] != "F")
        {
            return true;
        }
    }

    return false;
}

int getCreditLoad(string roll, string semester)
{
    string data[MAX_ROWS][MAX_COLS];
    int rows = 0, cols = 0, total = 0;
    readTXT(ENROLL_FILE, data, rows, cols);

    for (int i = 0; i < rows; i++)
    {
        if (data[i][0] == roll && data[i][2] == semester && data[i][3] == "enrolled")
        {
            total += getCourseCredits(data[i][1]);
        }
    }

    return total;
}

int enrollStudent(string roll, string courseCode, string semester)
{
    if (!isActiveStudent(roll))
    {
        return 1;
    }
    if (!courseExists(courseCode))
    {
        return 2;
    }

    string course[MAX_COLS];
    int cols = 0;
    findRow(COURSE_FILE, 0, courseCode, course, cols);
    int seats = atoi(course[3].c_str());

    if (countEnrolledInCourse(courseCode, semester) >= seats)
    {
        return 3;
    }

    string enrollments[MAX_ROWS][MAX_COLS];
    int rows = 0;
    readTXT(ENROLL_FILE, enrollments, rows, cols);

    for (int i = 0; i < rows; i++)
    {
        if (enrollments[i][0] == roll && enrollments[i][1] == courseCode &&
            enrollments[i][2] == semester && enrollments[i][3] == "enrolled")
        {
            return 4;
        }
    }

    if (getCreditLoad(roll, semester) + getCourseCredits(courseCode) > 21)
    {
        return 5;
    }

    if (!checkPrerequisite(roll, courseCode))
    {
        return 6;
    }

    string row[MAX_COLS];
    row[0] = roll;
    row[1] = courseCode;
    row[2] = semester;
    row[3] = "enrolled";
    appendTXT(ENROLL_FILE, row, 4);
    return 0;
}

bool dropCourse(string roll, string courseCode, string semester)
{
    string att[MAX_ROWS][MAX_COLS];
    int rows = 0, cols = 0;
    readTXT("attendance_log.txt", att, rows, cols);

    for (int i = 0; i < rows; i++)
    {
        if (att[i][0] == roll && att[i][1] == courseCode)
        {
            return false;
        }
    }

    string data[MAX_ROWS][MAX_COLS];
    readTXT(ENROLL_FILE, data, rows, cols);

    for (int i = 0; i < rows; i++)
    {
        if (data[i][0] == roll && data[i][1] == courseCode && data[i][2] == semester)
        {
            data[i][3] = "dropped";
            return writeTXT(ENROLL_FILE, ENROLL_HEADER, data, rows, 4);
        }
    }

    return false;
}

int listEnrolledStudents(string courseCode, string semester, string results[][MAX_COLS])
{
    string enroll[MAX_ROWS][MAX_COLS];
    int rows = 0, cols = 0, count = 0;
    readTXT(ENROLL_FILE, enroll, rows, cols);

    for (int i = 0; i < rows; i++)
    {
        if (enroll[i][1] == courseCode && enroll[i][2] == semester && enroll[i][3] == "enrolled")
        {
            string student[MAX_COLS];
            if (searchByRoll(enroll[i][0], student) && student[4] == "active")
            {
                for (int j = 0; j < 5; j++)
                {
                    results[count][j] = student[j];
                }
                count++;
            }
        }
    }

    return count;
}

void explainEnrollResult(int code)
{
    if (code == 0) cout << "Enrollment successful." << endl;
    else if (code == 1) cout << "Student is missing or inactive." << endl;
    else if (code == 2) cout << "Course does not exist." << endl;
    else if (code == 3) cout << "No seats available." << endl;
    else if (code == 4) cout << "Student is already enrolled." << endl;
    else if (code == 5) cout << "Credit load exceeds 21 hours." << endl;
    else if (code == 6) cout << "Prerequisite is not passed." << endl;
}
