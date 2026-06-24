#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <string>

const int MAX_ROWS = 500;
const int MAX_COLS = 12;
const int MAX_TEXT = 80;

bool readTXT(std::string filename, std::string data[][MAX_COLS], int &rows, int &cols);
bool writeTXT(std::string filename, std::string header, std::string data[][MAX_COLS], int rows, int cols);
bool appendTXT(std::string filename, std::string row[], int cols);
bool findRow(std::string filename, int colIndex, std::string value, std::string result[], int &cols);
bool rowExists(std::string filename, int colIndex, std::string value);
std::string makeCSVRow(std::string row[], int cols);
void splitCSVLine(std::string line, std::string fields[], int &cols);

#endif
