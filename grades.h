#ifndef GRADES_H
#define GRADES_H

#include <string>
#include "filehandler.h"

bool enterMarks(std::string roll, std::string courseCode, std::string semester);
double bestThreeOfFive(double quizzes[], int n);
double computeWeightedTotal(double quiz, double asgn, double mid, double finalMarks);
std::string getLetterGrade(double total);
double gradePoint(std::string grade);
double computeGPA(std::string roll, std::string semester);
void computeClassState(std::string courseCode, double &highest, double &lowest, double &mean, double &median);
std::string applyAttendancePenalty(std::string roll, std::string courseCode, std::string grade);

#endif
