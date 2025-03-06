#include <iostream>
#include "WorkerManager.h"
#include "Worker.h"
#include "Employee.h"
#include "Manager.h"
#include "Boss.h"
using namespace std;
void test_01() {
	Abstract_Worker* wk = NULL;
	wk = new Employee(1, "张三", 0);
	wk->Show_info();
	delete wk;
	wk = new Manager(2, "李四", 1);
	wk->Show_info();
	delete wk;
	wk = new Boss(3, "王五", 2);
	wk->Show_info();
	delete wk;
}

int main() {
	WorkerManager wk;
	int choice = 0;
	while (true) {
		wk.Show_Menu();
		cout << "请输入您的选择：" << endl;
		cin >> choice;
		switch (choice) {
		case 0:wk.exitsystem(); break;//退出系统
		case 1:wk.Add_worker(); break;//添加职工
		case 2:wk.Show_worker(); break;//显示职工
		case 3:wk.Delete_worker(); break;//删除职工
		case 4:wk.Modify_worker(); break;//修改职工
		case 5:wk.Search_worker(); break;//查找职工
		case 6:wk.Sort_Worker(); break;//排序职工
		case 7:wk.Clean_file(); break;//清空文件
		default:
			system("cls");
			break;
		}

	}
	
	
	system("pause");
	return 0;
}