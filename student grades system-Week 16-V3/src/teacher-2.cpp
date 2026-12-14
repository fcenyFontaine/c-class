#include "data.h"
#include "requirements.h"

using namespace std;

// ---------------------------------------------------------------------------
//  打印表头
//  static 表示这个函数只在本文件内使用（其它文件看不到它，避免名字冲突）
// ---------------------------------------------------------------------------
static void printStudentTableHeader() {
    cout << "学号\t\t姓名\t性别\t年级\t班级\t\t联系方式\t";
    for (int i = 0; i < SUBJECT_NUM; i++) {
        cout << getSubjectName(i) << "\t";
    }
    cout << "总分\t均分" << endl;
}

// ---------------------------------------------------------------------------
//  批量查看名单
// ---------------------------------------------------------------------------
void teacherShowStudentList(int index) {
    cout << "\n" << teachers[index].getClassName()
         << " 班级学生名单（共 " << studentCount << " 人）" << endl;

    printStudentTableHeader();
    for (int i = 0; i < studentCount; i++) {
        cout << students[i] << endl;
    }
    logOperation(ROLE_TEACHER, teachers[index].getAccount(), "查看班级学生名单");
}

// ---------------------------------------------------------------------------
//  模糊检索
//  实现原理：关键字只输入一部分也能查到（如输入"李"可以找到"李明"）。
//            对每个学生，用"学号"和"姓名"分别去和关键字做包含判断，
//            任意一个包含就算匹配（containsText 是自己写的小函数）。
// ---------------------------------------------------------------------------
void teacherSearchStudent(int index) {
    string key;

    cout << "\n学生检索" << endl;
    cout << "请输入要检索的学号或姓名（可只输入一部分）：";
    cin >> key;

    int found = 0;
    for (int i = 0; i < studentCount; i++) {
        if (containsText(students[i].getId(), key) ||
            containsText(students[i].getName(), key)) {
            if (found == 0) {
                printStudentTableHeader();      // 只有真的查到结果才打印表头
            }
            cout << students[i] << endl;
            found++;
        }
    }

    if (found == 0) {
        cout << "没有找到匹配的学生。" << endl;
    }
    else {
        cout << "共找到 " << found << " 名学生。" << endl;
    }
    logOperation(ROLE_TEACHER, teachers[index].getAccount(), "检索学生信息");
}

// ---------------------------------------------------------------------------
//  修改学生联系方式
//  教师没有"新增 / 删除学生"的权限，只能修改联系方式这类基础备案信息
// ---------------------------------------------------------------------------
void teacherEditStudentPhone(int index) {
    string id;
    string newPhone;

    cout << "\n修改学生联系方式" << endl;
    cout << "请输入学生学号：";
    cin >> id;

    int target = -1;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].getId() == id) {
            target = i;
        }
    }
    if (target < 0) {
        cout << "未找到学号为 " << id << " 的学生！" << endl;
        return;
    }

    cout << "学生：" << students[target].getName()
         << "，当前联系方式：" << students[target].getPhone() << endl;
    cout << "请输入新的联系方式：";
    cin >> newPhone;

    if ((int)newPhone.length() < 5) {
        cout << "联系方式至少 5 位，修改失败！" << endl;
        return;
    }

    students[target].setPhone(newPhone);
    cout << "修改成功！" << endl;
    saveData();
    logOperation(ROLE_TEACHER, teachers[index].getAccount(), "修改学生联系方式");
}
