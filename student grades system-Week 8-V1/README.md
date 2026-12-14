第八周

 一、本周完成的任务（6 项）

按"各角色的登录及修改部分"安排：先把学生、教师两个角色的登录、改密、
修改学生信息、修改成绩做出来，同时保留学生查看个人信息和查看成绩两个只读入口，
为第十二周继续扩展打基础。管理员角色按课程进度在第十二周加入。

- 学生 1 账号管理（登录、修改密码、查看登录记录）—— `src/student-1.cpp`
- 学生 2 个人信息查看（只读）—— `src/student-2.cpp`
- 学生 3 成绩信息查询（单科、总分、平均分）—— `src/student-3.cpp`
- 教师 1 账号管理（登录、修改密码）—— `src/teacher-1.cpp`
- 教师 2 学生信息管理（名单、模糊检索、改联系方式）—— `src/teacher-2.cpp`
- 教师 3 多科目成绩管理（录入 / 修改，0~100 校验）—— `src/teacher-3.cpp`

另外还有四个"基础文件"：

- `src/data.h` / `src/data.cpp`：数据模型（Student、Teacher 类）、全局数据表、公共小函数
- `src/requirements.h`：本版 6 项任务的函数声明（功能清单）
- `src/main.cpp`：主程序：登录身份选择 + 两个角色的菜单，把 6 个任务文件组装起来

> 目录下还带有 `.gitignore`，用于忽略编译产物。

 二、用到的课件知识点

- 第 1 讲（头文件保护、多文件编译）：所有头文件用 `#ifndef`；`cl`/`g++` 一次编译多个 `.cpp`
- 第 2 讲（`cin`/`cout`、命名空间、函数声明与定义分离）：`requirements.h` 只放函数声明，实现放在各自 `.cpp`
- 第 3 讲（`const` 常量、字符与 ASCII、类型转换）：`MAX_STUDENTS` 等常量；`readChoice()` 用 `token[i] - '0'` 把字符转成数字
- 第 4 讲（数组、结构体、`string`）：学生/教师数组、`LoginRecord` 结构体、`string` 的 `==` 比较与下标
- 第 5 讲（函数、引用参数）：`studentLogin(int & index)` 用引用把下标带回调用处
- 第 6 讲（类与对象、构造函数、`const` 成员函数、封装）：`Student` / `Teacher` 类；成绩 0~100 的校验写在 `setScore()` 里
- 第 7 讲（友元函数）：`operator<<` 声明为 `Student` 的友元，才能访问私有成员
- 第 8 讲（运算符重载）：`cout << students[i]` 直接输出一行学生信息
- 自定义需求（登录记录、密码规则）：`addLoginRecord()`；改密码要核对原密码、长度不少于 6 位

 三、编译与运行

Visual Studio 2022：新建"控制台应用"空项目 → 把 `src` 下 10 个文件全部
"添加现有项" → Ctrl+F5。

命令行（MSVC）：

bat
cd 第八周
cl /nologo /EHsc /W3 src\*.cpp /Fe:StudentGradeSystem.exe
StudentGradeSystem.exe


MinGW / g++：

bat
cd 第八周
g++ src\*.cpp -o StudentGradeSystem.exe
StudentGradeSystem.exe


也可以直接双击本目录下的 `build_and_run.bat`。

> 源码是 **UTF-8 带 BOM**：VS 能正确识别中文注释，程序输出是 GBK，在中文控制台里不会乱码。
> 用 g++ 编译时如果中文显示乱码，先执行 `chcp 65001` 再运行。

 四、测试账号

- 学生：账号 `20250101` ~ `20250106`，密码 `123456`
- 教师：账号 `T1001`、`T1002`，密码 `123456`

初始数据：1 个班（计算机2501，2025级）、6 名学生（学号 `20250101` ~ `20250106`）、3 门课
（高等数学 4 学分、大学英语 3 学分、程序设计 3 学分）。
