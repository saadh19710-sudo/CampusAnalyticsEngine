#ifndef FEE_TRACKER_H
#define FEE_TRACKER_H

#include <string>
#include "filehandler.h"

bool isValidDate(std::string date);
bool recordPayment(std::string roll, std::string semester, double amount, std::string paidDate);
int daysBetween(std::string date1, std::string date2);
double computeLateFine(std::string roll, std::string semester);
void generateReceipt(std::string roll, std::string semester);
int getDefaulters(std::string today, std::string results[][MAX_COLS]);

#endif
