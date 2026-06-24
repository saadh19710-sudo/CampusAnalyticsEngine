#include "grades.h"
#include "attendance.h"
#include "course_ops.h"
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <sstream>

using namespace std;

const string GRADE_FILE = "grades.txt";
const string GRADE_HEADER = "roll,course_code,semester,quiz,assignment,mid,final,total,grade";

void prepareGradeFile()
{
    ifstream in(GRADE_FILE.c_str());
    if (in)
    {
        in.close();
        return;
    }

    ofstream out(GRADE_FILE.c_str());
    out << GRADE_HEADER << endl;
    out.close();
}

string toFixedString(double value)
{
    stringstream ss;
    ss << fixed << setprecision(2) << value;
    return ss.str();
}

double bestThreeOfFive(double quizzes[], int n)
{
    if (n <= 0)
    {
        return 0.0;
    }
    if (n < 3)
    {
        double sum = 0.0;
        for (int i = 0; i < n; i++)
        {
            sum += quizzes[i];
        }
        return sum / n;
    }

    int low1 = 0, low2 = 1;
    if (quizzes[low2] < quizzes[low1])
    {
        int temp = low1;
        low1 = low2;
        low2 = temp;
    }

    for (int i = 2; i < n; i++)
    {
        if (quizzes[i] < quizzes[low1])
        {
            low2 = low1;
            low1 = i;
        }
        else if (quizzes[i] < quizzes[low2])
        {
            low2 = i;
        }
    }

    double sum = 0.0;
    int used = 0;
    for (int i = 0; i < n; i++)
    {
        if (i != low1 && i != low2)
        {
            sum += quizzes[i];
            used++;
        }
    }

    return sum / used;
}

double computeWeightedTotal(double quiz, double asgn, double mid, double finalMarks)
{
    return quiz * 0.10 + asgn * 0.10 + mid * 0.30 + finalMarks * 0.50;
}

string getLetterGrade(double total)
{
    if (total >= 85) return "A";
    if (total >= 80) return "B+";
    if (total >= 70) return "B";
    if (total >= 65) return "C+";
    if (total >= 60) return "C";
    if (total >= 50) return "D";
    return "F";
}

string applyAttendancePenalty(string roll, string courseCode, string grade)
{
    if (getAttendancePct(roll, courseCode) < 75.0)
    {
        return "F";
    }
    return grade;
}

bool enterMarks(string roll, string courseCode, string semester)
{
    prepareGradeFile();

    double quizzes[5], assignments[5], mid, finalMarks;
    double asgnSum = 0.0;
    int quizCount = 5, asgnCount = 0;

    for (int i = 0; i < quizCount; i++)
    {
        do
        {
            cout << "Quiz " << i + 1 << " out of 10: ";
            cin >> quizzes[i];
        } while (quizzes[i] < 0 || quizzes[i] > 10);
        quizzes[i] = quizzes[i] * 10.0;
    }

    cout << "How many assignments (1-5): ";
    cin >> asgnCount;
    if (asgnCount < 1) asgnCount = 1;
    if (asgnCount > 5) asgnCount = 5;

    for (int i = 0; i < asgnCount; i++)
    {
        do
        {
            cout << "Assignment " << i + 1 << " out of 10: ";
            cin >> assignments[i];
        } while (assignments[i] < 0 || assignments[i] > 10);
        asgnSum += assignments[i] * 10.0;
    }

    do
    {
        cout << "Mid marks out of 40: ";
        cin >> mid;
    } while (mid < 0 || mid > 40);
    mid = (mid / 40.0) * 100.0;

    do
    {
        cout << "Final marks out of 60: ";
        cin >> finalMarks;
    } while (finalMarks < 0 || finalMarks > 60);
    finalMarks = (finalMarks / 60.0) * 100.0;

    double quizAvg = bestThreeOfFive(quizzes, quizCount);
    double asgnAvg = asgnSum / asgnCount;
    double total = computeWeightedTotal(quizAvg, asgnAvg, mid, finalMarks);
    string grade = applyAttendancePenalty(roll, courseCode, getLetterGrade(total));

    string row[MAX_COLS];
    row[0] = roll;
    row[1] = courseCode;
    row[2] = semester;
    row[3] = toFixedString(quizAvg);
    row[4] = toFixedString(asgnAvg);
    row[5] = toFixedString(mid);
    row[6] = toFixedString(finalMarks);
    row[7] = toFixedString(total);
    row[8] = grade;
    appendTXT(GRADE_FILE, row, 9);

    return true;
}

double gradePoint(string grade)
{
    if (grade == "A") return 4.0;
    if (grade == "B+") return 3.5;
    if (grade == "B") return 3.0;
    if (grade == "C+") return 2.5;
    if (grade == "C") return 2.0;
    if (grade == "D") return 1.0;
    return 0.0;
}

double computeGPA(string roll, string semester)
{
    string data[MAX_ROWS][MAX_COLS];
    int rows = 0, cols = 0, credits = 0;
    double totalPoints = 0.0;
    readTXT(GRADE_FILE, data, rows, cols);

    for (int i = 0; i < rows; i++)
    {
        if (data[i][0] == roll && data[i][2] == semester)
        {
            int cr = getCourseCredits(data[i][1]);
            credits += cr;
            totalPoints += gradePoint(data[i][8]) * cr;
        }
    }

    if (credits == 0)
    {
        return 0.0;
    }
    return totalPoints / credits;
}

void computeClassState(string courseCode, double &highest, double &lowest, double &mean, double &median)
{
    string data[MAX_ROWS][MAX_COLS];
    double totals[MAX_ROWS];
    int rows = 0, cols = 0, count = 0;
    readTXT(GRADE_FILE, data, rows, cols);

    for (int i = 0; i < rows; i++)
    {
        if (data[i][1] == courseCode)
        {
            totals[count] = atof(data[i][7].c_str());
            count++;
        }
    }

    if (count == 0)
    {
        highest = lowest = mean = median = 0.0;
        return;
    }

    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (totals[j] > totals[j + 1])
            {
                double temp = totals[j];
                totals[j] = totals[j + 1];
                totals[j + 1] = temp;
            }
        }
    }

    lowest = totals[0];
    highest = totals[count - 1];
    double sum = 0.0;
    for (int i = 0; i < count; i++) sum += totals[i];
    mean = sum / count;

    if (count % 2 == 1)
    {
        median = totals[count / 2];
    }
    else
    {
        median = (totals[count / 2 - 1] + totals[count / 2]) / 2.0;
    }
}
