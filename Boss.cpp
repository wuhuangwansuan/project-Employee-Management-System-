#include"Boss.h"

boss::boss(int id, std::string name, int did)
{
	this->m_ID = id;
	this->m_Name = name;
	this->m_DeptID = did;
}

void boss::showinfo()
{
	std::cout << "boss姓名 : " << this->m_Name << std::endl;

	std::cout << "boss职责 : 给手下的员工安排任务，并发送工资\n" <<
		"______________________________________________________" << std::endl;
}

std::string boss::getdeptname()
{
	return std::string("boss");
}