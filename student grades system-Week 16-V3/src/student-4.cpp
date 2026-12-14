#include "data.h"
#include "requirements.h"

using namespace std;

// ---------------------------------------------------------------------------
//  三个算名次的小函数
// ---------------------------------------------------------------------------
static int totalRankOf(int target) {
    int rank = 1;
    for (int i = 0; i < studentCount; i++) {
        if (i == target) {
            continue;
        }
        if (students[i].getTotal() > students[target].getTotal()) {
            rank++;
        }
    }
    return rank;
}

static int averageRankOf(int target) {
    int rank = 1;
    for (int i = 0; i < studentCount; i++) {
        if (i == target) {
            continue;
        }
        if (students[i].getAverage() > students[target].getAverage()) {
            rank++;
        }
    }
    return rank;
}

static int subjectRankOf(int target, int subject) {
    if (!students[target].isScoreRecorded(subject)) {
        return 0;                       // 这一科没成绩，名次记为 0
    }
    int rank = 1;
    for (int i = 0; i < studentCount; i++) {
        if (i == target) {
            continue;
        }
        if (students[i].getScore(subject) > students[target].getScore(subject)) {
            rank++;
        }
    }
    return rank;
}

// ---------------------------------------------------------------------------
//  显示本人学业统计
// ---------------------------------------------------------------------------
void studentShowStudyStats(int index) {
    cout << "\n学业数据统计" << endl;

    // 1. 加权平均绩点
    cout << "  加权平均绩点：" << round2(students[index].getGPA()) << "（满分 5.0）" << endl;
    cout << "  说明：单科绩点 = (成绩-50)/10，低于 60 分记 0，按学分加权。" << endl;

    // 2. 班级人数
    int total = studentCount;
    cout << "\n  班级人数：" << total << " 人" << endl;

    // 3. 总分 / 平均分排名
    cout << "  总分排名  ：" << totalRankOf(index) << " / " << total << endl;
    cout << "  平均分排名：" << averageRankOf(index) << " / " << total << endl;

    // 4. 单科排名
    cout << "\n  各科排名：" << endl;
    for (int i = 0; i < SUBJECT_NUM; i++) {
        cout << "    " << getSubjectName(i) << "：";
        if (students[index].isScoreRecorded(i)) {
            cout << students[index].getScore(i) << " 分，第 "
                 << subjectRankOf(index, i) << " 名" << endl;
        }
        else {
            cout << "尚未录入，暂无排名" << endl;
        }
    }
    logOperation(ROLE_STUDENT, students[index].getId(), "查看学业统计");
}
