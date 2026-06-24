#ifndef COURSE_OPS_H
#define COURSE_OPS_H

#include <string>
#include "filehandler.h"

int enrollStudent(std::string roll, std::string courseCode, std::string semester);
bool dropCourse(std::string roll, std::string courseCode, std::string semester);
int getCreditLoad(std::string roll, std::string semester);
bool checkPrerequisite(std::string roll, std::string courseCode);
int listEnrolledStudents(std::string courseCode, std::string semester, std::string results[][MAX_COLS]);
int getCourseCredits(std::string courseCode);
bool courseExists(std::string courseCode);
void explainEnrollResult(int code);

#endif
