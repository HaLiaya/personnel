#include "Manager.h"

Manager::Manager(int id, string name, int did) {
	this->m_id = id;
	this->m_name = name;
	this->m_DepId = did;
}
//显示个人信息
void Manager::Show_info() {
	cout << "职工编号：" << this->m_id
		<< "\t职工姓名：" << this->m_name
		<< "\t职工岗位：" << this->get_Depname()
		<< "\t职工岗位职责：完成老板给的任务，下发任务给员工" << endl;
}
//获得岗位名称
string Manager::get_Depname() {
	return string("经理");
}