#include "data.h"
#include "requirements.h"

using namespace std;

static void statOneSubject(int subject, double & average, double & highest,
                           double & lowest, int & passCount, int & failCount) {
    double sum = 0.0;
    int recorded = 0;
    highest = -1.0;
    lowest = -1.0;
    passCount = 0;
    failCount = 0;

    for (int i = 0; i < studentCount; i++) {
        double score = students[i].getScore(subject);
        if (score < 0) {
            continue;                       // 未录入的成绩不参与统计
        }
        sum = sum + score;
        recorded++;
        if (score > highest) {
            highest = score;
        }
        if (lowest < 0 || score < lowest) {
            lowest = score;
        }
        if (score >= PASS_SCORE) {
            passCount++;
        }
        else {
            failCount++;
        }
    }

    if (recorded == 0) {
        average = 0.0;
        highest = 0.0;
        lowest = 0.0;
    }
    else {
        average = sum / recorded;
    }
}

// ---------------------------------------------------------------------------
//  班级统计
// ---------------------------------------------------------------------------
void teacherShowClassStats(int index) {
    cout << "\n班级成绩统计（" << teachers[index].getClassName() << "）" << endl;
    if (studentCount == 0) {
        cout << "班级中还没有学生，无法统计。" << endl;
        return;
    }

    cout << "科目\t\t平均分\t最高分\t最低分\t及格人数\t不及格\t及格率" << endl;

    for (int i = 0; i < SUBJECT_NUM; i++) {
        double average = 0.0;
        double highest = 0.0;
        double lowest = 0.0;
        int passCount = 0;
        int failCount = 0;

        statOneSubject(i, average, highest, lowest, passCount, failCount);

        // 及格率 = 及格人数 / 班级总人数 × 100%
        double rate = passCount * 100.0 / studentCount;

        cout << getSubjectName(i) << "\t\t"
             << round2(average) << "\t"
             << round2(highest) << "\t"
             << round2(lowest) << "\t"
             << passCount << "\t\t"
             << failCount << "\t\t"
             << round2(rate) << "%" << endl;
    }

    // 班级总分平均
    double totalSum = 0.0;
    double highestTotal = -1.0;
    double lowestTotal = -1.0;
    for (int i = 0; i < studentCount; i++) {
        double total = students[i].getTotal();
        totalSum = totalSum + total;
        if (total > highestTotal) {
            highestTotal = total;
        }
        if (lowestTotal < 0 || total < lowestTotal) {
            lowestTotal = total;
        }
    }
    cout << "\n班级总分平均：" << round2(totalSum / studentCount) << endl;
    cout << "班级总分最高：" << round2(highestTotal)
         << "，最低：" << round2(lowestTotal) << endl;
    cout << "（及格线：" << PASS_SCORE << " 分）" << endl;

    logOperation(ROLE_TEACHER, teachers[index].getAccount(), "查看班级统计");
}
