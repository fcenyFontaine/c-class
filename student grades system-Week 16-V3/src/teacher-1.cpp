#include "data.h"
#include "requirements.h"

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
            if (!teachers[i].isEnabled()) {
                cout << "该账号已被管理员禁用，请联系管理员！" << endl;
                return false;
            }
            if (!teachers[i].checkPassword(pwd)) {
                cout << "密码错误，登录失败！" << endl;
                return false;
            }
            teachers[i].addLoginRecord(nowText(), "登录成功");
            logOperation(ROLE_TEACHER, account, "登录系统");
            index = i;
            return true;
        }
    }

    cout << "该工号不存在，请确认后重新登录。" << endl;
    return false;
}

// ---------------------------------------------------------------------------
//  修改密码：调用基类 Person 的通用实现
// ---------------------------------------------------------------------------
void teacherChangePassword(int index) {
    if (teachers[index].changePassword()) {
        saveData();                                  // 改密后立即写回文件
        logOperation(ROLE_TEACHER, teachers[index].getAccount(), "修改密码");
    }
}
