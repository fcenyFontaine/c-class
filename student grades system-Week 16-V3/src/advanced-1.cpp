#include "data.h"
#include "requirements.h"
#include <fstream>

using namespace std;

// 文件不存在时，生成一个示例文件，方便老师照着改
static void createSampleFile() {
    ofstream fout("scores_import.txt");
    if (!fout.is_open()) {
        cout << "无法创建示例文件 scores_import.txt" << endl;
        return;
    }
    fout << "20250101 1 95" << endl;
    fout << "20250101 2 90" << endl;
    fout << "20250102 1 85" << endl;
    fout.close();
    cout << "已在程序目录下生成示例文件 scores_import.txt，修改内容后重新执行本功能即可。" << endl;
}

// ---------------------------------------------------------------------------
//  批量导入成绩
// ---------------------------------------------------------------------------
void adminImportScores() {
    cout << "\n批量导入成绩" << endl;
    cout << "文件：scores_import.txt（每行：学号 科目序号 成绩）" << endl;

    ifstream fin("scores_import.txt");
    if (!fin.is_open()) {
        cout << "没有找到 scores_import.txt。" << endl;
        createSampleFile();
        return;
    }

    int successCount = 0;
    int failCount = 0;
    int lineNo = 0;
    char buf[256];

    while (fin.getline(buf, 256)) {
        lineNo++;
        string line(buf);
        if ((int)line.length() == 0) {
            continue;                        // 空行跳过
        }

        // 把这一行拆成 学号、科目、成绩 三个部分
        int firstSpace = -1;
        int secondSpace = -1;
        for (int i = 0; i < (int)line.length(); i++) {
            if (line[i] == ' ') {
                if (firstSpace == -1) {
                    firstSpace = i;
                }
                else if (secondSpace == -1) {
                    secondSpace = i;
                }
            }
        }
        if (firstSpace < 0 || secondSpace < 0) {
            cout << "第 " << lineNo << " 行格式不对，已跳过：" << line << endl;
            failCount++;
            continue;
        }

        string id = line.substr(0, firstSpace);
        string subjectText = line.substr(firstSpace + 1, secondSpace - firstSpace - 1);
        string scoreText = line.substr(secondSpace + 1);

        int subjectNo = 0;
        for (int i = 0; i < (int)subjectText.length(); i++) {
            if (subjectText[i] < '0' || subjectText[i] > '9') {
                subjectNo = -1;
                break;
            }
            subjectNo = subjectNo * 10 + (subjectText[i] - '0');
        }

        double score = 0.0;
        bool scoreOk = true;
        int dotCount = 0;
        for (int i = 0; i < (int)scoreText.length(); i++) {
            if (scoreText[i] == '.') {
                dotCount++;
            }
            else if (scoreText[i] < '0' || scoreText[i] > '9') {
                scoreOk = false;
                break;
            }
        }
        if (scoreText.empty() || scoreText == "." || dotCount > 1) {
            scoreOk = false;                 // 空串、单独的小数点、多个小数点都算非法
        }
        if (scoreOk) {
            score = 0.0;
            double weight = 0.1;
            bool afterDot = false;
            for (int i = 0; i < (int)scoreText.length(); i++) {
                if (scoreText[i] == '.') {
                    afterDot = true;
                }
                else if (!afterDot) {
                    score = score * 10 + (scoreText[i] - '0');
                }
                else {
                    score = score + (scoreText[i] - '0') * weight;
                    weight = weight / 10.0;
                }
            }
        }

        // 逐项校验
        int target = findStudentIndex(id);
        if (target < 0) {
            cout << "第 " << lineNo << " 行：学号 " << id << " 不存在，已跳过。" << endl;
            failCount++;
            continue;
        }
        if (subjectNo < 1 || subjectNo > SUBJECT_NUM) {
            cout << "第 " << lineNo << " 行：科目序号 " << subjectNo << " 无效，已跳过。" << endl;
            failCount++;
            continue;
        }
        if (!scoreOk || !students[target].setScore(subjectNo - 1, score)) {
            cout << "第 " << lineNo << " 行：成绩 " << scoreText << " 非法（必须是 0~100），已跳过。" << endl;
            failCount++;
            continue;
        }

        successCount++;
    }
    fin.close();

    cout << "\n导入完成：成功 " << successCount << " 条，失败 " << failCount << " 条。" << endl;

    if (successCount > 0) {
        saveData();
        logOperation(ROLE_ADMIN, adminAccount.getAccount(), "批量导入成绩");
    }
}
