#include"Manager.h"

manager::manager(int id, std::string name, int did)
{
	this->m_ID = id;
	this->m_Name = name;
	this->m_DeptID = did;
}

void manager::showinfo()
{
	std::cout << "经理姓名 : " << this->m_Name << std::endl;
	std::cout << "经理编号 : " << this->m_ID << std::endl;
	std::cout << "经理所在部门编号 : " << this->m_DeptID << std::endl;
	std::cout << "经理职责 : 完成老板下发的任务，并给员工分派任务\n" <<
		"______________________________________________________"<< std::endl;
}

std::string manager::getdeptname()
{
	return std::string("经理");
}