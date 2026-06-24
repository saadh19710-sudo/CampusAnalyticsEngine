#ifndef STUDENT_OPS_H
#define STUDENT_OPS_H

#include <string>
#include "filehandler.h"

bool isValidRoll(std::string roll);
bool isValidName(std::string name);
bool addStudent(std::string roll, std::string name, std::string dept, double cgpa);
bool searchByRoll(std::string roll, std::string result[]);
int searchByName(std::string namePart, std::string results[][MAX_COLS]);
bool updateStudent(std::string roll, int fieldIndex, std::string newValue);
bool softDelete(std::string roll);
int listActiveStudents(std::string results[][MAX_COLS]);
bool isActiveStudent(std::string roll);
void printStudentRow(std::string row[]);
void searchAsYouType();

#endif
