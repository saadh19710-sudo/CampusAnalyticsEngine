#include "student_ops.h"
#include <iostream>
#include <iomanip>
#include <sstream>

using namespace std;

const string STUDENT_FILE = "students.txt";
const string STUDENT_HEADER = "roll,name,dept,cgpa,status";

bool isDigitChar(char ch)
{
    return ch >= '0' && ch <= '9';
}

bool isValidRoll(string roll)
{
    if (roll.length() != 11)
    {
        return false;
    }
    if (roll.substr(0, 5) != "BSAI-")
    {
        return false;
    }
    if (roll[7] != '-')
    {
        return false;
    }
    return isDigitChar(roll[5]) && isDigitChar(roll[6]) &&
           isDigitChar(roll[8]) && isDigitChar(roll[9]) && isDigitChar(roll[10]);
}

bool isValidName(string name)
{
    if (name.length() == 0)
    {
        return false;
    }

    for (int i = 0; i < (int)name.length(); i++)
    {
        if (isDigitChar(name[i]))
        {
            return false;
        }
    }

    return true;
}

string doubleToString(double value)
{
    stringstream ss;
    ss << fixed << setprecision(2) << value;
    return ss.str();
}

bool addStudent(string roll, string name, string dept, double cgpa)
{
    if (!isValidRoll(roll) || !isValidName(name) || cgpa < 0.0 || cgpa > 4.0)
    {
        return false;
    }

    if (rowExists(STUDENT_FILE, 0, roll))
    {
        return false;
    }

    string row[MAX_COLS];
    row[0] = roll;
    row[1] = name;
    row[2] = dept;
    row[3] = doubleToString(cgpa);
    row[4] = "active";

    return appendTXT(STUDENT_FILE, row, 5);
}

bool searchByRoll(string roll, string result[])
{
    int cols = 0;
    return findRow(STUDENT_FILE, 0, roll, result, cols);
}

int searchByName(string namePart, string results[][MAX_COLS])
{
    string data[MAX_ROWS][MAX_COLS];
    int rows = 0, cols = 0, found = 0;
    readTXT(STUDENT_FILE, data, rows, cols);

    for (int i = 0; i < rows; i++)
    {
        if (data[i][1].find(namePart) != string::npos)
        {
            for (int j = 0; j < cols; j++)
            {
                results[found][j] = data[i][j];
            }
            found++;
        }
    }

    return found;
}

bool updateStudent(string roll, int fieldIndex, string newValue)
{
    if (fieldIndex <= 0 || fieldIndex >= 5)
    {
        return false;
    }

    string data[MAX_ROWS][MAX_COLS];
    int rows = 0, cols = 0;
    readTXT(STUDENT_FILE, data, rows, cols);

    for (int i = 0; i < rows; i++)
    {
        if (data[i][0] == roll)
        {
            data[i][fieldIndex] = newValue;
            return writeTXT(STUDENT_FILE, STUDENT_HEADER, data, rows, 5);
        }
    }

    return false;
}

bool softDelete(string roll)
{
    return updateStudent(roll, 4, "inactive");
}

bool isActiveStudent(string roll)
{
    string row[MAX_COLS];
    if (!searchByRoll(roll, row))
    {
        return false;
    }
    return row[4] == "active";
}

int listActiveStudents(string results[][MAX_COLS])
{
    string data[MAX_ROWS][MAX_COLS];
    int rows = 0, cols = 0, count = 0;
    readTXT(STUDENT_FILE, data, rows, cols);

    for (int i = 0; i < rows; i++)
    {
        if (data[i][4] == "active")
        {
            for (int j = 0; j < 5; j++)
            {
                results[count][j] = data[i][j];
            }
            count++;
        }
    }

    for (int i = 0; i < count - 1; i++)
    {
        int smallest = i;
        for (int j = i + 1; j < count; j++)
        {
            if (results[j][0] < results[smallest][0])
            {
                smallest = j;
            }
        }
        for (int c = 0; c < 5; c++)
        {
            string temp = results[i][c];
            results[i][c] = results[smallest][c];
            results[smallest][c] = temp;
        }
    }

    return count;
}

void printStudentRow(string row[])
{
    cout << left << setw(12) << row[0]
         << setw(24) << row[1]
         << setw(10) << row[2]
         << setw(8) << row[3]
         << setw(10) << row[4] << endl;
}

void searchAsYouType()
{
    string typed = "";
    char ch;

    cout << "Type name prefix. Enter # to stop." << endl;

    while (true)
    {
        cout << "Next character: ";
        cin >> ch;

        if (ch == '#')
        {
            break;
        }

        typed += ch;
        string all[MAX_ROWS][MAX_COLS];
        int count = listActiveStudents(all);

        cout << "\nMatches for \"" << typed << "\":" << endl;
        cout << left << setw(12) << "Roll" << setw(24) << "Name"
             << setw(10) << "Dept" << setw(8) << "CGPA" << setw(10) << "Status" << endl;

        for (int i = 0; i < count; i++)
        {
            if (all[i][1].length() >= typed.length() && all[i][1].substr(0, typed.length()) == typed)
            {
                printStudentRow(all[i]);
            }
        }
    }
}
