#pragma once
#include <iostream>//包含输入输出流头文件
#include <string>
#include "Worker.h"
using namespace std;//使用标准命名空间
class Employee :public Abstract_Worker {
public:
	//构造函数
	Employee(int id, string name, int did);
	//显示个人信息
	virtual void Show_info();
	//获得岗位名称
	virtual string get_Depname();

};