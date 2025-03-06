#pragma once
#include <iostream>//包含输入输出流头文件
#include <string>
using namespace std;//使用标准命名空间

//职工抽象基类
class Abstract_Worker {
public:
	//显示个人信息
	virtual void Show_info() = 0;
	//获得岗位名称
	virtual string get_Depname() = 0;
	int m_id;//职工编号
	string m_name;//职工姓名
	int m_DepId;//职工所在部门名称编号
};
