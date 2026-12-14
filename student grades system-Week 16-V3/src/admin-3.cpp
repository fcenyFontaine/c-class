#include "data.h"
#include "requirements.h"

using namespace std;

// ---------------------------------------------------------------------------
//  查询：按学号查看某个学生的完整信息
// ---------------------------------------------------------------------------
static void adminQueryStudent() {
    cout << "\n请输入要查询的学号：";
    string id;
    cin >> id;

    int target = findStudentIndex(id);
    if (target < 0) {
        cout << "未找到学号为 " << id << " 的学生！" << endl;
        return;
    }

    cout << "\n学号：" << students[target].getId()
         << "  姓名：" << students[target].getName()
         << "  性别：" << students[target].getSex() << endl;
    cout << "年级：" << students[target].getGrade()
         << "  班级：" << students[target].getClassName()
         << "  联系方式：" << students[target].getPhone() << endl;
    students[target].showScores();
    logOperation(ROLE_ADMIN, adminAccount.getAccount(), "查询学生信息 " + id);
}

// ---------------------------------------------------------------------------
//  修改备案信息：性别 / 年级 / 班级 / 联系方式
//  只改输入了新值的那几项，直接按回车（输入 - ）表示"这一项不改"
// ---------------------------------------------------------------------------
static void adminEditInfo() {
    cout << "\n请输入要修改的学生学号：";
    string id;
    cin >> id;

    int target = findStudentIndex(id);
    if (target < 0) {
        cout << "未找到该学生！" << endl;
        return;
    }

    cout << "当前信息：姓名 " << students[target].getName()
         << "，性别 " << students[target].getSex()
         << "，年级 " << students[target].getGrade()
         << "，班级 " << students[target].getClassName()
         << "，联系方式 " << students[target].getPhone() << endl;

    string sex;
    string grade;
    string className;
    string phone;

    cout << "新的性别（男/女，输入 - 表示不改）：";
    cin >> sex;
    cout << "新的年级（输入 - 表示不改）：";
    cin >> grade;
    cout << "新的班级（输入 - 表示不改）：";
    cin >> className;
    cout << "新的联系方式（输入 - 表示不改）：";
    cin >> phone;

    if (sex == "男" || sex == "女") {
        students[target].setSex(sex);
    }
    if (grade != "-") {
        students[target].setGrade(grade);
    }
    if (className != "-") {
        students[target].setClassName(className);
    }
    if (phone != "-") {
        students[target].setPhone(phone);
    }

    cout << "修改成功！" << endl;
    saveData();
    logOperation(ROLE_ADMIN, adminAccount.getAccount(), "修改学生备案信息 " + id);
}

// ---------------------------------------------------------------------------
//  修正成绩：管理员可以改任何学生的任何一科成绩
//  校验规则和教师录入时一样：必须是 0~100 的数字（由 Student::setScore 把关）
// ---------------------------------------------------------------------------
static void adminEditScore() {
    cout << "\n请输入学生学号：";
    string id;
    cin >> id;

    int target = findStudentIndex(id);
    if (target < 0) {
        cout << "未找到该学生！" << endl;
        return;
    }

    cout << "学生：" << students[target].getName() << "，当前成绩：" << endl;
    for (int i = 0; i < SUBJECT_NUM; i++) {
        cout << "  " << i + 1 << ". " << getSubjectName(i) << "：";
        if (students[target].isScoreRecorded(i)) {
            cout << students[target].getScore(i) << " 分" << endl;
        }
        else {
            cout << "未录入" << endl;
        }
    }

    cout << "请选择科目（1~" << SUBJECT_NUM << "）：";
    int subject = readChoice() - 1;
    if (subject < 0 || subject >= SUBJECT_NUM) {
        cout << "科目选择无效！" << endl;
        return;
    }

    double value;
    cout << "请输入新的成绩（0~100）：";
    while (true) {
        if (readDouble(value) && students[target].setScore(subject, value)) {
            break;
        }
        if (isInputClosed()) {
            cout << "输入已结束，本次修改没有完成。" << endl;
            return;
        }
        cout << "成绩非法！必须是 0~100 之间的数字，请重新输入：";
    }

    cout << "修正成功！" << students[target].getName() << " 的 "
         << getSubjectName(subject) << " 成绩为 "
         << students[target].getScore(subject) << " 分。" << endl;
    saveData();
    logOperation(ROLE_ADMIN, adminAccount.getAccount(), "修正学生成绩 " + id);
}

// ---------------------------------------------------------------------------
//  全量数据管理子菜单
// ---------------------------------------------------------------------------
void adminDataMenu() {
    bool running = true;
    while (running) {
        cout << "\n-------- 全量数据管理--------" << endl;
        cout << "  1. 查询某个学生（含各科成绩）" << endl;
        cout << "  2. 修改学生备案信息" << endl;
        cout << "  3. 修正学生成绩" << endl;
        cout << "  0. 返回上级菜单" << endl;
        cout << "请选择：";

        int choice = readChoice();
        switch (choice) {
        case 1:
            adminQueryStudent();
            break;
        case 2:
            adminEditInfo();
            break;
        case 3:
            adminEditScore();
            break;
        case 0:
            running = false;
            break;
        default:
            cout << "输入无效，请输入 0~3 之间的数字。" << endl;
            break;
        }
    }
}
