#include "Boss.h"

Boss::Boss(int id, string name, int did) {
	this->m_id = id;
	this->m_name = name;
	this->m_DepId = did;
}
//显示个人信息
void Boss::Show_info() {
	cout << "职工编号：" << this->m_id
		<< "\t职工姓名：" << this->m_name
		<< "\t职工岗位：" << this->get_Depname()
		<< "\t职工岗位职责：管理公司所有事务" << endl;
}
//获得岗位名称
string Boss::get_Depname() {
	return string("老板");
}