#ifndef DATA_H_
#define DATA_H_

#include <iostream>
#include <string>

const int MAX_STUDENTS = 60;
const int MAX_TEACHERS = 5;
const int SUBJECT_NUM = 3;
const int MAX_LOGIN_RECORDS = 10;
const double PASS_SCORE = 60.0;

enum Role {
    ROLE_STUDENT = 1,
    ROLE_TEACHER = 2,
    ROLE_ADMIN   = 3
};

struct LoginRecord {
    std::string time;
    std::string action;
};

// ---- 科目表 ----
std::string getSubjectName(int index);
double getSubjectCredit(int index);

class Person {
public:
    Person();
    Person(const std::string & acc, const std::string & pwd,
           const std::string & personName, Role personRole);

    virtual ~Person();

    // ---- 账号相关 ----
    std::string getAccount() const { return account; }
    std::string getName() const { return name; }
    Role getRole() const { return role; }
    bool isEnabled() const { return enabled; }        // 账号是否可用（管理员可以禁用）
    void setEnabled(bool flag) { enabled = flag; }

    bool checkPassword(const std::string & pwd) const;
    bool changePassword();                 // 返回是否修改成功，便于记录日志
    void changePassword(const std::string & newPwd);

    std::string getPassword() const { return password; }
    void setPassword(const std::string & p) { password = p; }
    void setName(const std::string & n) { name = n; }

    // ---- 登录记录 ----
    void addLoginRecord(const std::string & time, const std::string & action);
    void showLoginRecords() const;

    virtual void showInfo() const = 0;                 // 显示个人信息
    virtual std::string getRoleName() const = 0;       // 角色名称（学生 / 教师 / 超级管理员）

protected:
    std::string account;      // 账号（学号 / 工号 / 管理员账号）
    std::string password;
    std::string name;
    Role role;
    bool enabled;
    LoginRecord loginRecords[MAX_LOGIN_RECORDS];
    int recordCount;
};

class Student : public Person {
public:
    Student();
    Student(const std::string & id, const std::string & personName,
            const std::string & sex, const std::string & grade,
            const std::string & className, const std::string & phone,
            const std::string & pwd);

    // 学号就是登录账号，直接使用基类的 account（派生类可以用 protected 成员）
    std::string getId() const { return account; }
    std::string getSex() const { return sex; }
    std::string getGrade() const { return grade; }
    std::string getClassName() const { return className; }
    std::string getPhone() const { return phone; }
    void setPhone(const std::string & newPhone) { phone = newPhone; }
    void setSex(const std::string & s) { sex = s; }              // 管理员修正备案信息用
    void setGrade(const std::string & g) { grade = g; }
    void setClassName(const std::string & c) { className = c; }

    // 成绩相关
    double getScore(int subject) const;
    bool setScore(int subject, double value);       // 0~100 校验在这里，外界绕不过去
    bool isScoreRecorded(int subject) const;
    double getTotal() const;
    double getAverage() const;
    double getGPA() const;
    void showScores() const;                        // 按"一科一行"打印成绩

    void showInfo() const;
    std::string getRoleName() const { return "学生"; }

    friend std::ostream & operator<<(std::ostream & os, const Student & s);

private:
    std::string sex;
    std::string grade;
    std::string className;
    std::string phone;
    double scores[SUBJECT_NUM];
};

class Teacher : public Person {
public:
    Teacher();
    Teacher(const std::string & workId, const std::string & personName,
            const std::string & className, const std::string & pwd);

    std::string getClassName() const { return className; }   // 所辖班级

    void showInfo() const;
    std::string getRoleName() const { return "教师"; }

private:
    std::string className;
};

class Admin : public Person {
public:
    Admin();
    Admin(const std::string & acc, const std::string & pwd, const std::string & personName);

    void showInfo() const;
    std::string getRoleName() const { return "超级管理员"; }
};

extern Student students[MAX_STUDENTS];
extern int studentCount;
extern Teacher teachers[MAX_TEACHERS];
extern int teacherCount;
extern Admin adminAccount;          // 系统里唯一的管理员

void initData();

// ---- 公共小函数 ----
int readChoice();
bool readDouble(double & value);
bool containsText(const std::string & text, const std::string & key);
double round2(double value);

// ---- 账号管理的公共辅助：在数组里按账号找下标，找不到返回 -1 ----
int findStudentIndex(const std::string & account);
int findTeacherIndex(const std::string & account);
bool accountExists(const std::string & account);

std::string nowText();          // 返回 "2026-12-13 21:30:05" 这样的时间文本
bool saveData();                // 把学生、教师、管理员数据保存到 students.txt / teachers.txt / admin.txt
bool loadData();                // 从这两个文件读回来，文件不存在返回 false
void loadLoginRecordsFromLog(); // 启动时从 operation.log 恢复最近登录/操作记录

// ---- 输入是否已经结束（用文件重定向读到末尾、或者按了 Ctrl+Z 时为 true）----
// 菜单和"反复输入直到合法"的循环用它判断，避免读不到输入还在死循环
bool isInputClosed();

#endif
