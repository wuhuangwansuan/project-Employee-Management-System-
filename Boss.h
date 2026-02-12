#pragma once
#include"worker.h"
class boss :public Worker
{
public:
	boss(int id, std::string name, int did);

	virtual void showinfo();
	virtual std::string getdeptname();
};
