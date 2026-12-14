#include "data.h"
#include "requirements.h"
#include <fstream>

using namespace std;

// 名次 = 1 + 比我总分高的人数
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

// ---------------------------------------------------------------------------
//  导出班级学生信息
// ---------------------------------------------------------------------------
static bool exportStudentList() {
    ofstream fout("class_students.txt");
    if (!fout.is_open()) {
        cout << "无法创建 class_students.txt" << endl;
        return false;
    }
    fout << "班级学生信息（导出时间：" << nowText() << "）" << endl;
    fout << "学号\t姓名\t性别\t年级\t班级\t联系方式\t账号状态" << endl;
    for (int i = 0; i < studentCount; i++) {
        fout << students[i].getId() << "\t"
             << students[i].getName() << "\t"
             << students[i].getSex() << "\t"
             << students[i].getGrade() << "\t"
             << students[i].getClassName() << "\t"
             << students[i].getPhone() << "\t"
             << (students[i].isEnabled() ? "正常" : "已禁用") << endl;
    }
    fout.close();
    return true;
}

// ---------------------------------------------------------------------------
//  导出班级成绩单
// ---------------------------------------------------------------------------
static bool exportScoreSheet() {
    ofstream fout("class_scores.txt");
    if (!fout.is_open()) {
        cout << "无法创建 class_scores.txt" << endl;
        return false;
    }
    fout << "班级成绩单（导出时间：" << nowText() << "）" << endl;
    fout << "学号\t姓名\t性别\t年级\t班级\t联系方式\t";
    for (int i = 0; i < SUBJECT_NUM; i++) {
        fout << getSubjectName(i) << "\t";
    }
    fout << "总分\t平均分\t绩点" << endl;

    for (int i = 0; i < studentCount; i++) {
        fout << students[i].getId() << "\t"
             << students[i].getName() << "\t"
             << students[i].getSex() << "\t"
             << students[i].getGrade() << "\t"
             << students[i].getClassName() << "\t"
             << students[i].getPhone() << "\t";
        for (int j = 0; j < SUBJECT_NUM; j++) {
            if (students[i].isScoreRecorded(j)) {
                fout << students[i].getScore(j) << "\t";
            }
            else {
                fout << "--\t";
            }
        }
        fout << students[i].getTotal() << "\t"
             << round2(students[i].getAverage()) << "\t"
             << round2(students[i].getGPA()) << endl;
    }
    fout.close();
    return true;
}

// ---------------------------------------------------------------------------
//  导出排名表（按总分从高到低）
// ---------------------------------------------------------------------------
static bool exportRankTable() {
    ofstream fout("class_rank.txt");
    if (!fout.is_open()) {
        cout << "无法创建 class_rank.txt" << endl;
        return false;
    }
    fout << "班级排名表（导出时间：" << nowText() << "）" << endl;
    fout << "名次\t学号\t姓名\t总分\t平均分" << endl;

    // 先把名次算出来，再按名次 1、2、3…… 依次找出来输出
    int ranks[MAX_STUDENTS];
    for (int i = 0; i < studentCount; i++) {
        ranks[i] = totalRankOf(i);
    }
    for (int r = 1; r <= studentCount; r++) {
        for (int i = 0; i < studentCount; i++) {
            if (ranks[i] == r) {
                fout << r << "\t" << students[i].getId() << "\t"
                     << students[i].getName() << "\t"
                     << students[i].getTotal() << "\t"
                     << round2(students[i].getAverage()) << endl;
            }
        }
    }
    fout.close();
    return true;
}

// ---------------------------------------------------------------------------
//  导出统计报表
// ---------------------------------------------------------------------------
static bool exportStatsReport() {
    ofstream fout("class_stats.txt");
    if (!fout.is_open()) {
        cout << "无法创建 class_stats.txt" << endl;
        return false;
    }
    fout << "班级统计报表（导出时间：" << nowText() << "）" << endl;
    fout << "班级人数：" << studentCount << endl;
    fout << "科目\t平均分\t最高分\t最低分\t及格人数\t不及格人数\t及格率" << endl;

    for (int i = 0; i < SUBJECT_NUM; i++) {
        double sum = 0.0;
        int recorded = 0;
        double highest = -1.0;
        double lowest = -1.0;
        int passCount = 0;
        int failCount = 0;

        for (int j = 0; j < studentCount; j++) {
            double score = students[j].getScore(i);
            if (score < 0) {
                continue;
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

        double average = (recorded == 0) ? 0.0 : sum / recorded;
        double rate = (studentCount == 0) ? 0.0 : passCount * 100.0 / studentCount;

        fout << getSubjectName(i) << "\t"
             << round2(average) << "\t"
             << round2(highest) << "\t"
             << round2(lowest) << "\t"
             << passCount << "\t\t"
             << failCount << "\t\t"
             << round2(rate) << "%" << endl;
    }
    fout.close();
    return true;
}

// ---------------------------------------------------------------------------
//  一键导出四个文件
// ---------------------------------------------------------------------------
void teacherExportAll(int index) {
    cout << "\n数据导出备份" << endl;

    bool ok0 = exportStudentList();
    bool ok1 = exportScoreSheet();
    bool ok2 = exportRankTable();
    bool ok3 = exportStatsReport();

    if (ok0 && ok1 && ok2 && ok3) {
        cout << "导出成功，共生成 4 个文件：" << endl;
        cout << "  class_students.txt 班级学生信息" << endl;
        cout << "  class_scores.txt   全科成绩单" << endl;
        cout << "  class_rank.txt     排名表" << endl;
        cout << "  class_stats.txt    统计报表" << endl;
        logOperation(ROLE_TEACHER, teachers[index].getAccount(), "导出班级数据（4 个文件）");
    }
    else {
        cout << "部分文件导出失败，请检查程序所在目录是否有写入权限。" << endl;
    }
}
