#include "data.h"

using namespace std;

// ---------------------------------------------------------------------------
//  登录
//  实现原理：在"学生数组"里按学号逐个比对，找到同一个人后核对密码。
//            成功时把该学生在数组中的下标通过引用参数 index 带回去，
//            这样后面的菜单就知道"现在登录的是谁"。
// ---------------------------------------------------------------------------
bool studentLogin(int & index) {
    string account;
    string pwd;

    cout << "\n请输入学号（账号）：";
    cin >> account;
    cout << "请输入密码：";
    cin >> pwd;

    for (int i = 0; i < studentCount; i++) {
        if (students[i].getId() == account) {
            if (!students[i].checkPassword(pwd)) {
                cout << "密码错误，登录失败！" << endl;
                return false;
            }
            students[i].addLoginRecord("本次运行", "登录成功");
            index = i;
            return true;
        }
    }

    cout << "该学号不存在，请确认后重新登录。" << endl;
    return false;
}

// ---------------------------------------------------------------------------
//  修改密码
//  实现原理：先核对原密码，再要求两次输入新密码并保证一致、长度不少于 6 位
// ---------------------------------------------------------------------------
void studentChangePassword(int index) {
    string oldPwd;
    string newPwd;
    string confirmPwd;

    cout << "\n---- 修改密码 ----" << endl;
    cout << "请输入原密码：";
    cin >> oldPwd;
    if (!students[index].checkPassword(oldPwd)) {
        cout << "原密码错误，修改失败！" << endl;
        return;
    }

    cout << "请输入新密码（不少于 6 位）：";
    cin >> newPwd;
    cout << "请再次输入新密码：";
    cin >> confirmPwd;

    if (newPwd != confirmPwd) {
        cout << "两次输入的新密码不一致，修改失败！" << endl;
        return;
    }
    if ((int)newPwd.length() < 6) {
        cout << "新密码长度不足 6 位，修改失败！" << endl;
        return;
    }

    students[index].changePassword(newPwd);
    students[index].addLoginRecord("本次运行", "修改密码");
    cout << "密码修改成功，请牢记新密码！" << endl;
}

// ---------------------------------------------------------------------------
//  查看登录记录：直接交给 Student 类的成员函数输出
// ---------------------------------------------------------------------------
void studentViewLoginRecords(int index) {
    students[index].showLoginRecords();
}
