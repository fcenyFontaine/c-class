#include "data.h"
#include "requirements.h"

using namespace std;

// 权限表的行 = 身份（1 学生 / 2 教师 / 3 管理员），列 = 操作
// 第 0 行、第 0 列不用，这样下标和枚举值就能一一对上，读起来更直观
static const bool PERMISSION_TABLE[4][5] = {
    //  查看   录入成绩  管理账号  导出数据
    { false, false, false, false, false },   // 0：占位
    { false, true,  false, false, true  },   // 1：学生 —— 查看 + 导出自己的成绩单
    { false, true,  true,  false, true  },   // 2：教师 —— 查看 + 录入成绩 + 导出本班数据
    { false, true,  true,  true,  true  }    // 3：管理员 —— 全部权限
};

// 已经被拦截下来的越权次数（文件级静态变量，整个程序只有一个）
static int deniedCount = 0;

// 把角色枚举翻译成中文，用于提示信息
static string roleNameOf(Role role) {
    if (role == ROLE_STUDENT) {
        return "学生";
    }
    if (role == ROLE_TEACHER) {
        return "教师";
    }
    return "超级管理员";
}

// ---------------------------------------------------------------------------
//  查表：这个身份有没有做这件事的权限
// ---------------------------------------------------------------------------
bool checkPermission(Role role, int action) {
    int r = (int)role;
    if (r < 1 || r > 3) {
        return false;
    }
    if (action < 1 || action > 4) {
        return false;
    }
    return PERMISSION_TABLE[r][action];
}

// ---------------------------------------------------------------------------
//  敏感操作的统一入口：有权限返回 true，没权限就打印提示并记一次越权
// ---------------------------------------------------------------------------
bool requestAction(Role role, int action, const std::string & actionName) {
    if (checkPermission(role, action)) {
        return true;
    }
    deniedCount++;
    cout << "【越权拦截】当前身份（" << roleNameOf(role)
         << "）没有执行“" << actionName << "”的权限，操作已被拒绝！" << endl;
    return false;
}

int getDenyCount() {
    return deniedCount;
}

// ---------------------------------------------------------------------------
//  打印权限表（写在管理员菜单里，方便检查权限是否被固化住）
// ---------------------------------------------------------------------------
void showPermissionTable() {
    cout << "\n系统权限表（√ 表示允许，× 表示禁止）" << endl;
    cout << "身份\t\t查看\t录入成绩\t管理账号\t导出数据" << endl;
    for (int r = 1; r <= 3; r++) {
        cout << roleNameOf((Role)r) << "\t\t";
        for (int a = 1; a <= 4; a++) {
            cout << (PERMISSION_TABLE[r][a] ? "√" : "×") << "\t";
        }
        cout << endl;
    }
    cout << "\n说明：权限表固化在程序里，程序运行期间无法改动；" << endl;
    cout << "      任何敏感操作执行前都会先查这张表，越权操作会被直接拒绝。" << endl;
    cout << "      本次运行已拦截越权操作：" << deniedCount << " 次。" << endl;
    logOperation(ROLE_ADMIN, adminAccount.getAccount(), "查看系统权限表");
}
