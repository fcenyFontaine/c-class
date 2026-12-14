#include "data.h"
#include "requirements.h"

using namespace std;

// ---------------------------------------------------------------------------
//  登录
//  实现原理：在"学生数组"里按学号逐个比对，找到后再核对密码和账号状态。
//            成功时通过引用参数 index 把"当前登录的是第几个学生"带回去。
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
            if (!students[i].isEnabled()) {
                cout << "该账号已被管理员禁用，请联系管理员！" << endl;
                return false;
            }
            if (!students[i].checkPassword(pwd)) {
                cout << "密码错误，登录失败！" << endl;
                return false;
            }
            students[i].addLoginRecord(nowText(), "登录成功");
            logOperation(ROLE_STUDENT, account, "登录系统");
            index = i;
            return true;
        }
    }

    cout << "该学号不存在，请确认后重新登录。" << endl;
    return false;
}

// ---------------------------------------------------------------------------
//  修改密码：直接调用基类 Person 的通用实现（核对原密码 + 两次一致 + 不少于 6 位）
// ---------------------------------------------------------------------------
void studentChangePassword(int index) {
    if (students[index].changePassword()) {
        saveData();                                  // 改密后立即写回文件
        logOperation(ROLE_STUDENT, students[index].getId(), "修改密码");
    }
}

// ---------------------------------------------------------------------------
//  查看登录记录
// ---------------------------------------------------------------------------
void studentViewLoginRecords(int index) {
    students[index].showLoginRecords();
}
