#include "data.h"
#include "requirements.h"
#include <fstream>

using namespace std;

// 把角色枚举翻译成中文
static string roleTextOf(Role role) {
    if (role == ROLE_STUDENT) {
        return "学生";
    }
    if (role == ROLE_TEACHER) {
        return "教师";
    }
    return "管理员";
}

// ---------------------------------------------------------------------------
//  记录一条日志
// ---------------------------------------------------------------------------
void logOperation(Role role, const std::string & account, const std::string & action) {
    ofstream fout("operation.log", ios::app);
    if (!fout.is_open()) {
        return;                  // 日志写不进去也不影响主流程，所以直接返回
    }
    fout << "[" << nowText() << "] "
         << roleTextOf(role) << " "
         << account << " "
         << action << endl;
    fout.close();
}

// ---------------------------------------------------------------------------
//  统计日志行数
// ---------------------------------------------------------------------------
int getOperationLogCount() {
    ifstream fin("operation.log");
    if (!fin.is_open()) {
        return 0;
    }
    char buf[256];
    int count = 0;
    while (fin.getline(buf, 256)) {
        count++;
    }
    fin.close();
    return count;
}

// ---------------------------------------------------------------------------
//  查看日志：最多显示最近 50 条，避免刷屏
// ---------------------------------------------------------------------------
void showOperationLog() {
    int total = getOperationLogCount();
    if (total == 0) {
        cout << "\n暂无操作日志。" << endl;
        return;
    }

    int startLine = total - 50;
    if (startLine < 0) {
        startLine = 0;
    }

    cout << "\n--------------- 操作日志 ---------------" << endl;
    cout << "共 " << total << " 条，显示最近 " << (total - startLine) << " 条：" << endl;

    ifstream fin("operation.log");
    char buf[256];
    int currentLine = 0;
    while (fin.getline(buf, 256)) {
        if (currentLine >= startLine) {
            cout << buf << endl;
        }
        currentLine++;
    }
    fin.close();
    cout << "----------------------------------------" << endl;
}

// ---------------------------------------------------------------------------
//  按关键字检索日志（比如只查某个账号的操作）
// ---------------------------------------------------------------------------
void searchOperationLog() {
    cout << "\n请输入要检索的关键字（账号或操作内容）：";
    string key;
    cin >> key;

    ifstream fin("operation.log");
    if (!fin.is_open()) {
        cout << "暂无操作日志。" << endl;
        return;
    }

    int found = 0;
    char buf[256];
    cout << "\n--------------- 检索结果 ---------------" << endl;
    while (fin.getline(buf, 256)) {
        if (containsText(string(buf), key)) {
            cout << buf << endl;
            found++;
        }
    }
    fin.close();
    cout << "----------------------------------------" << endl;
    cout << "共找到 " << found << " 条记录。" << endl;
}

// ---------------------------------------------------------------------------
//  导出日志到另一个文件（方便交作业 / 归档）
// ---------------------------------------------------------------------------
void exportOperationLog() {
    ifstream fin("operation.log");
    if (!fin.is_open()) {
        cout << "暂无操作日志，无法导出。" << endl;
        return;
    }
    ofstream fout("operation_log_export.txt");
    if (!fout.is_open()) {
        cout << "无法创建 operation_log_export.txt" << endl;
        fin.close();
        return;
    }

    char buf[256];
    int count = 0;
    while (fin.getline(buf, 256)) {
        fout << buf << endl;
        count++;
    }
    fin.close();
    fout.close();
    cout << "导出成功！共 " << count << " 条，文件：operation_log_export.txt" << endl;
}

// ---------------------------------------------------------------------------
//  清空日志（只有管理员能用，入口在管理员菜单里）
// ---------------------------------------------------------------------------
void clearOperationLog() {
    cout << "\n确认清空所有操作日志？清空后无法恢复。1 确认 / 0 取消：";
    if (readChoice() != 1) {
        cout << "已取消。" << endl;
        return;
    }

    ofstream fout("operation.log");
    if (!fout.is_open()) {
        cout << "无法清空日志文件。" << endl;
        return;
    }
    fout.close();

    logOperation(ROLE_ADMIN, adminAccount.getAccount(), "清空操作日志");
    cout << "日志已清空（清空这一动作本身也记了一条）。" << endl;
}

// ---------------------------------------------------------------------------
//  日志子菜单
// ---------------------------------------------------------------------------
void adminLogMenu() {
    bool running = true;
    while (running) {
        cout << "\n-------- 操作日志--------" << endl;
        cout << "  1. 查看最近日志" << endl;
        cout << "  2. 按关键字检索" << endl;
        cout << "  3. 导出日志" << endl;
        cout << "  4. 清空日志" << endl;
        cout << "  0. 返回上级菜单" << endl;
        cout << "请选择：";

        int choice = readChoice();
        switch (choice) {
        case 1:
            showOperationLog();
            break;
        case 2:
            searchOperationLog();
            break;
        case 3:
            exportOperationLog();
            break;
        case 4:
            clearOperationLog();
            break;
        case 0:
            running = false;
            break;
        default:
            cout << "输入无效，请输入 0~4 之间的数字。" << endl;
            break;
        }
    }
}
