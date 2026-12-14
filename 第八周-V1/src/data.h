#ifndef DATA_H_
#define DATA_H_

#include <iostream>
#include <string>

const int MAX_STUDENTS = 60;        // 学生人数上限
const int MAX_TEACHERS = 5;         // 教师人数上限
const int SUBJECT_NUM = 3;          // 科目数量（题目假设所有学生选修科目相同）
const int MAX_LOGIN_RECORDS = 10;   // 每人最多保留的登录记录条数
const double PASS_SCORE = 60.0;     // 及格线

struct LoginRecord {
    std::string time;      // 时间
    std::string action;    // 操作内容
};

// ---- 科目表：3 门科目对全体学生都一样，用两个小函数对外提供 ----
std::string getSubjectName(int index);       // 第 index 门课的名字
double getSubjectCredit(int index);          // 第 index 门课的学分

class Student {
public:
    Student();                              // 默认构造函数（数组需要它）
    Student(const std::string & id, const std::string & personName,
            const std::string & sex, const std::string & grade,
            const std::string & className, const std::string & phone,
            const std::string & pwd);

    std::string getId() const { return id; }
    std::string getName() const { return name; }
    std::string getSex() const { return sex; }
    std::string getGrade() const { return grade; }
    std::string getClassName() const { return className; }
    std::string getPhone() const { return phone; }
    void setPhone(const std::string & newPhone) { phone = newPhone; }

    // ---- 账号相关 ----
    bool checkPassword(const std::string & pwd) const;      // 校验密码对不对
    void changePassword(const std::string & newPwd);        // 改成新密码

    void addLoginRecord(const std::string & time, const std::string & action);
    void showLoginRecords() const;

    // ---- 成绩相关 ----
    double getScore(int subject) const;                     // -1 表示这一科还没录入
    bool setScore(int subject, double value);               // 录入/修改成绩（带 0~100 校验）
    bool isScoreRecorded(int subject) const;
    double getTotal() const;                                // 总分
    double getAverage() const;                              // 平均分

    // ---- 显示 ----
    void showInfo() const;                                  // 打印个人信息
    void showScores() const;                                // 打印各科成绩

    friend std::ostream & operator<<(std::ostream & os, const Student & s);

private:
    std::string id;             // 学号
    std::string name;           // 姓名
    std::string sex;            // 性别
    std::string grade;          // 年级
    std::string className;      // 班级
    std::string phone;          // 联系方式
    std::string password;       // 登录密码
    double scores[SUBJECT_NUM];
    LoginRecord loginRecords[MAX_LOGIN_RECORDS];
    int recordCount;            // 已保存了几条登录记录
};

class Teacher {
public:
    Teacher();
    Teacher(const std::string & workId, const std::string & personName,
            const std::string & className, const std::string & pwd);

    std::string getAccount() const { return account; }      // 工号
    std::string getName() const { return name; }
    std::string getClassName() const { return className; }  // 所辖班级

    bool checkPassword(const std::string & pwd) const;
    void changePassword(const std::string & newPwd);
    void showInfo() const;

private:
    std::string account;        // 工号（充当登录账号）
    std::string name;
    std::string className;
    std::string password;
};

extern Student students[MAX_STUDENTS];
extern int studentCount;
extern Teacher teachers[MAX_TEACHERS];
extern int teacherCount;

void initData();        // 准备初始数据（程序启动时调用一次）

int readChoice();                                   // 读一个整数菜单选项，非法返回 -1
bool readDouble(double & value);
bool containsText(const std::string & text, const std::string & key);   // 模糊检索
double round2(double value);                        // 保留两位小数，用于显示

// ---- 输入是否已经结束（用文件重定向读到末尾、或者按了 Ctrl+Z 时为 true）----
// 菜单和"反复输入直到合法"的循环用它判断，避免读不到输入还在死循环
bool isInputClosed();

#endif
