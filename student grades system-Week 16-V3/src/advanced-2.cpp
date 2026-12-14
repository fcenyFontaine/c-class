#include "data.h"
#include "requirements.h"
#include <fstream>

using namespace std;

// ---------------------------------------------------------------------------
//  分数段统计：0~59 / 60~69 / 70~79 / 80~89 / 90~100
// ---------------------------------------------------------------------------
void showScoreChart() {
    cout << "\n成绩分布统计（字符柱状图）" << endl;
    cout << "  1. 按总分看（按已录入科目折算成百分制）" << endl;
    cout << "  2. 按单科看" << endl;
    cout << "请选择统计对象：";
    int mode = readChoice();

    int subject = -1;            // -1 表示看总分
    string title = "总分（折算百分制）";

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
        title = getSubjectName(subject);
    }
    else if (mode != 1) {
        cout << "选择无效！" << endl;
        return;
    }

    if (studentCount == 0) {
        cout << "班级中还没有学生。" << endl;
        return;
    }

    // 五个分数段的人数，数组下标 0~4 分别对应五个区间
    int sectionCounts[5] = { 0, 0, 0, 0, 0 };
    const char * sectionNames[5] = { "0~59 分", "60~69 分", "70~79 分", "80~89 分", "90~100 分" };

    double sum = 0.0;
    int validCount = 0;
    double highest = -1.0;
    double lowest = -1.0;
    int passCount = 0;

    for (int i = 0; i < studentCount; i++) {
        double value = 0.0;
        if (subject == -1) {
            // 总分：只按"已录入的科目"折算成百分制，避免缺考科目把平均分拉低
            int recordedSubjects = 0;
            for (int j = 0; j < SUBJECT_NUM; j++) {
                if (students[i].isScoreRecorded(j)) {
                    recordedSubjects++;
                }
            }
            if (recordedSubjects == 0) {
                continue;
            }
            value = students[i].getTotal() / recordedSubjects;
        }
        else {
            if (!students[i].isScoreRecorded(subject)) {
                continue;
            }
            value = students[i].getScore(subject);
        }

        sum = sum + value;
        validCount++;
        if (value > highest) {
            highest = value;
        }
        if (lowest < 0 || value < lowest) {
            lowest = value;
        }
        if (value >= PASS_SCORE) {
            passCount++;
        }

        // 判断落在哪一段
        if (value < 60) {
            sectionCounts[0]++;
        }
        else if (value < 70) {
            sectionCounts[1]++;
        }
        else if (value < 80) {
            sectionCounts[2]++;
        }
        else if (value < 90) {
            sectionCounts[3]++;
        }
        else {
            sectionCounts[4]++;
        }
    }

    if (validCount == 0) {
        cout << "没有可统计的成绩。" << endl;
        return;
    }

    // 画柱状图：每个 # 代表 1 个人
    cout << "\n---- " << title << " 分数段分布（每个 # 表示 1 人）----" << endl;
    for (int i = 0; i < 5; i++) {
        cout << "  " << sectionNames[i] << "\t";
        for (int k = 0; k < sectionCounts[i]; k++) {
            cout << "#";
        }
        cout << " (" << sectionCounts[i] << " 人)" << endl;
    }

    // 控制台没有图形库，这里用一条 20 格的比例条代替"饼图"，展示各分数段占比
    cout << "\n---- 分数段占比（每条 20 格，合计 100%）----" << endl;
    for (int i = 0; i < 5; i++) {
        int bars = (int)(sectionCounts[i] * 20.0 / validCount + 0.5);
        double percent = sectionCounts[i] * 100.0 / validCount;
        cout << "  " << sectionNames[i] << "\t[";
        for (int k = 0; k < 20; k++) {
            cout << (k < bars ? "#" : "-");
        }
        cout << "] " << round2(percent) << "%" << endl;
    }

    // 及格率用比例条表示
    double passRate = passCount * 100.0 / validCount;
    int barLength = (int)(passRate / 5.0);       // 20 个格代表 100%
    cout << "\n---- 及格率 ----" << endl;
    cout << "  [";
    for (int i = 0; i < 20; i++) {
        if (i < barLength) {
            cout << "#";
        }
        else {
            cout << "-";
        }
    }
    cout << "] " << round2(passRate) << "%" << endl;

    cout << "\n---- 核心学情数据 ----" << endl;
    cout << "  统计科目：" << title << endl;
    cout << "  参考人数：" << validCount << " 人" << endl;
    cout << "  平均分　：" << round2(sum / validCount) << endl;
    cout << "  最高分　：" << round2(highest) << endl;
    cout << "  最低分　：" << round2(lowest) << endl;
    cout << "  及格人数：" << passCount << " 人" << endl;
    cout << "  不及格人：" << validCount - passCount << " 人" << endl;

    ofstream fout("chart_report.txt");
    if (fout.is_open()) {
        fout << "成绩分布统计（导出时间：" << nowText() << "）" << endl;
        fout << "统计对象：" << title << endl;
        for (int i = 0; i < 5; i++) {
            fout << sectionNames[i] << "\t" << sectionCounts[i] << " 人\t"
                 << round2(sectionCounts[i] * 100.0 / validCount) << "%" << endl;
        }
        fout << "平均分：" << round2(sum / validCount)
             << "  最高分：" << round2(highest)
             << "  最低分：" << round2(lowest) << endl;
        fout << "及格人数：" << passCount
             << "  不及格人数：" << (validCount - passCount) << endl;
        fout << "及格率：" << round2(passRate) << "%" << endl;
        fout.close();
        cout << "\n统计结果已保存到 chart_report.txt" << endl;
    }

    logOperation(ROLE_ADMIN, adminAccount.getAccount(), "查看成绩分布统计");
}
