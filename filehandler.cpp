#include "filehandler.h"
#include <fstream>

using namespace std;

void splitCSVLine(string line, string fields[], int &cols)
{
    cols = 0;
    string current = "";
    bool inQuotes = false;

    for (int i = 0; i < (int)line.length(); i++)
    {
        char ch = line[i];

        if (ch == '"')
        {
            inQuotes = !inQuotes;
        }
        else if (ch == ',' && !inQuotes)
        {
            fields[cols] = current;
            cols++;
            current = "";
        }
        else
        {
            current += ch;
        }
    }

    fields[cols] = current;
    cols++;
}

string makeCSVRow(string row[], int cols)
{
    string line = "";

    for (int i = 0; i < cols; i++)
    {
        bool hasComma = false;
        for (int j = 0; j < (int)row[i].length(); j++)
        {
            if (row[i][j] == ',')
            {
                hasComma = true;
            }
        }

        if (hasComma)
        {
            line += "\"" + row[i] + "\"";
        }
        else
        {
            line += row[i];
        }

        if (i != cols - 1)
        {
            line += ",";
        }
    }

    return line;
}

bool readTXT(string filename, string data[][MAX_COLS], int &rows, int &cols)
{
    ifstream file(filename.c_str());
    rows = 0;
    cols = 0;

    if (!file)
    {
        return false;
    }

    string line;
    getline(file, line);

    while (getline(file, line) && rows < MAX_ROWS)
    {
        int currentCols = 0;
        splitCSVLine(line, data[rows], currentCols);
        if (currentCols > cols)
        {
            cols = currentCols;
        }
        rows++;
    }

    file.close();
    return true;
}

bool writeTXT(string filename, string header, string data[][MAX_COLS], int rows, int cols)
{
    ofstream file(filename.c_str());

    if (!file)
    {
        return false;
    }

    file << header << endl;

    for (int i = 0; i < rows; i++)
    {
        file << makeCSVRow(data[i], cols) << endl;
    }

    file.close();
    return true;
}

bool appendTXT(string filename, string row[], int cols)
{
    ofstream file(filename.c_str(), ios::app);

    if (!file)
    {
        return false;
    }

    file << makeCSVRow(row, cols) << endl;
    file.close();
    return true;
}

bool findRow(string filename, int colIndex, string value, string result[], int &cols)
{
    string data[MAX_ROWS][MAX_COLS];
    int rows = 0;

    if (!readTXT(filename, data, rows, cols))
    {
        return false;
    }

    for (int i = 0; i < rows; i++)
    {
        if (data[i][colIndex] == value)
        {
            for (int j = 0; j < cols; j++)
            {
                result[j] = data[i][j];
            }
            return true;
        }
    }

    return false;
}

bool rowExists(string filename, int colIndex, string value)
{
    string result[MAX_COLS];
    int cols = 0;
    return findRow(filename, colIndex, value, result, cols);
}
