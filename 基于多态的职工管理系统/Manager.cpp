#define _CRT_SECURE_NO_WARNINGS
#include"Manager.h"

Manager::Manager(int id, string name, int did)
{
	this->m_Id = id;
	this->m_Name = name;
	this->m_DeptId = did;
}

//显示员工信息
void Manager::showInfo()
{
	cout << "职工编号: " << this->m_Id
		<< "\t职工姓名：" << this->m_Name
		<< "\t岗位：" << this->getDeptname()
		<< "\t岗位职责：完成老板交代的任务 并下发任务给员工" << endl;
}

//获取岗位信息
string Manager::getDeptname()
{
	return string("经理");
}