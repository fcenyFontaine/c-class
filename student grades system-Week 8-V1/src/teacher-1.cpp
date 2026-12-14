#include "data.h"

using namespace std;

// ---------------------------------------------------------------------------
//  教师登录：按工号在教师数组里查找
// ---------------------------------------------------------------------------
bool teacherLogin(int & index) {
    string account;
    string pwd;

    cout << "\n请输入工号（账号）：";
    cin >> account;
    cout << "请输入密码：";
    cin >> pwd;

    for (int i = 0; i < teacherCount; i++) {
        if (teachers[i].getAccount() == account) {
            if (!teachers[i].checkPassword(pwd)) {
                cout << "密码错误，登录失败！" << endl;
                return false;
            }
            index = i;
            return true;
        }
    }

    cout << "该工号不存在，请确认后重新登录。" << endl;
    return false;
}

// ---------------------------------------------------------------------------
//  修改密码：和学生端规则相同（核对原密码、两次一致、不少于 6 位）
// ---------------------------------------------------------------------------
void teacherChangePassword(int index) {
    string oldPwd;
    string newPwd;
    string confirmPwd;

    cout << "\n---- 修改密码 ----" << endl;
    cout << "请输入原密码：";
    cin >> oldPwd;
    if (!teachers[index].checkPassword(oldPwd)) {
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

    teachers[index].changePassword(newPwd);
    cout << "密码修改成功，请牢记新密码！" << endl;
}
