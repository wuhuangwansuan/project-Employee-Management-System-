#include"workManager.h"

int main()
{
	workManager wm;


	while (true)
	{
		wm.show_menu();
		size_t choice;
		std::cin >> choice;
		switch (choice)
		{
		case 0://退出管理程序
			wm.exitsystem();
			break;
		case 1://增加职工信息
			wm.Add_Emp();
			break;
		case 2://现实职工信息
			wm.show_Emp();
			break;
		case 3://删除职工信息
			wm.Del_Emp();
			break;
		case 4://修改职工信息
			wm.Mod_Emp();
			break;
		case 5://查找职工信息
			wm.Find_Emp();
			break;
		case 6://按序号排解
			wm.sort_Emp();
			break;
		case 7://清空所有文档
			wm.Clean_File();
			break;
		default:
			system("cls");
			break;
		}
	}
	
	system("pause");
	system("cls");
	return 0;
}