#include "data.h"
#include "requirements.h"

using namespace std;

// ---------------------------------------------------------------------------
//  录入 / 修改成绩
//  流程：先按学号找学生 → 显示当前成绩（方便判断是"新录入"还是"改错"）
//        → 选科目 → 循环校验直到输入 0~100 的合法数字
// ---------------------------------------------------------------------------
void teacherInputScore(int index) {
    string id;

    cout << "\n成绩录入 / 修改（操作人：" << teachers[index].getName() << "）" << endl;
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

    // 1. 显示该生当前成绩
    cout << "\n学生：" << students[target].getName() << "，当前成绩：" << endl;
    for (int i = 0; i < SUBJECT_NUM; i++) {
        cout << "  " << i + 1 << ". " << getSubjectName(i) << "：";
        if (students[target].isScoreRecorded(i)) {
            cout << students[target].getScore(i) << " 分" << endl;
        }
        else {
            cout << "未录入" << endl;
        }
    }

    // 2. 选择科目（菜单从 1 开始，数组下标从 0 开始，所以要减 1）
    cout << "\n请选择科目（1~" << SUBJECT_NUM << "）：";
    int subject = readChoice() - 1;
    if (subject < 0 || subject >= SUBJECT_NUM) {
        cout << "科目选择无效！" << endl;
        return;
    }

    // 3. 循环输入成绩，直到通过校验为止（拦截非法数据）
    double value;
    cout << "请输入 " << getSubjectName(subject) << " 的成绩（0~100）：";
    while (true) {
        if (readDouble(value) && students[target].setScore(subject, value)) {
            break;                      // 读到了数字，并且成绩在 0~100 之间
        }
        if (isInputClosed()) {
            cout << "输入已结束，本次录入没有完成。" << endl;
            return;                     // 输入结束时不能再循环，否则会死循环
        }
        cout << "成绩非法！必须是 0~100 之间的数字，请重新输入：";
    }

    // 4. 回显结果
    cout << "录入成功！" << students[target].getName() << " 的 "
         << getSubjectName(subject) << " 成绩为 "
         << students[target].getScore(subject) << " 分。" << endl;
    cout << "该生当前总分：" << students[target].getTotal()
         << "，平均分：" << round2(students[target].getAverage()) << endl;

    saveData();
    logOperation(ROLE_TEACHER, teachers[index].getAccount(), "录入/修改学生成绩");
}
