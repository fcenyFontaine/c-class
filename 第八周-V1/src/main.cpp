#include <iostream>
#include <string>
#include "data.h"
#include "requirements.h"

using namespace std;

void showWelcome();
void studentMenu(int index);
void teacherMenu(int index);

int main() {
    initData();          // 准备"一份已有的数据表"

    showWelcome();

    bool running = true;
    while (running) {
        cout << "\n请选择登录身份：" << endl;
        cout << "  1. 学生" << endl;
        cout << "  2. 教师（班主任）" << endl;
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
        else {
            cout << "输入无效，请输入 0、1 或 2。" << endl;
        }
    }

    cout << "\n程序结束，感谢使用！" << endl;
    return 0;
}

// ---------------------------------------------------------------------------
//  欢迎信息 + 测试账号
// ---------------------------------------------------------------------------
void showWelcome() {
    cout << "==========================================================" << endl;
    cout << "        学生成绩管理系统" << endl;
    cout << "==========================================================" << endl;
    cout << " 主要功能：" << endl;
    cout << "   学生：账号管理 / 个人信息 / 成绩查询" << endl;
    cout << "   教师：账号管理 / 学生信息管理 / 成绩录入" << endl;
    cout << "----------------------------------------------------------" << endl;
    cout << " 测试账号（初始密码都是 123456）：" << endl;
    cout << "   学生：20250101 ~ 20250106" << endl;
    cout << "   教师：T1001 / T1002" << endl;
    cout << "==========================================================" << endl;
}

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
        cout << "  4. 修改学生联系方式" << endl;
        cout << "  5. 修改密码" << endl;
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
            teacherInputScore(index);
            break;
        case 4:
            teacherEditStudentPhone(index);
            break;
        case 5:
            teacherChangePassword(index);
            break;
        case 0:
            running = false;
            break;
        default:
            cout << "输入无效，请输入 0~5 之间的数字。" << endl;
            break;
        }
    }
    cout << "您已退出登录。" << endl;
}
