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

void teacherShowRank(int index);

bool adminLogin();
void adminShowAllAccounts();
void adminAddStudent();
void adminAddTeacher();
void adminRemoveStudent();
void adminRemoveTeacher();
void adminToggleAccount();
void adminResetPassword();

// 操作编号：和权限表的列一一对应
const int ACTION_VIEW = 1;           // 查看数据
const int ACTION_INPUT_SCORE = 2;    // 录入 / 修改成绩
const int ACTION_MANAGE_ACCOUNT = 3; // 管理账号
const int ACTION_EXPORT = 4;         // 导出数据（后续版本实现）

bool checkPermission(Role role, int action);                        // 查权限表
bool requestAction(Role role, int action, const std::string & actionName);  // 敏感操作统一入口
void showPermissionTable();                                         // 打印权限表
int getDenyCount();                                                 // 已拦截的越权次数

#endif
