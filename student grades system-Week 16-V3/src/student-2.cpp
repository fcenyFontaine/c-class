#include "data.h"
#include "requirements.h"

using namespace std;

// ---------------------------------------------------------------------------
//  显示个人信息
//  注意：这里没有任何修改数据的语句，学生只能看（权限上就是"只读"）
// ---------------------------------------------------------------------------
void studentShowProfile(int index) {
    cout << "\n个人信息查看" << endl;

    students[index].showInfo();        // 具体的字段输出写在 Student 类里

    cout << "  说明：以上信息由管理员统一备案，学生只能查看，不能修改。" << endl;
    logOperation(ROLE_STUDENT, students[index].getId(), "查看个人信息");
}
