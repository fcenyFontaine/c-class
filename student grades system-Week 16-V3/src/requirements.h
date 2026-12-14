#ifndef REQUIREMENTS_H_
#define REQUIREMENTS_H_

#include "data.h"

bool studentLogin(int & index);
void studentChangePassword(int index);
void studentViewLoginRecords(int index);

void studentShowProfile(int index);
void studentShowMyScores(int index);
void studentShowStudyStats(int index);
void studentExportScores(int index);

bool teacherLogin(int & index);
void teacherChangePassword(int index);

void teacherShowStudentList(int index);
void teacherSearchStudent(int index);
void teacherEditStudentPhone(int index);

void teacherInputScore(int index);
void teacherShowRank(int index);
void teacherShowClassStats(int index);
void teacherExportAll(int index);

bool adminLogin();
void adminShowAllAccounts();
void adminAddStudent();
void adminAddTeacher();
void adminRemoveStudent();
void adminRemoveTeacher();
void adminToggleAccount();
void adminResetPassword();

void adminDataMenu();

const int ACTION_VIEW = 1;           // 查看数据
const int ACTION_INPUT_SCORE = 2;    // 录入 / 修改成绩
const int ACTION_MANAGE_ACCOUNT = 3; // 管理账号
const int ACTION_EXPORT = 4;         // 导出数据

bool checkPermission(Role role, int action);
bool requestAction(Role role, int action, const std::string & actionName);
void showPermissionTable();
int getDenyCount();

void adminImportScores();                    // 进阶1：批量导入成绩
void showScoreChart();                       // 进阶2：成绩分布统计

void logOperation(Role role, const std::string & account, const std::string & action);  // 进阶3
void showOperationLog();
void searchOperationLog();
void exportOperationLog();
void clearOperationLog();
int getOperationLogCount();
void adminLogMenu();

#endif
