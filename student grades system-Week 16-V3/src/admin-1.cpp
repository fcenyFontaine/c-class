#include "data.h"
#include "requirements.h"

using namespace std;

// ---------------------------------------------------------------------------
//  管理员登录
// ---------------------------------------------------------------------------
bool adminLogin() {
    string account;
    string pwd;

    cout << "\n请输入管理员账号：";
    cin >> account;
    cout << "请输入密码：";
    cin >> pwd;

    if (adminAccount.getAccount() != account) {
        cout << "管理员账号不存在！" << endl;
        return false;
    }
    if (!adminAccount.checkPassword(pwd)) {
        cout << "密码错误，登录失败！" << endl;
        return false;
    }
    adminAccount.addLoginRecord(nowText(), "登录成功");
    logOperation(ROLE_ADMIN, account, "登录系统");
    return true;
}

// ---------------------------------------------------------------------------
//  查看全部账号
//              调用 getRoleName() 时自动走到各自派生类的版本（多态）。
// ---------------------------------------------------------------------------
void adminShowAllAccounts() {
    Person * allUsers[MAX_STUDENTS + MAX_TEACHERS + 1];
    int total = 0;

    for (int i = 0; i < studentCount; i++) {
        allUsers[total] = &students[i];         // 派生类对象的地址赋给基类指针
        total++;
    }
    for (int i = 0; i < teacherCount; i++) {
        allUsers[total] = &teachers[i];
        total++;
    }
    allUsers[total] = &adminAccount;
    total++;

    cout << "\n全部账号（共 " << total << " 个）" << endl;
    cout << "账号\t\t姓名\t\t身份\t\t状态" << endl;
    for (int i = 0; i < total; i++) {
        cout << allUsers[i]->getAccount() << "\t"
             << allUsers[i]->getName() << "\t\t"
             << allUsers[i]->getRoleName() << "\t\t"
             << (allUsers[i]->isEnabled() ? "正常" : "已禁用") << endl;
    }
    logOperation(ROLE_ADMIN, adminAccount.getAccount(), "查看全部账号");
}

// ---------------------------------------------------------------------------
//  新增学生账号
// ---------------------------------------------------------------------------
void adminAddStudent() {
    cout << "\n新增学生账号" << endl;
    if (studentCount >= MAX_STUDENTS) {
        cout << "学生人数已达上限（" << MAX_STUDENTS << " 人），无法新增！" << endl;
        return;
    }

    string id;
    string name;
    string sex;
    string grade;
    string className;
    string phone;
    string pwd;

    cout << "请输入学号（= 登录账号）：";
    cin >> id;
    if (accountExists(id)) {
        cout << "账号 " << id << " 已存在，新增失败！" << endl;
        return;
    }
    cout << "请输入姓名：";
    cin >> name;
    cout << "请输入性别（男/女）：";
    cin >> sex;
    if (sex != "男" && sex != "女") {
        cout << "性别只能是 男 或 女，新增失败！" << endl;
        return;
    }
    cout << "请输入年级（如 2025级）：";
    cin >> grade;
    cout << "请输入班级：";
    cin >> className;
    cout << "请输入联系方式：";
    cin >> phone;
    cout << "请输入初始密码（不少于 6 位）：";
    cin >> pwd;
    if ((int)pwd.length() < 6) {
        cout << "密码长度不足 6 位，新增失败！" << endl;
        return;
    }

    students[studentCount] = Student(id, name, sex, grade, className, phone, pwd);
    studentCount++;
    saveData();
    logOperation(ROLE_ADMIN, adminAccount.getAccount(), "新增学生账号 " + id);
    cout << "新增成功！学生 " << name << " 的账号为 " << id
         << "，初始密码为 " << pwd << "。" << endl;
}

// ---------------------------------------------------------------------------
//  新增教师账号
// ---------------------------------------------------------------------------
void adminAddTeacher() {
    cout << "\n新增教师账号" << endl;
    if (teacherCount >= MAX_TEACHERS) {
        cout << "教师人数已达上限（" << MAX_TEACHERS << " 人），无法新增！" << endl;
        return;
    }

    string workId;
    string name;
    string className;
    string pwd;

    cout << "请输入工号（= 登录账号）：";
    cin >> workId;
    if (accountExists(workId)) {
        cout << "账号 " << workId << " 已存在，新增失败！" << endl;
        return;
    }
    cout << "请输入姓名：";
    cin >> name;
    cout << "请输入所辖班级：";
    cin >> className;
    cout << "请输入初始密码（不少于 6 位）：";
    cin >> pwd;
    if ((int)pwd.length() < 6) {
        cout << "密码长度不足 6 位，新增失败！" << endl;
        return;
    }

    teachers[teacherCount] = Teacher(workId, name, className, pwd);
    teacherCount++;
    saveData();
    logOperation(ROLE_ADMIN, adminAccount.getAccount(), "新增教师账号 " + workId);
    cout << "新增成功！教师 " << name << " 的账号为 " << workId
         << "，初始密码为 " << pwd << "。" << endl;
}

// ---------------------------------------------------------------------------
//  删除学生账号
//  实现原理：把要删除位置后面的元素依次向前挪一格，再把最后一格恢复成空对象
// ---------------------------------------------------------------------------
void adminRemoveStudent() {
    cout << "\n删除学生账号" << endl;
    cout << "请输入要删除的学号：";
    string id;
    cin >> id;

    int target = findStudentIndex(id);
    if (target < 0) {
        cout << "未找到学号为 " << id << " 的学生！" << endl;
        return;
    }

    cout << "即将删除：" << students[target].getName() << "（" << id
         << "），确认请输入 1，取消请输入 0：";
    if (readChoice() != 1) {
        cout << "已取消删除。" << endl;
        return;
    }

    for (int i = target; i < studentCount - 1; i++) {
        students[i] = students[i + 1];
    }
    students[studentCount - 1] = Student();       // 最后一格置空
    studentCount--;
    saveData();
    logOperation(ROLE_ADMIN, adminAccount.getAccount(), "删除学生账号 " + id);
    cout << "删除成功！" << endl;
}

// ---------------------------------------------------------------------------
//  删除教师账号
// ---------------------------------------------------------------------------
void adminRemoveTeacher() {
    cout << "\n删除教师账号" << endl;
    cout << "请输入要删除的工号：";
    string id;
    cin >> id;

    int target = findTeacherIndex(id);
    if (target < 0) {
        cout << "未找到工号为 " << id << " 的教师！" << endl;
        return;
    }

    cout << "即将删除：" << teachers[target].getName() << "（" << id
         << "），确认请输入 1，取消请输入 0：";
    if (readChoice() != 1) {
        cout << "已取消删除。" << endl;
        return;
    }

    for (int i = target; i < teacherCount - 1; i++) {
        teachers[i] = teachers[i + 1];
    }
    teachers[teacherCount - 1] = Teacher();
    teacherCount--;
    saveData();
    logOperation(ROLE_ADMIN, adminAccount.getAccount(), "删除教师账号 " + id);
    cout << "删除成功！" << endl;
}

// ---------------------------------------------------------------------------
//  禁用 / 启用账号（学生和教师都支持，管理员账号不允许禁用自己）
// ---------------------------------------------------------------------------
void adminToggleAccount() {
    cout << "\n禁用 / 启用账号" << endl;
    cout << "请输入账号（学号或工号）：";
    string account;
    cin >> account;

    int s = findStudentIndex(account);
    if (s >= 0) {
        students[s].setEnabled(!students[s].isEnabled());
        saveData();
        logOperation(ROLE_ADMIN, adminAccount.getAccount(), "切换学生账号状态 " + account);
        cout << "学生 " << students[s].getName() << " 的账号已"
             << (students[s].isEnabled() ? "启用" : "禁用") << "。" << endl;
        return;
    }

    int t = findTeacherIndex(account);
    if (t >= 0) {
        teachers[t].setEnabled(!teachers[t].isEnabled());
        saveData();
        logOperation(ROLE_ADMIN, adminAccount.getAccount(), "切换教师账号状态 " + account);
        cout << "教师 " << teachers[t].getName() << " 的账号已"
             << (teachers[t].isEnabled() ? "启用" : "禁用") << "。" << endl;
        return;
    }

    if (adminAccount.getAccount() == account) {
        cout << "管理员不能禁用自己！" << endl;
        return;
    }

    cout << "账号 " << account << " 不存在！" << endl;
}

// ---------------------------------------------------------------------------
//  重置密码：学生/教师重置成 123456，管理员重置成初始密码 admin123
// ---------------------------------------------------------------------------
void adminResetPassword() {
    const string defaultPwd = "123456";
    const string defaultAdminPwd = "admin123";

    cout << "\n重置账号密码" << endl;
    cout << "请输入账号（学号 / 工号 / admin）：";
    string account;
    cin >> account;

    int s = findStudentIndex(account);
    if (s >= 0) {
        students[s].changePassword(defaultPwd);
        saveData();
        logOperation(ROLE_ADMIN, adminAccount.getAccount(), "重置学生密码 " + account);
        cout << "学生 " << students[s].getName() << " 的密码已重置为 " << defaultPwd << "。" << endl;
        return;
    }

    int t = findTeacherIndex(account);
    if (t >= 0) {
        teachers[t].changePassword(defaultPwd);
        saveData();
        logOperation(ROLE_ADMIN, adminAccount.getAccount(), "重置教师密码 " + account);
        cout << "教师 " << teachers[t].getName() << " 的密码已重置为 " << defaultPwd << "。" << endl;
        return;
    }

    if (adminAccount.getAccount() == account) {
        adminAccount.changePassword(defaultAdminPwd);
        saveData();
        logOperation(ROLE_ADMIN, adminAccount.getAccount(), "重置管理员密码");
        cout << "管理员密码已重置为 " << defaultAdminPwd << "。" << endl;
        return;
    }

    cout << "账号 " << account << " 不存在！" << endl;
}
