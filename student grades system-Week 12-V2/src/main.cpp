#include <iostream>
#include <string>
#include "data.h"
#include "requirements.h"

using namespace std;

void showWelcome();
void studentMenu(int index);
void teacherMenu(int index);
void adminMenu();

int main() {
    initData();
    showWelcome();

    bool running = true;
    while (running) {
        cout << "\n请选择登录身份：" << endl;
        cout << "  1. 学生" << endl;
        cout << "  2. 教师（班主任）" << endl;
        cout << "  3. 超级管理员" << endl;
        cout << "  0. 退出系统" << endl;
        cout << "请选择：";

        int role = readChoice();
        if (role == 0) {
            running = false;
        }
        else if (role == 1) {
            int index = -1;
            if (studentLogin(index)) {
                studentMenu(index);
            }
        }
        else if (role == 2) {
            int index = -1;
            if (teacherLogin(index)) {
                teacherMenu(index);
            }
        }
        else if (role == 3) {
            if (adminLogin()) {
                adminMenu();
            }
        }
        else {
            cout << "输入无效，请输入 0~3 之间的数字。" << endl;
        }
    }

    cout << "程序结束，感谢使用！" << endl;
    return 0;
}

void showWelcome() {
    cout << "==========================================================" << endl;
    cout << "        学生成绩管理系统" << endl;
    cout << "==========================================================" << endl;
    cout << " 主要功能：" << endl;
    cout << "   学生：账号 / 个人信息 / 成绩查询" << endl;
    cout << "   教师：账号 / 学生信息 / 成绩录入 / 班级排名" << endl;
    cout << "   管理员：全局账号管理 / 权限管控" << endl;
    cout << "----------------------------------------------------------" << endl;
    cout << " 测试账号：学生 20250101~20250106 / 教师 T1001、T1002 / 管理员 admin" << endl;
    cout << " 初始密码：学生和教师都是 123456，管理员是 admin123" << endl;
    cout << "==========================================================" << endl;
}

// ---------------------------------------------------------------------------
//  学生菜单
// ---------------------------------------------------------------------------
void studentMenu(int index) {
    cout << "\n登录成功！欢迎您，学生 " << students[index].getName() << endl;
    students[index].showInfo();

    bool running = true;
    while (running) {
        cout << "\n============== 学生功能菜单 ==============" << endl;
        cout << "  1. 查看个人信息" << endl;
        cout << "  2. 查询我的成绩" << endl;
        cout << "  3. 修改密码" << endl;
        cout << "  4. 查看登录记录" << endl;
        cout << "  0. 退出登录" << endl;
        cout << "请选择：";

        int choice = readChoice();
        switch (choice) {
        case 1:
            studentShowProfile(index);
            break;
        case 2:
            studentShowMyScores(index);
            break;
        case 3:
            studentChangePassword(index);
            break;
        case 4:
            studentViewLoginRecords(index);
            break;
        case 0:
            running = false;
            break;
        default:
            cout << "输入无效，请输入 0~4 之间的数字。" << endl;
            break;
        }
    }
    cout << "您已退出登录。" << endl;
}

// ---------------------------------------------------------------------------
//  教师菜单
// ---------------------------------------------------------------------------
void teacherMenu(int index) {
    cout << "\n登录成功！欢迎您，教师 " << teachers[index].getName() << endl;
    teachers[index].showInfo();

    bool running = true;
    while (running) {
        cout << "\n============== 教师功能菜单 ==============" << endl;
        cout << "  1. 查看班级学生名单" << endl;
        cout << "  2. 检索学生信息（支持模糊检索）" << endl;
        cout << "  3. 录入 / 修改成绩" << endl;
        cout << "  4. 查看班级排名" << endl;
        cout << "  5. 修改学生联系方式" << endl;
        cout << "  6. 修改密码" << endl;
        cout << "  0. 退出登录" << endl;
        cout << "请选择：";

        int choice = readChoice();
        switch (choice) {
        case 1:
            teacherShowStudentList(index);
            break;
        case 2:
            teacherSearchStudent(index);
            break;
        case 3:
            if (requestAction(ROLE_TEACHER, ACTION_INPUT_SCORE, "录入/修改成绩")) {
                teacherInputScore(index);
            }
            break;
        case 4:
            teacherShowRank(index);
            break;
        case 5:
            teacherEditStudentPhone(index);
            break;
        case 6:
            teacherChangePassword(index);
            break;
        case 0:
            running = false;
            break;
        default:
            cout << "输入无效，请输入 0~6 之间的数字。" << endl;
            break;
        }
    }
    cout << "您已退出登录。" << endl;
}

// ---------------------------------------------------------------------------
//  管理员菜单
// ---------------------------------------------------------------------------
void adminMenu() {
    cout << "\n登录成功！欢迎您，" << adminAccount.getRoleName() << endl;
    adminAccount.showInfo();

    if (!requestAction(ROLE_ADMIN, ACTION_MANAGE_ACCOUNT, "账号管理")) {
        return;
    }

    bool running = true;
    while (running) {
        cout << "\n============== 管理员功能菜单 ==============" << endl;
        cout << "  1. 查看全部账号" << endl;
        cout << "  2. 新增学生账号" << endl;
        cout << "  3. 新增教师账号" << endl;
        cout << "  4. 删除学生账号" << endl;
        cout << "  5. 删除教师账号" << endl;
        cout << "  6. 禁用 / 启用账号" << endl;
        cout << "  7. 重置账号密码" << endl;
        cout << "  8. 查看系统权限表" << endl;
        cout << "  9. 修改本人密码" << endl;
        cout << "  0. 退出登录" << endl;
        cout << "请选择：";

        int choice = readChoice();
        switch (choice) {
        case 1:
            adminShowAllAccounts();
            break;
        case 2:
            adminAddStudent();
            break;
        case 3:
            adminAddTeacher();
            break;
        case 4:
            adminRemoveStudent();
            break;
        case 5:
            adminRemoveTeacher();
            break;
        case 6:
            adminToggleAccount();
            break;
        case 7:
            adminResetPassword();
            break;
        case 8:
            showPermissionTable();
            break;
        case 9:
            adminAccount.changePassword();          // 基类 Person 的通用改密
            break;
        case 0:
            running = false;
            break;
        default:
            cout << "输入无效，请输入 0~9 之间的数字。" << endl;
            break;
        }
    }
    cout << "您已退出登录。" << endl;
}
