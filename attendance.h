#ifndef ATTENDANCE_H
#define ATTENDANCE_H

#include <string>
#include "filehandler.h"

bool markAttendance(std::string courseCode, std::string semester, std::string date);
double getAttendancePct(std::string roll, std::string courseCode);
int getShortageList(std::string courseCode, std::string semester, std::string results[][MAX_COLS]);
bool undoLastSession();
void printDailySheet(std::string courseCode, std::string date);

#endif
