#pragma once
#include<iostream>
using namespace std;
#include"Worker.h"

class Manager :public Worker
{

public:
	//用构造函数初始化
	Manager(int id, string name, int did);

	//显示员工信息
	virtual void showInfo();

	//获取岗位信息
	virtual string getDeptname();
};