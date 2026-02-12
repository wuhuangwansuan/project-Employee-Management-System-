#pragma once
#include"worker.h"
#include<iostream>
#include<fstream>
#define FILENAME "empFile.txt"

class workManager
{
public:
	workManager();

	void show_menu();

	void exitsystem();

	int m_EmpNum = 0;

	Worker ** m_EmpArray;

	void Add_Emp();

	void Save();

	void init_Emp();

	void show_Emp();

	void Del_Emp();

	void Mod_Emp();

	void Find_Emp();

	void sort_Emp();

	void Clean_File();

	bool m_FileEmpty;

	int get_EmpNum();

	int IsExist(int id);

	~workManager();

};