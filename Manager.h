#pragma once
#include"worker.h"

class manager:public Worker
{
public:
	manager(int id, std::string name, int did);

	virtual void showinfo();

	virtual std::string getdeptname();
};
