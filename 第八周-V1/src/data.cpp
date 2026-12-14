#include "data.h"

using namespace std;

struct Subject {
    string name;
    double credit;
};

static const Subject SUBJECT_TABLE[SUBJECT_NUM] = {
    { "高等数学", 4.0 },
    { "大学英语", 3.0 },
    { "程序设计", 3.0 }
};

string getSubjectName(int index) {
    if (index < 0 || index >= SUBJECT_NUM) {
        return "";                       // 下标越界保护
    }
    return SUBJECT_TABLE[index].name;
}

double getSubjectCredit(int index) {
    if (index < 0 || index >= SUBJECT_NUM) {
        return 0.0;
    }
    return SUBJECT_TABLE[index].credit;
}

Student::Student() {
    id = "";
    name = "";
    sex = "";
    grade = "";
    className = "";
    phone = "";
    password = "";
    for (int i = 0; i < SUBJECT_NUM; i++) {
        scores[i] = -1;                  // -1 表示"还没录入成绩"
    }
    recordCount = 0;
}

Student::Student(const string & id, const string & personName,
                 const string & sex, const string & grade,
                 const string & className, const string & phone,
                 const string & pwd)
    : id(id), name(personName), sex(sex), grade(grade),
      className(className), phone(phone), password(pwd) {
    for (int i = 0; i < SUBJECT_NUM; i++) {
        scores[i] = -1;
    }
    recordCount = 0;
}

bool Student::checkPassword(const string & pwd) const {
    return password == pwd;
}

void Student::changePassword(const string & newPwd) {
    password = newPwd;
}

// 追加一条登录记录：数组满了就把整体向前挪一格，丢掉最旧的一条
void Student::addLoginRecord(const string & time, const string & action) {
    if (recordCount < MAX_LOGIN_RECORDS) {
        loginRecords[recordCount].time = time;
        loginRecords[recordCount].action = action;
        recordCount++;
    }
    else {
        for (int i = 0; i < MAX_LOGIN_RECORDS - 1; i++) {
            loginRecords[i] = loginRecords[i + 1];
        }
        loginRecords[MAX_LOGIN_RECORDS - 1].time = time;
        loginRecords[MAX_LOGIN_RECORDS - 1].action = action;
    }
}

void Student::showLoginRecords() const {
    cout << "\n---- 我的登录记录（最多显示最近 " << MAX_LOGIN_RECORDS << " 条）----" << endl;
    if (recordCount == 0) {
        cout << "暂无登录记录。" << endl;
        return;
    }
    for (int i = 0; i < recordCount; i++) {
        cout << "  " << i + 1 << ". " << loginRecords[i].time
             << "  " << loginRecords[i].action << endl;
    }
}

double Student::getScore(int subject) const {
    if (subject < 0 || subject >= SUBJECT_NUM) {
        return -1;
    }
    return scores[subject];
}

bool Student::isScoreRecorded(int subject) const {
    if (subject < 0 || subject >= SUBJECT_NUM) {
        return false;
    }
    return scores[subject] >= 0;
}

bool Student::setScore(int subject, double value) {
    if (subject < 0 || subject >= SUBJECT_NUM) {
        return false;
    }
    if (value < 0.0 || value > 100.0) {
        return false;
    }
    scores[subject] = value;
    return true;
}

double Student::getTotal() const {
    double total = 0.0;
    for (int i = 0; i < SUBJECT_NUM; i++) {
        if (scores[i] >= 0) {
            total = total + scores[i];
        }
    }
    return total;
}

double Student::getAverage() const {
    int count = 0;
    for (int i = 0; i < SUBJECT_NUM; i++) {
        if (scores[i] >= 0) {
            count++;
        }
    }
    if (count == 0) {
        return 0.0;
    }
    return getTotal() / count;
}

void Student::showInfo() const {
    cout << "\n---- 我的个人信息（只读）----" << endl;
    cout << "  学    号：" << id << endl;
    cout << "  姓    名：" << name << endl;
    cout << "  性    别：" << sex << endl;
    cout << "  年    级：" << grade << endl;
    cout << "  班    级：" << className << endl;
    cout << "  联系方式：" << phone << endl;
}

void Student::showScores() const {
    cout << "\n---- 我的成绩 ----" << endl;
    for (int i = 0; i < SUBJECT_NUM; i++) {
        cout << "  " << getSubjectName(i) << "（" << getSubjectCredit(i) << " 学分）：";
        if (isScoreRecorded(i)) {
            cout << scores[i] << " 分";
            if (scores[i] < PASS_SCORE) {
                cout << "  不及格";
            }
        }
        else {
            cout << "尚未录入";
        }
        cout << endl;
    }
    cout << "  ------------------------------" << endl;
    cout << "  总    分：" << getTotal() << endl;
    cout << "  平 均 分：" << round2(getAverage()) << endl;
}

ostream & operator<<(ostream & os, const Student & s) {
    os << s.id << "\t" << s.name << "\t" << s.sex << "\t" << s.grade << "\t"
       << s.className << "\t" << s.phone << "\t";
    for (int i = 0; i < SUBJECT_NUM; i++) {
        if (s.scores[i] >= 0) {
            os << s.scores[i] << "\t";
        }
        else {
            os << "--\t";
        }
    }
    os << round2(s.getTotal()) << "\t" << round2(s.getAverage());
    return os;
}

Teacher::Teacher() {
    account = "";
    name = "";
    className = "";
    password = "";
}

Teacher::Teacher(const string & workId, const string & personName,
                 const string & className, const string & pwd)
    : account(workId), name(personName), className(className), password(pwd) {
}

bool Teacher::checkPassword(const string & pwd) const {
    return password == pwd;
}

void Teacher::changePassword(const string & newPwd) {
    password = newPwd;
}

void Teacher::showInfo() const {
    cout << "\n---- 教师信息 ----" << endl;
    cout << "  工    号：" << account << endl;
    cout << "  姓    名：" << name << endl;
    cout << "  所辖班级：" << className << endl;
}

Student students[MAX_STUDENTS];
int studentCount = 0;
Teacher teachers[MAX_TEACHERS];
int teacherCount = 0;

// 准备"一份已经存在的数据表"：6 名学生、2 名教师、3 门课
void initData() {
    students[0] = Student("20250101", "李明", "男", "2025级", "计算机2501", "13800000001", "123456");
    students[1] = Student("20250102", "王芳", "女", "2025级", "计算机2501", "13800000002", "123456");
    students[2] = Student("20250103", "赵强", "男", "2025级", "计算机2501", "13800000003", "123456");
    students[3] = Student("20250104", "孙悦", "女", "2025级", "计算机2501", "13800000004", "123456");
    students[4] = Student("20250105", "周涛", "男", "2025级", "计算机2501", "13800000005", "123456");
    students[5] = Student("20250106", "吴敏", "女", "2025级", "计算机2501", "13800000006", "123456");
    studentCount = 6;

    double initScores[6][SUBJECT_NUM] = {
        { 92, 85, 88 },
        { 78, 91, 84 },
        { 56, 62, 70 },
        { 88, 79, 95 },
        { 45, 58, 61 },
        { 66, 73, 69 }
    };
    for (int i = 0; i < studentCount; i++) {
        for (int j = 0; j < SUBJECT_NUM; j++) {
            students[i].setScore(j, initScores[i][j]);
        }
    }

    for (int i = 0; i < studentCount; i++) {
        students[i].addLoginRecord("2026-10-20 08:30", "登录成功");
        students[i].addLoginRecord("2026-10-22 19:12", "登录成功");
    }

    teachers[0] = Teacher("T1001", "张老师", "计算机2501", "123456");
    teachers[1] = Teacher("T1002", "王老师", "计算机2501", "123456");
    teacherCount = 2;
}

// 读一个整数菜单选项：先读成字符串再逐个字符检查，
// 输入流是否已经结束（用文件重定向读到末尾、或者按了 Ctrl+Z）
static bool inputClosed = false;

bool isInputClosed() {
    return inputClosed;
}

int readChoice() {
    string token;
    cin >> token;
    if (token.empty()) {
        // 读不到内容说明输入已经结束，返回 0 相当于"退出当前菜单"，
        // 这样菜单会一层层退出，不会在死循环里一直刷"输入无效"
        inputClosed = true;
        return 0;
    }
    int value = 0;
    for (int i = 0; i < (int)token.length(); i++) {
        if (token[i] < '0' || token[i] > '9') {
            return -1;
        }
        value = value * 10 + (token[i] - '0');
    }
    return value;
}

// 读一个数字（允许小数），成功返回 true
bool readDouble(double & value) {
    string token;
    cin >> token;
    if (token.empty()) {
        inputClosed = true;      // 输入已结束，让调用它的循环跳出
        return false;
    }
    int length = (int)token.length();
    int dotCount = 0;
    int dotPos = -1;
    for (int i = 0; i < length; i++) {
        if (token[i] == '.') {
            dotCount++;
            dotPos = i;
        }
        else if (token[i] < '0' || token[i] > '9') {
            return false;
        }
    }
    if (dotCount > 1) {
        return false;
    }

    int intEnd = (dotPos == -1) ? length : dotPos;
    double intPart = 0.0;
    for (int i = 0; i < intEnd; i++) {
        intPart = intPart * 10 + (token[i] - '0');
    }

    double fracPart = 0.0;
    if (dotPos != -1) {
        double weight = 0.1;
        for (int i = dotPos + 1; i < length; i++) {
            fracPart = fracPart + (token[i] - '0') * weight;
            weight = weight / 10.0;
        }
    }

    value = intPart + fracPart;
    return true;
}

// 模糊检索：判断 text 里是否包含 key（例如用 "李" 匹配 "李明"）
bool containsText(const string & text, const string & key) {
    if (key.length() == 0) {
        return true;
    }
    if (key.length() > text.length()) {
        return false;
    }
    int textLength = (int)text.length();
    int keyLength = (int)key.length();
    for (int start = 0; start + keyLength <= textLength; start++) {
        bool matched = true;
        for (int j = 0; j < keyLength; j++) {
            if (text[start + j] != key[j]) {
                matched = false;
                break;
            }
        }
        if (matched) {
            return true;
        }
    }
    return false;
}

double round2(double value) {
    double scaled = value * 100.0;
    long long temp = (long long)(scaled + 0.5);
    return (double)temp / 100.0;
}
