#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
using namespace std;
#include"workerManger.h"
#include"Worker.h"
#include"employee.h"
#include"Manager.h"
#include"Boss.h"
void test()
{
	Worker* worker = NULL;
	worker = new Employee(1, "张三", 1);
	worker->showInfo();
	delete worker;
	//Worker* worker = NULL;
	worker = new Manager(2,"李四",2);
	worker->showInfo();
	delete worker;
	//Worker* worker = NULL;
	worker = new Boss(3, "王五", 3);
	worker->showInfo();
	delete worker;
}

int main()
{
	//test();
	WorkerManger wm;
	int choice = 0;
	do
	{
		wm.Show_Menu();
		cout << "请输入你的选择:"<<endl;
		cin >> choice;
		switch (choice)
		{
		case 0://退出系统
			wm.ExitSystem(); 
			break;
		case 1://增加职工
			wm.Add_Emp(); 
			break;
		case 2://显示职工
			wm.show_Emp();
			break;
		case 3://删除职工
			wm.delete_Emp();
			break;
		case 4://修改职工
			wm.Mod_Emp();
			break;
		case 5://查找职工
			wm.find_Emp();
			break;
		case 6://排序职工
			wm.Sort_Emp();
			break;
		case 7://清空职工文档
			wm.clean_File();
			break;
		default:
			system("cls");
			break;
		}
	} while (true);
	system("pause");
	return 0;
}