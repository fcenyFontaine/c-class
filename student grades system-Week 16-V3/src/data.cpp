#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif

#include "data.h"
#include <fstream>
#include <sstream>      // 按整行解析数据文件
#include <ctime>        // 取当前时间（标准库函数，日志和登录记录需要）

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
        return "";
    }
    return SUBJECT_TABLE[index].name;
}

double getSubjectCredit(int index) {
    if (index < 0 || index >= SUBJECT_NUM) {
        return 0.0;
    }
    return SUBJECT_TABLE[index].credit;
}

Person::Person() {
    account = "";
    password = "";
    name = "";
    role = ROLE_STUDENT;
    enabled = true;
    recordCount = 0;
}

Person::Person(const string & acc, const string & pwd,
               const string & personName, Role personRole)
    : account(acc), password(pwd), name(personName), role(personRole) {
    enabled = true;
    recordCount = 0;
}

Person::~Person() {
}

bool Person::checkPassword(const string & pwd) const {
    return password == pwd;
}

// 用户自己修改密码
bool Person::changePassword() {
    string oldPwd;
    string newPwd;
    string confirmPwd;

    cout << "\n---- 修改密码 ----" << endl;
    cout << "请输入原密码：";
    cin >> oldPwd;
    if (!checkPassword(oldPwd)) {
        cout << "原密码错误，修改失败！" << endl;
        return false;
    }

    cout << "请输入新密码（不少于 6 位）：";
    cin >> newPwd;
    cout << "请再次输入新密码：";
    cin >> confirmPwd;

    if (newPwd != confirmPwd) {
        cout << "两次输入的新密码不一致，修改失败！" << endl;
        return false;
    }
    if ((int)newPwd.length() < 6) {
        cout << "新密码长度不足 6 位，修改失败！" << endl;
        return false;
    }

    password = newPwd;
    addLoginRecord(nowText(), "修改密码");
    cout << "密码修改成功，请牢记新密码！" << endl;
    return true;
}

void Person::changePassword(const string & newPwd) {
    password = newPwd;
}

void Person::addLoginRecord(const string & time, const string & action) {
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

void Person::showLoginRecords() const {
    cout << "\n---- 登录记录（最多显示最近 " << MAX_LOGIN_RECORDS << " 条）----" << endl;
    if (recordCount == 0) {
        cout << "暂无登录记录。" << endl;
        return;
    }
    for (int i = 0; i < recordCount; i++) {
        cout << "  " << i + 1 << ". " << loginRecords[i].time
             << "  " << loginRecords[i].action << endl;
    }
}

Student::Student()
    : Person() {
    sex = "";
    grade = "";
    className = "";
    phone = "";
    for (int i = 0; i < SUBJECT_NUM; i++) {
        scores[i] = -1;
    }
}

Student::Student(const string & id, const string & personName,
                 const string & sex, const string & grade,
                 const string & className, const string & phone,
                 const string & pwd)
    : Person(id, pwd, personName, ROLE_STUDENT) {
    this->sex = sex;
    this->grade = grade;
    this->className = className;
    this->phone = phone;
    for (int i = 0; i < SUBJECT_NUM; i++) {
        scores[i] = -1;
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

// 例：60->1.0，80->3.0，90->4.0，100->5.0
static double scoreToPoint(double score) {
    if (score < PASS_SCORE || score < 0) {
        return 0.0;
    }
    return (score - 50.0) / 10.0;
}

// 加权平均绩点 = Σ(单科绩点 × 学分) / Σ学分
double Student::getGPA() const {
    double pointSum = 0.0;
    double creditSum = 0.0;
    for (int i = 0; i < SUBJECT_NUM; i++) {
        if (scores[i] < 0) {
            continue;                       // 未录入的科目不参与计算
        }
        double credit = getSubjectCredit(i);
        pointSum = pointSum + scoreToPoint(scores[i]) * credit;
        creditSum = creditSum + credit;
    }
    if (creditSum == 0.0) {
        return 0.0;
    }
    return pointSum / creditSum;
}

// 打印成绩：单科成绩 + 总分 + 平均分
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

void Student::showInfo() const {
    cout << "\n---- 我的个人信息（只读）----" << endl;
    cout << "  学    号：" << account << endl;
    cout << "  姓    名：" << name << endl;
    cout << "  性    别：" << sex << endl;
    cout << "  年    级：" << grade << endl;
    cout << "  班    级：" << className << endl;
    cout << "  联系方式：" << phone << endl;
    cout << "  账号状态：" << (enabled ? "正常" : "已禁用") << endl;
}

ostream & operator<<(ostream & os, const Student & s) {
    os << s.account << "\t" << s.name << "\t" << s.sex << "\t" << s.grade << "\t"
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

Teacher::Teacher()
    : Person() {
    className = "";
}

Teacher::Teacher(const string & workId, const string & personName,
                 const string & className, const string & pwd)
    : Person(workId, pwd, personName, ROLE_TEACHER) {
    this->className = className;
}

void Teacher::showInfo() const {
    cout << "\n---- 教师信息 ----" << endl;
    cout << "  工    号：" << account << endl;
    cout << "  姓    名：" << name << endl;
    cout << "  所辖班级：" << className << endl;
    cout << "  账号状态：" << (enabled ? "正常" : "已禁用") << endl;
}

Admin::Admin()
    : Person("admin", "admin123", "系统管理员", ROLE_ADMIN) {
}

Admin::Admin(const string & acc, const string & pwd, const string & personName)
    : Person(acc, pwd, personName, ROLE_ADMIN) {
}

void Admin::showInfo() const {
    cout << "\n---- 管理员信息 ----" << endl;
    cout << "  账    号：" << account << endl;
    cout << "  姓    名：" << name << endl;
    cout << "  权    限：" << "账号管理 + 权限管控（全部功能）" << endl;
}

Student students[MAX_STUDENTS];
int studentCount = 0;
Teacher teachers[MAX_TEACHERS];
int teacherCount = 0;
Admin adminAccount;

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
        students[i].addLoginRecord("2026-10-20 08:30", "登录成功");
        students[i].addLoginRecord("2026-10-22 19:12", "登录成功");
    }

    teachers[0] = Teacher("T1001", "张老师", "计算机2501", "123456");
    teachers[1] = Teacher("T1002", "王老师", "计算机2501", "123456");
    teacherCount = 2;
    teachers[0].addLoginRecord("2026-10-21 09:05", "登录成功");
    teachers[1].addLoginRecord("2026-10-23 14:40", "登录成功");

    adminAccount = Admin("admin", "admin123", "系统管理员");
    adminAccount.addLoginRecord("2026-10-24 10:00", "登录成功");
}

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

// ---- 账号查找 ----
int findStudentIndex(const string & account) {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].getAccount() == account) {
            return i;
        }
    }
    return -1;
}

int findTeacherIndex(const string & account) {
    for (int i = 0; i < teacherCount; i++) {
        if (teachers[i].getAccount() == account) {
            return i;
        }
    }
    return -1;
}

// 账号是否已存在（新增账号时防止重复）
bool accountExists(const string & account) {
    if (findStudentIndex(account) >= 0 || findTeacherIndex(account) >= 0) {
        return true;
    }
    return adminAccount.getAccount() == account;
}

// 当前时间文本，例如 "2026-12-13 21:30:05"
//       但"登录记录、操作日志要带时间"必须用到它们，所以放在这里统一封装。
string nowText() {
    time_t now = time(0);
    struct tm * info = localtime(&now);
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", info);
    return string(buf);
}

// ---------------------------------------------------------------------------
//  保存全部数据到文本文件
//  文件格式（空格分隔，一行一条记录，第一行是条数）：
//      students.txt : 学号 姓名 性别 年级 班级 联系方式 高数 英语 程序设计 密码 状态
//      teachers.txt : 工号 姓名 所辖班级 密码 状态
//      admin.txt    : 管理员账号 密码
//          这样程序不会直接崩溃。
// ---------------------------------------------------------------------------
bool saveData() {
    try {
        ofstream fout("students.txt");
        if (!fout.is_open()) {
            throw string("无法创建文件 students.txt");
        }
        fout << studentCount << endl;
        for (int i = 0; i < studentCount; i++) {
            fout << students[i].getId() << " "
                 << students[i].getName() << " "
                 << students[i].getSex() << " "
                 << students[i].getGrade() << " "
                 << students[i].getClassName() << " "
                 << students[i].getPhone() << " "
                 << students[i].getScore(0) << " "
                 << students[i].getScore(1) << " "
                 << students[i].getScore(2) << " "
                 << students[i].getPassword() << " "
                 << (students[i].isEnabled() ? 1 : 0) << endl;
        }
        fout.close();

        ofstream fteach("teachers.txt");
        if (!fteach.is_open()) {
            throw string("无法创建文件 teachers.txt");
        }
        fteach << teacherCount << endl;
        for (int i = 0; i < teacherCount; i++) {
            fteach << teachers[i].getAccount() << " "
                   << teachers[i].getName() << " "
                   << teachers[i].getClassName() << " "
                   << teachers[i].getPassword() << " "
                   << (teachers[i].isEnabled() ? 1 : 0) << endl;
        }
        fteach.close();

        // 管理员只有一个账号，单独存一行，改密或重置后下次启动仍然有效
        ofstream fadmin("admin.txt");
        if (!fadmin.is_open()) {
            throw string("无法创建文件 admin.txt");
        }
        fadmin << adminAccount.getAccount() << " " << adminAccount.getPassword() << endl;
        fadmin.close();
        return true;
    }
    catch (const string & msg) {
        cout << "【异常】数据保存失败：" << msg << endl;
        return false;
    }
}

// ---------------------------------------------------------------------------
//  从文本文件读回数据
//  用 ifstream + getline 一行一行读，再用 istringstream 拆成字段；
// ---------------------------------------------------------------------------
bool loadData() {
    ifstream fin("students.txt");
    if (!fin.is_open()) {
        return false;                       // 还没有数据文件，用内置初始数据
    }

    string line;
    if (!getline(fin, line)) {
        fin.close();
        return false;
    }
    istringstream countIn(line);
    int n = 0;
    countIn >> n;
    if (countIn.fail() || n < 0 || n > MAX_STUDENTS) {
        fin.close();
        return false;
    }

    for (int i = 0; i < n; i++) {
        if (!getline(fin, line)) {
            fin.close();
            return false;
        }
        if (line.empty()) {
            i--;
            continue;
        }

        istringstream iss(line);
        string id;
        string name;
        string sex;
        string grade;
        string className;
        string phone;
        double s0;
        double s1;
        double s2;
        string pwd;
        int enabledFlag = 1;

        iss >> id >> name >> sex >> grade >> className >> phone
            >> s0 >> s1 >> s2 >> pwd;
        if (iss.fail()) {
            fin.close();
            return false;
        }
        iss >> enabledFlag;                 // 旧格式没有这一列，读不到就保持启用

        Student st(id, name, sex, grade, className, phone, pwd);
        st.setEnabled(enabledFlag != 0);
        if (s0 >= 0) {
            st.setScore(0, s0);             // -1 表示未录入，保持不动
        }
        if (s1 >= 0) {
            st.setScore(1, s1);
        }
        if (s2 >= 0) {
            st.setScore(2, s2);
        }
        students[i] = st;
    }
    studentCount = n;
    fin.close();

    ifstream fteach("teachers.txt");
    if (!fteach.is_open()) {
        return false;
    }
    if (!getline(fteach, line)) {
        fteach.close();
        return false;
    }
    istringstream teacherCountIn(line);
    int m = 0;
    teacherCountIn >> m;
    if (teacherCountIn.fail() || m < 0 || m > MAX_TEACHERS) {
        fteach.close();
        return false;
    }
    for (int i = 0; i < m; i++) {
        if (!getline(fteach, line)) {
            fteach.close();
            return false;
        }
        if (line.empty()) {
            i--;
            continue;
        }

        istringstream iss(line);
        string account;
        string name;
        string className;
        string pwd;
        int enabledFlag = 1;

        iss >> account >> name >> className >> pwd;
        if (iss.fail()) {
            fteach.close();
            return false;
        }
        iss >> enabledFlag;

        teachers[i] = Teacher(account, name, className, pwd);
        teachers[i].setEnabled(enabledFlag != 0);
    }
    teacherCount = m;
    fteach.close();

    // 管理员密码（没有 admin.txt 时保留内置的 admin123）
    ifstream fadmin("admin.txt");
    if (fadmin.is_open()) {
        string account;
        string pwd;
        if (fadmin >> account >> pwd) {
            if (account == adminAccount.getAccount()) {
                adminAccount.setPassword(pwd);
            }
        }
        fadmin.close();
    }
    return true;
}

// ---------------------------------------------------------------------------
//  从 operation.log 恢复每人的最近登录与关键操作记录
//  日志格式：[时间] 身份 账号 操作内容
// ---------------------------------------------------------------------------
void loadLoginRecordsFromLog() {
    ifstream fin("operation.log");
    if (!fin.is_open()) {
        return;
    }

    string line;
    while (getline(fin, line)) {
        if (line.length() < 4 || line[0] != '[') {
            continue;
        }
        string::size_type close = line.find(']');
        if (close == string::npos) {
            continue;
        }
        string time = line.substr(1, close - 1);
        string rest = line.substr(close + 1);

        string::size_type p = rest.find_first_not_of(' ');
        if (p == string::npos) {
            continue;
        }
        string::size_type roleEnd = rest.find(' ', p);
        if (roleEnd == string::npos) {
            continue;
        }
        string::size_type accStart = rest.find_first_not_of(' ', roleEnd);
        if (accStart == string::npos) {
            continue;
        }
        string::size_type accEnd = rest.find(' ', accStart);
        if (accEnd == string::npos) {
            continue;
        }
        string account = rest.substr(accStart, accEnd - accStart);
        string::size_type actStart = rest.find_first_not_of(' ', accEnd);
        string action = (actStart == string::npos) ? "" : rest.substr(actStart);
        if (!action.empty() && action[action.length() - 1] == '\r') {
            action.erase(action.length() - 1);
        }

        int s = findStudentIndex(account);
        if (s >= 0) {
            students[s].addLoginRecord(time, action);
            continue;
        }
        int t = findTeacherIndex(account);
        if (t >= 0) {
            teachers[t].addLoginRecord(time, action);
            continue;
        }
        if (adminAccount.getAccount() == account) {
            adminAccount.addLoginRecord(time, action);
        }
    }
    fin.close();
}
