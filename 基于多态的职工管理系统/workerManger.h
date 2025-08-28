#pragma once//防止头文件重复包含
#include<iostream>
#include<string>
#include"Worker.h"
#include"employee.h"
#include"Manager.h"
#include"Boss.h"
using namespace std;

#include<fstream>
#define FILENAME "empFile.txt"

class WorkerManger
{

public:
	//构造函数
	WorkerManger();
	
	//展示菜单
	void Show_Menu();

	//退出程序
	void ExitSystem();

	//记录职工人数
	int m_EmpNum;

	//职工指针数组
	Worker** m_EmpArray;

	//添加职工
	void Add_Emp();

	//保存文件
	void save();

	//文件判空
	bool m_FileIsEmpty;

	//统计文件中的人数
	int get_EmpNum();

	//初始化员工
	void Init_Emp();

	//显示职工信息
	void show_Emp();

	//删除员工
	void delete_Emp();

	//判断职工是否存在
	int IsExist(int id);

	//修改职工
	void Mod_Emp();

	//查找职工
	void find_Emp(); 

	//职工的排序
	void Sort_Emp();

	//清空函数
	void clean_File();

	//析构函数
	~WorkerManger();
};
