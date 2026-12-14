#include "data.h"
#include "requirements.h"
#include <fstream>

using namespace std;

// ---------------------------------------------------------------------------
//  导出本人成绩单
// ---------------------------------------------------------------------------
void studentExportScores(int index) {
    cout << "\n导出个人成绩报表" << endl;
    cout << "  1. 导出全部科目成绩" << endl;
    cout << "  2. 只导出某一科成绩" << endl;
    cout << "请选择导出方式：";
    int mode = readChoice();

    int subject = -1;                       // -1 表示"全部科目"
    if (mode == 2) {
        for (int i = 0; i < SUBJECT_NUM; i++) {
            cout << "  " << i + 1 << ". " << getSubjectName(i) << endl;
        }
        cout << "请选择科目：";
        subject = readChoice() - 1;
        if (subject < 0 || subject >= SUBJECT_NUM) {
            cout << "科目选择无效！" << endl;
            return;
        }
    }
    else if (mode != 1) {
        cout << "选择无效！" << endl;
        return;
    }

    // 文件名带上学号，避免同一个文件夹里互相覆盖
    string fileName = "student_" + students[index].getId() + "_scores.txt";

    ofstream fout(fileName.c_str());
    if (!fout.is_open()) {
        cout << "导出失败：无法创建文件 " << fileName << endl;
        return;
    }

    // 报表头
    fout << "========== 学生个人成绩报表 ==========" << endl;
    fout << "导出时间：" << nowText() << endl;
    fout << "学    号：" << students[index].getId() << endl;
    fout << "姓    名：" << students[index].getName() << endl;
    fout << "班    级：" << students[index].getClassName() << endl;
    fout << "--------------------------------------" << endl;

    if (subject == -1) {
        // 导出全部科目
        fout << "科目\t\t学分\t成绩" << endl;
        for (int i = 0; i < SUBJECT_NUM; i++) {
            fout << getSubjectName(i) << "\t\t" << getSubjectCredit(i) << "\t";
            if (students[index].isScoreRecorded(i)) {
                fout << students[index].getScore(i) << endl;
            }
            else {
                fout << "未录入" << endl;
            }
        }
        fout << "--------------------------------------" << endl;
        fout << "总    分：" << students[index].getTotal() << endl;
        fout << "平均分  ：" << round2(students[index].getAverage()) << endl;
        fout << "绩    点：" << round2(students[index].getGPA()) << endl;
    }
    else {
        // 只导出某一科
        fout << "科目：" << getSubjectName(subject) << endl;
        if (students[index].isScoreRecorded(subject)) {
            fout << "成绩：" << students[index].getScore(subject) << " 分" << endl;
        }
        else {
            fout << "成绩：尚未录入" << endl;
        }
    }
    fout << "======================================" << endl;
    fout.close();

    cout << "导出成功！文件：" << fileName << endl;
    logOperation(ROLE_STUDENT, students[index].getId(), "导出个人成绩报表");
}
