 第十六周

 一、本周完成的任务（17 项）

- 学生 1 账号管理（登录、改密、登录记录）—— `src/student-1.cpp`
- 学生 2 个人信息查看 —— `src/student-2.cpp`
- 学生 3 成绩信息查询 —— `src/student-3.cpp`
- 学生 4 学业数据统计（绩点 + 三类排名）—— `src/student-4.cpp`
- 学生 5 导出个人成绩报表 —— `src/student-5.cpp`
- 教师 1 账号管理 —— `src/teacher-1.cpp`
- 教师 2 学生信息管理（名单、检索、改联系方式）—— `src/teacher-2.cpp`
- 教师 3 多科目成绩管理 —— `src/teacher-3.cpp`
- 教师 4 学业排名管理 —— `src/teacher-4.cpp`
- 教师 5 班级数据统计 —— `src/teacher-5.cpp`
- 教师 6 数据导出备份（4 个文件）—— `src/teacher-6.cpp`
- 管理员 1 全局账号管理 —— `src/admin-1.cpp`
- 管理员 2 系统权限管控 —— `src/admin-2.cpp`
- 管理员 3 全量数据管理 —— `src/admin-3.cpp`
- 进阶 1 批量导入成绩 —— `src/advanced-1.cpp`
- 进阶 2 成绩分布可视化 —— `src/advanced-2.cpp`
- 进阶 3 操作日志追溯 —— `src/advanced-3.cpp`

自定义需求 3（绩点规则）在本节点完成；自定义需求 1、2、4、5 在第十二周已完成，
本节点继续沿用。

基础文件：`src/data.h` / `src/data.cpp`（数据模型 + 全局数据 + 文件存取）、
`src/requirements.h`（17 项任务声明）、`src/main.cpp`（主程序）。

 二、与第十二周相比改了什么

数据持久化：启动时 `loadData()` 读 `students.txt` / `teachers.txt` / `admin.txt`，退出时 `saveData()` 写回；改成绩、改账号后立刻保存
账号状态持久化：数据文件增加"状态"一列，管理员禁用账号后重启仍然有效
管理员密码持久化：管理员改密或重置后写入 `admin.txt`，下次启动仍有效
登录记录恢复：启动时从 `operation.log` 恢复每人最近的登录与关键操作记录，最多 10 条
补完全部需求：学生 4/5、教师 5/6、管理员 3、进阶 1/2/3
绩点（自定义需求3）：`Student::getGPA()`：单科绩点 =(成绩-50)/10，60 分以下记 0，按学分加权
批量导入：读 `scores_import.txt`，逐行校验（学号、科目、成绩 0~100 和小数格式），失败的跳过并给出原因
可视化：控制台字符柱状图（每个 `#` 代表 1 人）+ 及格率比例条，并把统计结果存进 `chart_report.txt`
操作日志：`operation.log` 追加写入，格式 `[时间] 身份 账号 操作内容`；支持查看、按关键字检索、导出、清空
异常处理：保存文件时用 `throw string(...)` / `catch (const string &)`，文件被占用或没有写权限也不会崩溃

 三、程序运行后生成的文件

- `students.txt`：学生数据（学号、姓名、性别、年级、班级、联系方式、三科成绩、密码、状态）
- `teachers.txt`：教师数据（工号、姓名、所辖班级、密码、状态）
- `admin.txt`：管理员账号和密码
- `operation.log`：操作日志，追加写入
- `student_学号_scores.txt`：学生自己导出的成绩单
- `class_students.txt`：教师导出的班级学生信息
- `class_scores.txt` / `class_rank.txt` / `class_stats.txt`：教师导出的全科成绩单、排名表、统计报表
- `chart_report.txt`：成绩分布统计结果
- `scores_import.txt`：批量导入用的成绩文件（没有时程序会自动生成示例）
- `operation_log_export.txt`：导出的日志副本

> 这些文件都已被 `.gitignore` 忽略，不会被提交到仓库。

 四、用到的课件知识点

- 第 1~9 讲：与前面版本一致（类、数组、引用、重载、友元、运算符重载）
- 第 10 讲：公有继承 `Student / Teacher / Admin : public Person`
- 第 11 讲：虚函数、纯虚函数、抽象类、虚析构；`Person *` 统一管理三类用户
- 第 12 讲：代码复用——共有成员上移到基类，派生类只写自己特有的部分
- 第 13 讲（文件读写）：`ofstream` 写、`ifstream` 读、`ios::app` 追加、文件流状态检查
- 第 14 讲（异常处理）：文件打不开时 `throw`，在 `catch` 里提示用户
- 第 15/16 讲：未使用模板和 STL（题目要求"不做过度优化"，固定数组已经够用）

 五、编译与运行

Visual Studio 2022：新建"控制台应用"空项目 → 把 `src` 下 21 个文件全部加入 → Ctrl+F5。

bat
cd 第十六周
cl /nologo /EHsc /W3 src\*.cpp /Fe:StudentGradeSystem.exe
StudentGradeSystem.exe


也可以直接双击本目录下的 `build_and_run.bat`。

数据文件会生成在"运行程序时的当前目录"，所以建议直接在 `第十六周` 目录下运行，
不要双击其他目录里的 exe（否则数据会写到那个目录）。

用 g++ 的同学：`g++ src\*.cpp -o StudentGradeSystem.exe`，
如果中文乱码先执行 `chcp 65001`。

 六、测试账号

- 学生：账号 `20250101` ~ `20250106`，密码 `123456`
- 教师：账号 `T1001`、`T1002`，密码 `123456`
- 超级管理员：账号 `admin`，密码 `admin123`

初始数据：1 个班（计算机2501，2025级）、6 名学生（学号 `20250101` ~ `20250106`）、2 名教师、3 门课。

想体验进阶功能：用管理员登录 → 菜单 10（批量导入成绩）、11（成绩分布统计）、12（操作日志）。

 七、第一次运行会看到什么

程序目录下没有 `students.txt` 时会载入内置的 6 名学生、2 名教师；
退出时自动写出 `students.txt` / `teachers.txt` / `admin.txt`。
如果想恢复初始数据，把这三个文件（以及 `operation.log`）删掉再运行即可。
