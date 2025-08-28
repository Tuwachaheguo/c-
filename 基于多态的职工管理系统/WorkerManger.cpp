#define _CRT_SECURE_NO_WARNINGS

#include"workerManger.h"
WorkerManger::WorkerManger()
{
	ifstream ifs;
	ifs.open(FILENAME, ios::in);
	if(!ifs.is_open())
	{
		cout << "文件不存在！" << endl;
		//初始化属性
		this->m_EmpNum = 0;
		this->m_EmpArray = NULL;
		this->m_FileIsEmpty = true;
		ifs.close();
		return;
	}
	char ch;
	ifs >> ch;
	if (ifs.eof())
	{
		cout << "文件为空！" << endl;
		//初始化属性
		this->m_EmpNum = 0;
		this->m_EmpArray = NULL;
		this->m_FileIsEmpty = true;
		ifs.close();
		return;
	}
	int num = this->get_EmpNum();
	//cout << "职工人数为：" << num << endl;
	this->m_EmpNum = num;

	//开辟空间
	this->m_EmpArray = new Worker * [this->m_EmpNum];
	//将文件中的数据存到数组中
	this->Init_Emp();

	//测试
	/*for (int i = 0; i < this->m_EmpNum; i++)
	{
		cout << "职工编号：" << this->m_EmpArray[i]->m_Id
			<< " 职工姓名：" << this->m_EmpArray[i]->m_Name
			<< " 部门编号：" << this->m_EmpArray[i]->m_DeptId << endl;
	}*/

}
int WorkerManger::get_EmpNum()
{
	ifstream ifs;
	ifs.open(FILENAME, ios::in);
	
	int id;
	string name;
	int did;
	
	int num = 0;
	while (ifs >> id && ifs >> name && ifs >> did)
	{
		num++;
	}
	return num;
}
void WorkerManger::Show_Menu()
{
	cout << "*****************************************" << endl;
	cout << "********** 欢迎使用职工管理系统 *********" << endl;
	cout << "***********  0.退出管理程序  ************" << endl;
	cout << "***********  1.增加职工信息  ************" << endl;
	cout << "***********  2.显示职工信息  ************" << endl;
	cout << "***********  3.删除离职职工  ************" << endl;
	cout << "***********  4.修改职工信息  ************" << endl;
	cout << "***********  5.查找职工信息  ************" << endl;
	cout << "***********  6.按照编号排序  ************" << endl;
	cout << "***********  7.清空职工文档  ************" << endl;
	cout << "*****************************************" << endl;
}
void WorkerManger::ExitSystem()
{
	cout << "欢迎下次使用" << endl;
	system("pause");
	exit(0);
}

void WorkerManger::Add_Emp()
{
	cout << "请输入添加的数量：" << endl;
	int addNum = 0;
	cin >> addNum;
	if (addNum > 0)
	{
		int newSize = this->m_EmpNum + addNum;
		Worker** newSpace = new Worker * [newSize];
		if (this->m_EmpArray != NULL)
		{
			for (int i = 0; i < this->m_EmpNum; i++)
			{
				newSpace[i] = this->m_EmpArray[i];	 
			}
		}
		for (int i = 0; i < addNum; i++)
		{
			int id;
			string name;
			int dSelect;
			bool flag = true;
			cout << "请输入第" << i + 1 << "个新员工的编号:" << endl;
			while(flag)
			{
				cin >> id;
				int m = 0;
				while (m < this->m_EmpNum)
				{
					if (this->m_EmpArray[m]->m_Id == id)
					{
						cout << "该职工编号已存在！，请重新输入！" << endl;
						break;
					}
					m++;
				}
				if (m == this->m_EmpNum)
				{
					flag = false;
				}
			}

			cout << "请输入第" << i + 1 << "个新员工的姓名:" << endl;
			cin >> name;
			cout << "请选择该职工岗位：" << endl;
			cout << "1、普通员工" << endl;
			cout << "2、经理" << endl;
			cout << "3、老板" << endl;
			cin >> dSelect;
			Worker* worker = NULL;
			switch (dSelect)
			{
			case 1:
				worker = new Employee(id, name, dSelect);
				break;
			case 2:
				worker = new Manager(id, name, dSelect);
				break;
			case 3:
				worker = new Boss(id, name, dSelect);
				break;
			default:
				break;
			}
			newSpace[this->m_EmpNum + i] = worker;
		}
		//释放原有空间
		delete[] this->m_EmpArray;
		//指向新的空间
		this->m_EmpArray = newSpace;

		this->m_EmpNum = newSize;

		//更新判空标志
		this->m_FileIsEmpty = false;

		cout << "成功添加" << addNum << "名新员工!" << endl;
		//保存数据到文件中
		this->save();
	}
	else
	{
		cout << "输入数据有误" << endl;
		exit(0);
	}
	system("pause");
	system("cls");
}
void WorkerManger::save()
{
	ofstream ofs;
	ofs.open(FILENAME, ios::out);
	for (int i = 0; i < this->m_EmpNum; i++)
	{
		ofs << this->m_EmpArray[i]->m_Id << " "
			<< this->m_EmpArray[i]->m_Name << " "
			<< this->m_EmpArray[i]->m_DeptId << endl;
	}
	ofs.close();
}
void WorkerManger::Init_Emp()
{
	ifstream ifs;
	ifs.open(FILENAME, ios::in);

	int id;
	string name;
	int did;

	int index = 0;
	while (ifs >> id && ifs >> name && ifs >> did)
	{
		Worker* worker = NULL;
		if (did == 1)
		{
			worker = new Employee(id, name, did);
		}
		else if (did == 2)
		{
			worker = new Manager(id, name, did);
		}
		else
		{
			worker = new Boss(id, name, did);
		}
		this->m_EmpArray[index++] = worker;
	}
	ifs.close();
}

//显示职工
void WorkerManger::show_Emp()
{
	if (this-> m_FileIsEmpty)
	{
		cout << "文件不存在或记录为空！" << endl;
	}
	else
	{
		for (int i = 0; i < this->m_EmpNum; i++)
		{
			this->m_EmpArray[i]->showInfo();
		}
	}
	system("pause");
	system("cls");
}
int WorkerManger::IsExist(int id)
{
	int index = -1;
	for (int i = 0; i < this->m_EmpNum; i++)
	{
		if (this->m_EmpArray[i]->m_Id == id)
		{
			index = i;
			break;
		}
	}
	return index;
}

void WorkerManger::delete_Emp()
{
	if (this->m_FileIsEmpty)
	{
		cout << "文件不存在或记录为空！" << endl;
	}
	else
	{
		int id = 0;
		cout << "请输入要删除的员工编号：" << endl;
		cin >> id;
		int ret = IsExist(id);
		if (ret != -1)
		{
			int j = 0;
			for (j = ret; j < this->m_EmpNum-1; j++)
			{
				this->m_EmpArray[j] = this->m_EmpArray[j + 1];
			}
			this->m_EmpNum--;
			cout << "删除成功！" << endl;
			this->save();
		}
		else
		{
			cout << "删除失败！未找到该职工" << endl;
		}
		this->show_Emp();
		/*system("pause");
		system("cls");*/
	}
}
void WorkerManger::Mod_Emp()
{
	if (this->m_FileIsEmpty)
	{
		cout << "文件不存在或记录为空！" << endl;
	}
	else
	{
		cout << "请输入要修改的职工编号：" << endl;
		int id;
		cin >> id;
		int ret = this->IsExist(id);
		if (ret != -1)
		{
			delete this->m_EmpArray[ret];
			int newid = 0;
			string newName = " ";
			int newDid = 0;
			cout << "查到：" << id << "号职工，请输入新职工号：" << endl;
			bool flag = true;
			while (flag)
			{
				cin >> newid;
				int m = 0;
				while (m < this->m_EmpNum)
				{
					if (this->m_EmpArray[m]->m_Id == newid)
					{
						cout << "该职工编号已存在！，请重新输入！" << endl;
						break;
					}
					m++;
				}
				if (m == this->m_EmpNum)
				{
					flag = false;
				}
			}
			cout << "请输入新姓名：" << endl;
			cin >> newName;
			cout << "请输入新岗位：" << endl;
			cout << "1、普通员工" << endl;
			cout << "2、经理" << endl;
			cout << "3、老板" << endl;
			cin >> newDid;
			Worker* worker = NULL;
			switch (newDid)
			{
			case 1:
				worker = new Employee(newid, newName, newDid);
				break;
			case 2:
				worker = new Manager(newid, newName, newDid);
				break;
			case 3:
				worker = new Boss(newid, newName, newDid);
				break;
			default:
				break;
			}
			this->m_EmpArray[ret] = worker;
			this->save();
			cout << "修改成功！" << endl;
		}
		else
		{
			cout << "修改失败，查无此人！" << endl;
		}
	}
	this->show_Emp();
	/*system("pause");*/
	/*system("cls");*/
}
void WorkerManger::find_Emp()
{
	if (this->m_FileIsEmpty)
	{
		cout << "文件不存在或记录为空！" << endl;
	}
	else
	{
		cout << "请输入查找的方式：" << endl;
		cout << "1、按职工编号查找" << endl;
		cout << "2、按职工姓名查找" << endl;
		int Select = 0;
		cin >> Select;
		if (Select == 1)
		{
			int id = 0;
			cout << "请输入职工编号：" << endl;
			cin >> id;
			int ret = IsExist(id);
			if (ret != -1)
			{
				cout << "查找成功！该职工信息如下：" << endl;
				this->m_EmpArray[ret]->showInfo();
			}
			else
			{
				cout << "查找失败！查无此人！" << endl;
			}
		}
		else if (Select == 2)
		{
			bool flag = false;
			string name = " ";
			cout << "请输入要查找的姓名：" << endl;
			cin >> name;
			for (int i = 0; i < this->m_EmpNum; i++)
			{
				if (this->m_EmpArray[i]->m_Name == name)
				{
					flag = true;
					cout << "查找成功，职工编号为"
						<< this->m_EmpArray[i]->m_Id
						<< "的职工信息如下：" << endl;
					this->m_EmpArray[i]->showInfo();
				}
			}
			if (flag==false)
			{
				cout << "查找失败！查无此人！" << endl;
			}
		}
	}
	system("pause");
	system("cls");
}

void WorkerManger::Sort_Emp()
{
	if (this->m_FileIsEmpty)
	{
		cout << "文件不存在或记录为空！" << endl;
		system("pause");
		system("cls");
	}
	else
	{
		cout << "请选择要排序的方式：" << endl;
		cout << "1、按照职工号升序" << endl;
		cout << "2、按照职工号降序" << endl;
		int Select = 0;
		cin >> Select;
		for (int i = 0; i < this->m_EmpNum; i++)
		{
			for (int j = 1; j < this->m_EmpNum - i; j++)
			{

				if(Select==1)
				{
					if (this->m_EmpArray[j - 1]->m_Id > this->m_EmpArray[j]->m_Id)
					{
						Worker* tmp;
						tmp = this->m_EmpArray[j];
						this->m_EmpArray[j] = this->m_EmpArray[j - 1];
						this->m_EmpArray[j - 1] = tmp;
					}
				}
				else
				{
					if (this->m_EmpArray[j - 1]->m_Id < this->m_EmpArray[j]->m_Id)
					{
						Worker* tmp;
						tmp = this->m_EmpArray[j];
						this->m_EmpArray[j] = this->m_EmpArray[j - 1];
						this->m_EmpArray[j - 1] = tmp;
					}
				}
			}
		}
		this->save();
		cout << "排序成功！" << endl;
		this->show_Emp();
	}
}
void WorkerManger::clean_File()
{
	if (this->m_FileIsEmpty)
	{
		cout << "文件不存在或记录为空！" << endl;
	}
	else
	{
		cout << "确认清空数据？" << endl;
		cout << "1、确认" << endl;
		cout << "2、退出" << endl;
		int Select = 0;
		cin >> Select;
		if (Select == 1)
		{
			ofstream ofs;
			ofs.open(FILENAME, ios::trunc);
			ofs.close();
			if (this->m_EmpArray != NULL)
			{
				for (int i = 0; i < this->m_EmpNum; i++)
				{
					if (this->m_EmpArray[i] != NULL)
					{
						delete this->m_EmpArray[i];
						this->m_EmpArray[i] = NULL;
					}
				}
				delete[] this->m_EmpArray;
				this->m_EmpArray = NULL;
				this->m_EmpNum = 0;
				this->m_FileIsEmpty = true;
				//this->save();
			}
			cout << "清空成功！" << endl;
		}
	}
	system("pause");
	system("cls");
}


WorkerManger::~WorkerManger()
{
	if (this->m_EmpArray != NULL)
	{
		for (int i = 0; i < this->m_EmpNum; i++)
		{
			if (this->m_EmpArray[i] != NULL)
			{
				delete this->m_EmpArray[i];

			}
		}
		delete[] this->m_EmpArray;
		this->m_EmpArray = NULL;
	}
}