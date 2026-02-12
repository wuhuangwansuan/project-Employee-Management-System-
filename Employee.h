#pragma once
#include"worker.h"
class employee :public Worker
{
public:
	employee(int id, std::string name, int did);//构造函数

	virtual void showinfo();//显示员工信息

	virtual std::string getdeptname();//显示员工所在部门编号
};
