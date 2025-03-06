#pragma once //防止头文件重复包含
#include <iostream>//包含输入输出流头文件
#include <string>
#include "Worker.h"
#include "Employee.h"
#include "Manager.h"
#include "Boss.h"
#include "fstream"
#define FILENAME "worker.txt"
using namespace std;//使用标准命名空间

class WorkerManager {
public:
	WorkerManager();//构造函数
	void Show_Menu();//展示菜单
	void exitsystem();//退出系统
	void Add_worker();//添加职工
	void Init_worker();//初始化现有职工列表
	void Show_worker();//显示职工
	void save();//保存职工
	int get_WorkerNum();
	int IsExist(int id);
	void Delete_worker();
	void Modify_worker();
	void Search_worker();
	void Sort_Worker();
	void Clean_file();
	~WorkerManager();//析构函数

	int m_worker_num;
	Abstract_Worker ** m_Worker_Array;
	bool m_FileIsEmpty;
};
