#include "data.h"
#include "requirements.h"

using namespace std;

// ---------------------------------------------------------------------------
//  查询本人成绩
//  实现原理：单科成绩、总分、平均分的计算都封装在 Student 类里，
//            这里负责把结果按"一科一行"的形式打印出来，
//            最后再统计"已录入了几科"，方便学生判断是不是还有科目没出分。
// ---------------------------------------------------------------------------
void studentShowMyScores(int index) {
    cout << "\n成绩信息查询" << endl;

    students[index].showScores();      // 打印各科成绩、总分、平均分

    // 统计已录入的科目数量（未录入的科目显示为 -- ，不计入总分）
    int recorded = 0;
    for (int i = 0; i < SUBJECT_NUM; i++) {
        if (students[index].isScoreRecorded(i)) {
            recorded++;
        }
    }
    cout << "  已录入科目：" << recorded << " / " << SUBJECT_NUM << endl;
    if (recorded < SUBJECT_NUM) {
        cout << "  提示：还有科目成绩未录入，请等待教师录入后再查看。" << endl;
    }
    logOperation(ROLE_STUDENT, students[index].getId(), "查看个人成绩");
}
