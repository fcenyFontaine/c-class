 第十二周

 一、本周完成的任务（9 项）

- 学生 1 账号管理（登录、改密、登录记录）—— `src/student-1.cpp`
- 学生 2 个人信息查看 —— `src/student-2.cpp`
- 学生 3 成绩信息查询 —— `src/student-3.cpp`
- 教师 1 账号管理 —— `src/teacher-1.cpp`
- 教师 2 学生信息管理（名单、检索、改联系方式）—— `src/teacher-2.cpp`
- 教师 3 多科目成绩管理（录入、修改、0~100 校验）—— `src/teacher-3.cpp`
- 教师 4 学业排名管理（总分/平均分/单科，升降序）—— `src/teacher-4.cpp`
- 管理员 1 全局账号管理（增删、禁用、重置密码）—— `src/admin-1.cpp`
- 管理员 2 系统权限管控（权限表 + 越权拦截）—— `src/admin-2.cpp`

自定义需求 1（按角色固化菜单）、2（成绩合法性校验）、4（登录记录）、
5（密码规则）也在本节点完成。

基础文件：`src/data.h` / `src/data.cpp`（数据模型 + 全局数据 + 公共函数）、
`src/requirements.h`（9 项任务声明）、`src/main.cpp`（主程序与菜单）。

> 目录下还带有 `.gitignore`。

 二、与第八周相比改了什么

抽象基类 Person：账号、密码、姓名、登录记录、改密码这些"三类用户都有"的东西只写一遍（第10讲）
纯虚函数：`showInfo()`、`getRoleName()` 在基类里只声明不实现，由派生类各自实现（第11讲）
虚析构函数：`virtual ~Person()`，保证用基类指针管理对象时析构正确（第11讲）
多态：`adminShowAllAccounts()` 用 `Person *` 数组统一遍历学生/教师/管理员，调用 `getRoleName()` 自动走到各自版本
新增管理员角色：账号增删、禁用/启用、重置密码全部打通
权限表：一张二维表固化"角色 × 操作"的允许关系，敏感操作执行前查表，越权直接拒绝并计数
被禁用的账号无法登录：登录函数里检查 `isEnabled()`

 三、用到的课件知识点

- 第 10 讲（公有继承（is-a）、protected、派生类构造调用基类构造）：`Student/Teacher/Admin : public Person`
- 第 10 讲（重写（覆盖）基类函数）：`showInfo()`、`getRoleName()`
- 第 11 讲（虚函数、晚绑定）：`allUsers[i]->getRoleName()` 输出"学生/教师/超级管理员"
- 第 11 讲（纯虚函数、抽象类）：`Person` 不能直接创建对象
- 第 11 讲（虚析构函数）：`virtual ~Person()`
- 第 5 讲（函数重载）：`changePassword()` 与 `changePassword(新密码)`
- 第 4 讲（二维数组）：权限表 `PERMISSION_TABLE[4][5]`
- 第 4/6 讲（数组元素删除（前移）、对象数组）：删除学生/教师账号

## 四、编译与运行

Visual Studio 2022：新建"控制台应用"空项目 → 把 `src` 下 13 个文件全部加入 → Ctrl+F5。

bat
cd 第十二周
cl /nologo /EHsc /W3 src\*.cpp /Fe:StudentGradeSystem.exe
StudentGradeSystem.exe


或双击本目录下的 `build_and_run.bat`；用 g++ 则
`g++ src\*.cpp -o StudentGradeSystem.exe`。

 五、测试账号

- 学生：账号 `20250101` ~ `20250106`，密码 `123456`
- 教师：账号 `T1001`、`T1002`，密码 `123456`
- 超级管理员：账号 `admin`，密码 `admin123`

初始数据：1 个班（计算机2501，2025级）、6 名学生（学号 `20250101` ~ `20250106`）、2 名教师、3 门课。
