#ifndef REPORTS_H
#define REPORTS_H

#include <string>

void printMeritList();
void printAttendanceDefaulters(std::string courseCode, std::string semester);
void printFeeDefaulters(std::string today);
void printSemesterResult(std::string semester);
void printDepartmentSummary();
void exportReportToFile(int choice);

#endif
