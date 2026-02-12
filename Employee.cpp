#include"Employee.h"

employee::employee(int id, std::string name, int did)
{
	this->m_ID = id;
	this->m_Name = name;
	this->m_DeptID = did;
}

void employee::showinfo()
{
	std::cout << "员工姓名 : " << this->m_Name << std::endl;
	std::cout << "员工编号 : " << this->m_ID << std::endl;
	std::cout << "员工所在部门编号 : " << this->m_DeptID << std::endl;
	std::cout << "员工职责 : 认真完成工作任务\n" <<
		"______________________________________________________"<< std::endl;
}

std::string employee::getdeptname()
{
	return std::string("员工");
}
