#include"workManager.h"
#include"Employee.h"
#include"Manager.h"
#include"Boss.h"
workManager::workManager()
{
	this->m_EmpNum = 0;

	this->m_EmpArray = NULL;

	std::ifstream ifs;
	ifs.open(FILENAME, std::ios::in);
	if (!ifs.is_open())
	{
		std::cout << "文件不存在" << std::endl;
		this->m_EmpNum = 0;
		this->m_FileEmpty = true;
		this->m_EmpArray = NULL;
		ifs.close();
		return;
	}
	char ch;
	ifs >> ch;
	if (ifs.eof())
	{
		std::cout << "文件为空" << std::endl;
		this->m_EmpNum = 0;
		this->m_FileEmpty = true;
		this->m_EmpArray = NULL;
		ifs.close();
		return;
	}
	int num = this->get_EmpNum();
	std::cout << "共有职工" << num << "人" << std::endl;
	this->m_EmpNum = num;
	this->m_EmpArray = new Worker * [this->m_EmpNum];
	this->init_Emp();
}

int workManager::get_EmpNum()
{
	std::ifstream ifs;
	ifs.open(FILENAME, std::ios::in);
	int id;
	std::string name;
	int did;
	int num = 0;
	while (ifs >> id && ifs >> name, ifs >> did)
	{
		num++;
	}
	ifs.close();
	return num;
}

void workManager::show_menu()
{
	std::cout << "-----------------------------------------------------------------------" << std::endl;
	std::cout << "-------------------------欢迎使用职工管理系统--------------------------" << std::endl;
	std::cout << "----------------------------0 退出管理程序-----------------------------" << std::endl;
	std::cout << "----------------------------1 增加职工信息-----------------------------" << std::endl;
	std::cout << "----------------------------2 显示职工信息-----------------------------" << std::endl;
	std::cout << "----------------------------3 删除职工信息-----------------------------" << std::endl;
	std::cout << "----------------------------4 修改职工信息-----------------------------" << std::endl;
	std::cout << "----------------------------5 查找职工信息-----------------------------" << std::endl;
	std::cout << "----------------------------6 按序号排解-------------------------------" << std::endl;
	std::cout << "----------------------------7 清空所有文档-----------------------------" << std::endl;
	std::cout << "-----------------------------------------------------------------------" << std::endl;
	std::cout << std::endl;
}

void workManager::init_Emp()
{
	std::ifstream ifs;
	ifs.open(FILENAME, std::ios::in);
	int id;
	std::string name;
	int did;
	int index = 0;
	while (ifs >> id && ifs >> name && ifs >> did)
	{
		Worker* worker = NULL;
		if (did == 1)
		{
			worker = new employee(id, name, did);
		}
		if (did == 2)
		{
			worker = new manager(id, name, did);
		}
		else
		{
			worker = new boss(id, name, did);
		}
		this->m_EmpArray[index] = worker;
		index++;
	}
	ifs.clear();
}

void workManager::Add_Emp()
{	
	int addnum = 0;
	std::cout << "请输入用户数量" << std::endl;
	while (!(std::cin >> addnum))
	{
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "请重新输入" << std::endl;
	}
	if (addnum > 0)
	{
		int newsize = m_EmpNum + addnum;
		Worker** newspace = new Worker * [newsize];
		if (this->m_EmpArray != NULL)
		{
			for (int i = 0; i < m_EmpNum; i++)
			{
				newspace[i] = m_EmpArray[i];
			}
		}
		for (int i = 0; i < addnum; i++)
		{
			int id;
			std::string name;
			int dselect;
			std::cout << "请输入第" << i + 1 << "个新职工编号" << std::endl;
			while (!(std::cin >> id))
			{
				std::cin.clear();
				std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
				std::cout << "请重新输入" << std::endl;
			}
			std::cout << "请输入第" << i + 1 << "个新职工姓名" << std::endl;
			std::cin >> name;
			std::cout << "请输入职工岗位" << std::endl;
			std::cout << "1.普通职工" << std::endl;
			std::cout << "2.经理" << std::endl;
			std::cout << "3.老板" << std::endl;
			while (!(std::cin >> dselect))
			{
				std::cin.clear();
				std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
				std::cout << "请重新输入" << std::endl;
			}
			
			Worker* worker = NULL;
			switch (dselect)
			{
			case 1:
				worker = new employee(id, name, 1);
				std::cout << "员工" << std::endl;
				break;
			case 2:
				worker = new manager(id, name, 2);
				std::cout << "经理" << std::endl;
				break;
			case 3:
				worker = new boss(id, name, 3);
				std::cout << "老板" << std::endl;
				break;
			default:
				break;
			}
			newspace[this->m_EmpNum + i] = worker;
		}
		delete this->m_EmpArray;
		this->m_EmpArray = newspace;
		this->m_EmpNum = newsize;
		this->Save();
		std::cout << "成功添加" << addnum << "名新职工信息" << std::endl;
		m_FileEmpty = false;
	}
system("pause");
system("cls");
}

void workManager::show_Emp()
{
	if (this->m_FileEmpty)
	{
		std::cout << "文件不存在或显示为空" << std::endl;
	}
	else
	{
		for (int i = 0; i < m_EmpNum; i++)
		{
			this->m_EmpArray[i]->showinfo();
		}
	}
	system("pause");
	system("cls");
}

int workManager::IsExist(int id)
{
	int index = -1;
	for (int i = 0; i < this->m_EmpNum; i++)
	{
		if (this->m_EmpArray[i]->m_ID == id)
		{
			index = i;
			break;
		}
	}
	return index;
}

void workManager::Del_Emp()
{
	if (this->m_FileEmpty)
	{
		std::cout << "文件不存在或为空" << std::endl;
	}
	else
	{
		std::cout << "请输入想删除职工的编号" << std::endl;
		int id = 0;
		std::cin >> id;
		int index = this->IsExist(id);
		if (index != -1)
		{
			for (int i = index; i < m_EmpNum - 1; i++)
			{
				this->m_EmpArray[i] = this->m_EmpArray[i + 1];
			}
			this->m_EmpNum--;
			this->Save();
			std::cout << "删除成功" << std::endl;
		}
		else
		{
			std::cout << "删除失败，未找到职工" << std::endl;
		}
	}
	system("pause");
	system("cls");
}

void workManager::Mod_Emp()
{
	if (this->m_FileEmpty)
	{
		std::cout << "文件不存在或记录为空" << std::endl;
	}
	else
	{
		std::cout << "请输入要修改职工的编号" << std::endl;
		int id;
		while (!(std::cin >> id))
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "请重新输入" << std::endl;
		}
		int ret = this->IsExist(id);
		if (ret != -1)
		{
			delete this->m_EmpArray[ret];
			int newid = 0;
			std::string newname = "";
			int dselect = 0;
			std::cout << "查到" << id << "号职工，请输入新职工号" << std::endl;
			while (!(std::cin >> newid))
			{
				std::cin.clear();
				std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
				std::cout << "请重新输入" << std::endl;
			}
			std::cout << "请输入新名称" << std::endl;
			std::cin >> newname;
			std::cout << "请输入职工岗位" << std::endl;
			std::cout << "1.普通职工" << std::endl;
			std::cout << "2.经理" << std::endl;
			std::cout << "3.老板" << std::endl;
			std::cin >> dselect;
			Worker* worker = NULL;
			switch (dselect)
			{
			case 1:
				worker = new employee(newid, newname, dselect);
				break;
			case 2:
				worker = new manager(newid, newname, dselect);
				break;
			case 3:
				worker = new boss(newid, newname, dselect);
				break;
			default:
				break;
			}this->m_EmpArray[ret] = worker;
			std::cout << "修改成功" << this->m_EmpArray[ret]->m_DeptID << std::endl;
			this->Save();
		}
		else
		{
			std::cout << "修改失败，查无此人" << std::endl;
		}
	}
	system("pause");
	system("cls");
}

void workManager::Find_Emp()
{
	if (this->m_FileEmpty)
	{
		std::cout << "文件不存在或为空" << std::endl;
	}
	else
	{
		std::cout << "请输入查找方式\n"
			<< "1.按职工编号查找\n"
			<< "2.按姓名查找" << std::endl;
		int select = 0;
		while (!(std::cin >> select))
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "请重新输入" << std::endl;
		}
		if (select == 1)
		{
			int id;
			std::cout << "请输入职工编号" << std::endl;
			while (!(std::cin >> id))
			{
				std::cin.clear();
				std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
				std::cout << "请重新输入" << std::endl;
			}
			int ret = this->IsExist(id);
			if (ret != -1)
			{
				std::cout << "查找成功" << std::endl;
				this->m_EmpArray[ret]->showinfo();
			}
			else
			{
				std::cout << "查无此人" << std::endl;
			}
		}
		else if (select == 2)
		{
			std::string name;
			std::cin >> name;
			bool flag = false;
			for (int i = 0; i < m_EmpNum; i++)
			{
				if (this->m_EmpArray[i]->m_Name == name)
				{
					std::cout << "查找成功，信息如下：\n"
						<< "-----------------------------------------" << std::endl;
					this->m_EmpArray[i]->showinfo();
					std::cout << "----------------------------------------- " << std::endl;
					flag = true;
				}
			}
			if (flag == false)
			{
				std::cout << "查无此人" << std::endl;
			}
		}
		else
		{
			std::cout << "输入选项有误" << std::endl;
		}
	}
	system("pause");
	system("cls");
}

void workManager::Clean_File()
{
	std::cout << "确定清空？\n"
		<< "1.确认\n"
		<< "2.取消" << std::endl;
	int select = 0;
	while (!(std::cin >> select))
	{
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "请重新输入" << std::endl;
	}
	if (select == 1)
	{
		std::ofstream ofs(FILENAME, std::ios::trunc);
		ofs.close();
		if (this->m_EmpArray != NULL)
		{
			for (int i = 0; i < this->m_EmpNum; i++)
			{
				if (this->m_EmpArray[i] != NULL)
				{
					delete this->m_EmpArray[i];
				}
			}
			this->m_EmpNum = 0;
			delete[] this->m_EmpArray;
			this->m_EmpArray = NULL;
			this->m_FileEmpty = true;
		}
		std::cout << "清除成功" << std::endl;
	}
	system("pause");
	system("cls");
}

void workManager::sort_Emp()
{
	if (this->m_FileEmpty)
	{
		std::cout << "文件不存在或记录为空" << std::endl;
		system("pause");
		system("cls");
	}
	else
	{
		std::cout << "1.升序/2.降序" << std::endl;
		int select = 0;
		while (!(std::cin >> select))
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "请重新输入" << std::endl;
		}
		for (int i = 0; i < m_EmpNum; i++)
		{
			int minormax = i;
			for (int j = 1 + 1; j < m_EmpNum; j++)
			{
				if (select == 1)
				{
					if (m_EmpArray[minormax]->m_ID > m_EmpArray[j]->m_ID)
					{
						minormax = j;
					}
				}
				else
				{
					if (m_EmpArray[minormax]->m_ID < m_EmpArray[j]->m_ID)
					{
						minormax = j;
					}
				}
			}
			if (i != minormax)
			{
				Worker* temp = m_EmpArray[i];
				m_EmpArray[i] = m_EmpArray[minormax];
				m_EmpArray[minormax] = temp;
			}
		}
		this->Save();
		this->show_Emp();
	}
}

void workManager::Save()
{
	std::ofstream ofs;
	ofs.open(FILENAME, std::ios::out);
	for (size_t i = 0; i < this->m_EmpNum; i++)
	{
		ofs << this->m_EmpArray[i]->m_ID << ""
			<< this->m_EmpArray[i]->m_Name << ""
			<< this->m_EmpArray[i]->m_DeptID << std::endl;
	}
	ofs.close();
}

void workManager::exitsystem()
{
	std::cout << "欢迎下次使用" << std::endl;
	system("pause");
	exit(0);
}

workManager::~workManager()
{
	if (this->m_EmpArray != NULL)
	{
		delete[]this->m_EmpArray;
		this->m_EmpArray = NULL;
	}
}