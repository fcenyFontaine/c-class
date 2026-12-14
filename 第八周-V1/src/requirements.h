#ifndef REQUIREMENTS_H_
#define REQUIREMENTS_H_

#include "data.h"

bool studentLogin(int & index);
void studentChangePassword(int index);
void studentViewLoginRecords(int index);

void studentShowProfile(int index);

void studentShowMyScores(int index);

bool teacherLogin(int & index);
void teacherChangePassword(int index);

void teacherShowStudentList(int index);
void teacherSearchStudent(int index);
void teacherEditStudentPhone(int index);

void teacherInputScore(int index);

#endif
