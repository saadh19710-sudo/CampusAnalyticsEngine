#include "fee_tracker.h"
#include "student_ops.h"
#include <cstdlib>
#include <iostream>
#include <iomanip>
#include <sstream>

using namespace std;

const string FEE_FILE = "fees.txt";
const string FEE_HEADER = "roll,semester,amount_due,amount_paid,due_date,paid_date";

bool isDateDigit(char ch)
{
    return ch >= '0' && ch <= '9';
}

bool isValidDate(string date)
{
    if (date.length() != 10 || date[2] != '-' || date[5] != '-')
    {
        return false;
    }

    for (int i = 0; i < 10; i++)
    {
        if (i != 2 && i != 5 && !isDateDigit(date[i]))
        {
            return false;
        }
    }

    int day = atoi(date.substr(0, 2).c_str());
    int month = atoi(date.substr(3, 2).c_str());
    int year = atoi(date.substr(6, 4).c_str());

    if (year < 2000 || month < 1 || month > 12 || day < 1)
    {
        return false;
    }

    int daysInMonth[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if ((year % 400 == 0) || (year % 4 == 0 && year % 100 != 0))
    {
        daysInMonth[1] = 29;
    }

    return day <= daysInMonth[month - 1];
}

int totalDays(string date)
{
    int day = atoi(date.substr(0, 2).c_str());
    int month = atoi(date.substr(3, 2).c_str());
    int year = atoi(date.substr(6, 4).c_str());
    int daysInMonth[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    int total = day;

    for (int y = 0; y < year; y++)
    {
        total += 365;
        if ((y % 400 == 0) || (y % 4 == 0 && y % 100 != 0))
        {
            total++;
        }
    }

    if ((year % 400 == 0) || (year % 4 == 0 && year % 100 != 0))
    {
        daysInMonth[1] = 29;
    }

    for (int m = 0; m < month - 1; m++)
    {
        total += daysInMonth[m];
    }

    return total;
}

int daysBetween(string date1, string date2)
{
    if (!isValidDate(date1) || !isValidDate(date2))
    {
        return 0;
    }
    return totalDays(date2) - totalDays(date1);
}

string moneyString(double value)
{
    stringstream ss;
    ss << fixed << setprecision(2) << value;
    return ss.str();
}

bool recordPayment(string roll, string semester, double amount, string paidDate)
{
    if (!isValidDate(paidDate))
    {
        return false;
    }

    string data[MAX_ROWS][MAX_COLS];
    int rows = 0, cols = 0;
    readTXT(FEE_FILE, data, rows, cols);

    for (int i = 0; i < rows; i++)
    {
        if (data[i][0] == roll && data[i][1] == semester)
        {
            double paid = atof(data[i][3].c_str());
            paid += amount;
            data[i][3] = moneyString(paid);
            data[i][5] = paidDate;
            return writeTXT(FEE_FILE, FEE_HEADER, data, rows, 6);
        }
    }

    return false;
}

double computeLateFine(string roll, string semester)
{
    string data[MAX_ROWS][MAX_COLS];
    int rows = 0, cols = 0;
    readTXT(FEE_FILE, data, rows, cols);

    for (int i = 0; i < rows; i++)
    {
        if (data[i][0] == roll && data[i][1] == semester)
        {
            int lateDays = daysBetween(data[i][4], data[i][5]);
            if (lateDays <= 0)
            {
                return 0.0;
            }
            int weeks = lateDays / 7;
            double due = atof(data[i][2].c_str());
            return due * 0.02 * weeks;
        }
    }

    return 0.0;
}

void generateReceipt(string roll, string semester)
{
    string data[MAX_ROWS][MAX_COLS];
    int rows = 0, cols = 0;
    readTXT(FEE_FILE, data, rows, cols);

    for (int i = 0; i < rows; i++)
    {
        if (data[i][0] == roll && data[i][1] == semester)
        {
            double due = atof(data[i][2].c_str());
            double paid = atof(data[i][3].c_str());
            double fine = computeLateFine(roll, semester);

            cout << setfill('=') << setw(42) << "=" << setfill(' ') << endl;
            cout << "FEE RECEIPT" << endl;
            cout << left << setw(20) << "Roll:" << roll << endl;
            cout << left << setw(20) << "Semester:" << semester << endl;
            cout << left << setw(20) << "Tuition Due:" << due << endl;
            cout << left << setw(20) << "Late Fine:" << fine << endl;
            cout << left << setw(20) << "Total:" << due + fine << endl;
            cout << left << setw(20) << "Paid:" << paid << endl;
            cout << left << setw(20) << "Balance:" << (due + fine - paid) << endl;
            cout << setfill('=') << setw(42) << "=" << setfill(' ') << endl;
            return;
        }
    }

    cout << "Fee record not found." << endl;
}

int getDefaulters(string today, string results[][MAX_COLS])
{
    string data[MAX_ROWS][MAX_COLS];
    int rows = 0, cols = 0, count = 0;
    readTXT(FEE_FILE, data, rows, cols);

    for (int i = 0; i < rows; i++)
    {
        double due = atof(data[i][2].c_str());
        double paid = atof(data[i][3].c_str());
        if (due > paid && daysBetween(data[i][4], today) > 0)
        {
            for (int j = 0; j < 6; j++)
            {
                results[count][j] = data[i][j];
            }
            results[count][6] = moneyString(due - paid);
            count++;
        }
    }

    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (atof(results[j][6].c_str()) < atof(results[j + 1][6].c_str()))
            {
                for (int c = 0; c < 7; c++)
                {
                    string temp = results[j][c];
                    results[j][c] = results[j + 1][c];
                    results[j + 1][c] = temp;
                }
            }
        }
    }

    return count;
}
