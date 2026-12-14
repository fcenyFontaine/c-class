#include "data.h"
#include "requirements.h"

using namespace std;

// ---------------------------------------------------------------------------
//  三个"算名次"的小函数（static 表示只在本文件使用）
// ---------------------------------------------------------------------------
static int totalRankOf(int target) {
    int rank = 1;
    for (int i = 0; i < studentCount; i++) {
        if (i == target) {
            continue;                       // 跳过自己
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
        return 0;                           // 这一科还没有成绩，无法排名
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
//  班级排名
// ---------------------------------------------------------------------------
void teacherShowRank(int index) {
    cout << "\n班级排名（" << teachers[index].getClassName() << "）" << endl;

    // 1. 选排名依据
    cout << "  1. 按总分排名" << endl;
    cout << "  2. 按平均分排名" << endl;
    cout << "  3. 按单科排名" << endl;
    cout << "请选择排名依据：";
    int mode = readChoice();
    if (mode < 1 || mode > 3) {
        cout << "选择无效！" << endl;
        return;
    }

    // 2. 如果按单科，再选是哪一科
    int subject = -1;
    if (mode == 3) {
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

    // 3. 选升序还是降序
    cout << "  1. 降序（从高到低）" << endl;
    cout << "  2. 升序（从低到高）" << endl;
    cout << "请选择排列顺序：";
    int order = readChoice();
    if (order != 1 && order != 2) {
        cout << "选择无效！" << endl;
        return;
    }

    if (studentCount == 0) {
        cout << "班级中还没有学生。" << endl;
        return;
    }

    // 4. 先把每个人的名次算出来存到数组里
    int ranks[MAX_STUDENTS];
    for (int i = 0; i < studentCount; i++) {
        if (mode == 1) {
            ranks[i] = totalRankOf(i);
        }
        else if (mode == 2) {
            ranks[i] = averageRankOf(i);
        }
        else {
            ranks[i] = subjectRankOf(i, subject);
        }
    }

    // 5. 打印表头
    cout << "\n名次\t学号\t\t姓名\t";
    if (mode == 1) {
        cout << "总分" << endl;
    }
    else if (mode == 2) {
        cout << "平均分" << endl;
    }
    else {
        cout << getSubjectName(subject) << endl;
    }

    // 6. 按名次输出：降序从第 1 名开始，升序从最后一名开始
    for (int r = 1; r <= studentCount; r++) {
        int wanted = (order == 1) ? r : (studentCount + 1 - r);
        for (int i = 0; i < studentCount; i++) {
            if (ranks[i] != wanted) {
                continue;                   // 这个人的名次不是当前要找的
            }
            cout << wanted << "\t" << students[i].getId() << "\t" << students[i].getName() << "\t";
            if (mode == 1) {
                cout << students[i].getTotal();
            }
            else if (mode == 2) {
                cout << round2(students[i].getAverage());
            }
            else if (students[i].isScoreRecorded(subject)) {
                cout << students[i].getScore(subject);
            }
            else {
                cout << "--";
            }
            cout << endl;
        }
    }
    logOperation(ROLE_TEACHER, teachers[index].getAccount(), "查看班级排名");

    // 7. 该科还没有成绩的学生没法排名，单独列出来，避免"排名表里凭空少人"
    if (mode == 3) {
        int noScoreCount = 0;
        for (int i = 0; i < studentCount; i++) {
            if (ranks[i] == 0) {
                noScoreCount++;
            }
        }
        if (noScoreCount > 0) {
            cout << "\n未录入" << getSubjectName(subject) << "成绩、未参与排名：" << noScoreCount << " 人" << endl;
            for (int i = 0; i < studentCount; i++) {
                if (ranks[i] == 0) {
                    cout << "  --\t" << students[i].getId() << "\t" << students[i].getName() << endl;
                }
            }
        }
    }
}
