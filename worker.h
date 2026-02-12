#pragma once
#include<iostream>
#include<string>
class Worker
{
public:
	//显示个人信息
	virtual void showinfo() = 0;
	//获取岗位信息
	virtual std::string getdeptname() = 0;
	int m_ID = 0;//职工编号
	std::string m_Name;//职工姓名
	int m_DeptID = 0;//职工所在部门编号


};
