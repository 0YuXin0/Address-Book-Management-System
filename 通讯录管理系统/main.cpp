#include <iostream>
#include <stdio.h>
#include <string>

using namespace std;

#define MAX 1000 //最大人数

struct Contact //创建联系人结构体
{
	string name; //姓名
	int sex; //性别：1男，2女
	double age; //年龄
	string number; //号码
	string address; //地址

};

struct addressBooks //创建通讯录结构体
{
	struct Contact personArray[MAX]; //通讯录中保存联系人的数组
	int Size; //通讯录中人员的个数
};

//--------------------------View-----------------------------
void showMenu() //菜单界面View函数
{	//在控制台窗口打印菜单
	cout << "*****************************" << endl;
	cout << "*****	1、添加联系人	*****" << endl;
	cout << "*****	2、显示联系人	*****" << endl;
	cout << "*****	3、删除联系人	*****" << endl;
	cout << "*****	4、查找联系人	*****" << endl;
	cout << "*****	5、修改联系人	*****" << endl;
	cout << "*****	6、清空联系人	*****" << endl;
	cout << "*****	0、退出通讯录	*****" << endl;
	cout << "*****************************" << endl;
	cout << "请输入指令：" << endl;
}

//--------------------------Service---------------------------

//检测联系人是否存在

int findPerson(addressBooks* abs, string name)
{
	int i;
	for (i = 0; i < abs->Size; i++)
	{
		if (name == abs->personArray[i].name)
		{
			return i;
		}
	}
	return -1;
}

//添加联系人

void addPerson(addressBooks* abs)
{
	//判断通讯录是否已满，如果满了就不再添加
	if (abs->Size == MAX)
	{
		cout << "通讯录已满，无法添加" << endl;
		return;
	}
	else
	{
		//添加具体联系人

		//姓名
	NAME:
		string name1;
		cout << "请输入姓名：" << endl;
		cin >> name1;
		if (abs->Size == 0)
		{
			abs->personArray[abs->Size].name = name1;
		}
		else
		{
			//检测是否有同名
			if (findPerson(abs, name1) == -1) //用到之后写的查找联系人是否存在函数
			{
				abs->personArray[abs->Size].name = name1;
			}
			else
			{
				cout << "有同名联系人，请重新输入" << endl;
				goto NAME;
			}
		}

		//性别
		int sex1;
		cout << "请输入性别：1.男	2.女" << endl;
		while (1)
		{
			cin >> sex1;
			if (sex1 == 1 || sex1 == 2)
			{
				abs->personArray[abs->Size].sex = sex1;
				break;
			}
			else
			{
				cout << "输入错误，请重新输入" << endl;
			}
		}

		//年龄
		double age1 = 0;
		cout << "请输入年龄：" << endl;
		cin >> age1;
		abs->personArray[abs->Size].age = age1;

		//电话
		string number1;
		cout << "请输入电话：" << endl;
		cin >> number1;
		abs->personArray[abs->Size].number = number1;

		//住址
		string address1;
		cout << "请输入地址：" << endl;
		cin >> address1;
		abs->personArray[abs->Size].address = address1;

		//更新通讯录人数
		abs->Size++;

		//提示完成
		cout << "联系人添加完成" << endl;

		system("pause");
		system("cls"); //清屏操作
	}
}

//显示联系人

void showPerson(addressBooks* abs)
{
	if (abs->Size == 0)
	{
		cout << "当前记录为空" << endl;

		system("pause");
		system("cls"); //清屏操作
	}
	else
	{
		int i;

		for (i = 0; i < abs->Size; i++)
		{
			cout << "姓名：" << abs->personArray[i].name << endl;
			cout << "性别：" << (abs->personArray[i].sex == 1?"男":"女") << endl;
			cout << "年龄：" << abs->personArray[i].age << endl;
			cout << "电话：" << abs->personArray[i].number << endl;
			cout << "地址：" << abs->personArray[i].address << endl;
			cout << endl;
		}

		system("pause");
		system("cls"); //清屏操作
	}
}

//删除联系人

void delPerson(addressBooks* abs, int i)
{
	for (int j = i; j < abs->Size; j++)
	{
		abs->personArray[j] = abs->personArray[j + 1];
		abs->Size--;
	}
}

//修改联系人

void modifyPerson(addressBooks* abs)
{
	cout << "请输入您想修改的联系人姓名：" << endl;
MODIFY:
	string tmpname;
	cin >> tmpname;
	int tmp = findPerson(abs, tmpname); //查找联系人
	if (tmp == -1) //未找到联系人
	{
		cout << "未查找到你想修改的联系人，请选择："<<endl;
		char op;
		cout << "1.重新输入联系人姓名	或	2.退出修改" << endl;
		MODIFY3:
		cin >> op;
		switch (op)
		{
		case '1':
			cout << "请输入您想修改的联系人姓名：" << endl;
			goto MODIFY;

		case '2':
			system("cls");
			break;

		default:
			cout << "指令错误，请重新输入：" << endl;
			goto MODIFY3;
		}
	}

	else //找到联系人
	{

		cout << "找到了您想修改的联系人：" << tmpname << endl;

		cout << "请选择您想修改的联系人信息：" << endl;
		char op;
		cout << "1.姓名	2.性别	3.年龄	4.电话	5.住址	6.退出修改" << endl;
	MODIFY2:
		cin >> op;

		switch (op)
		{
		case '1':
		{
			//修改姓名
			cout << "请输入修改后的姓名：" << endl;
			string name1;
			cin >> name1;
			abs->personArray[tmp].name = name1;
			cout << "修改成功！" << endl;
			goto MODIFY2;
		}

		case '2':
		{
			//修改性别
			cout << "请输入修改后的性别：1.男	2.女" << endl;
		MODIFY1:
			int sex1;
			cin >> sex1;
			if (sex1 == 1 || sex1 == 2)
			{
				abs->personArray[tmp].sex = sex1;
				cout << "修改成功！" << endl;
				goto MODIFY2;
			}
			else
			{
				cout << "输入错误，请重新输入 1 or 2 ：" << endl;
				goto MODIFY1;
			}
		}

		case '3':
		{
			//修改年龄
			cout << "请输入修改后的年龄：" << endl;
			double age1;
			cin >> age1;
			abs->personArray[tmp].age = age1;
			cout << "修改成功！" << endl;
			goto MODIFY2;
		}

		case '4':
		{
			//修改联系电话
			cout << "请输入修改后的电话：" << endl;
			string number1;
			cin >> number1;
			abs->personArray[tmp].number = number1;
			cout << "修改成功！" << endl;
			goto MODIFY2;
		}

		case '5':
		{
			//修改住址
			cout << "请输入修改后的住址：" << endl;
			string address1;
			cin >> address1;
			abs->personArray[tmp].address = address1;
			cout << "修改成功！" << endl;
			goto MODIFY2;
		}

		case '6':
		{
			//退出选择
			system("cls");
			break;
		}

		default:
			cout << "指令输入错误，请重新输入：" << endl;
			goto MODIFY2;
		}
	}
}

//清空联系人
void cleanPerson(addressBooks* abs)
{
	cout << "您确定要清空通讯录么？" << endl;
	char op;	
	cout << "1.是	2.否" << endl;
CLEAN:
	cin >> op;
	switch (op)
	{
	case '1':
	{
		abs->Size = 0;
		cout << "通讯录已清空" << endl;
		system("pause");
		system("cls");
	}
	case '2':
	{
		system("cls");
		break;
	}
	default:
	{
		cout << "指令错误，请重新输入：" << endl;
		goto CLEAN;
	}
	}
}

int main()
{
	//创建通讯录结构体变量
	addressBooks abs;

	//初始化通讯录中当前人员个数
	abs.Size = 0;

	char op = 0;

	while (1)
	{
		showMenu();
		cin >> op;
		switch (op)
		{
		case '1': //添加联系人
			addPerson(&abs); //利用地址传递，可以修饰实参
			break;
		case '2': //显示联系人
			showPerson(&abs);
			break;
		case '3': //删除联系人
		{
			cout << "请输入要删除的联系人姓名：" << endl;
			string tmpname;
		DELPERSON:
			cin >> tmpname;
			int tmp = findPerson(&abs, tmpname);
			if (tmp == -1)
			{
				cout << "未找到您要删除的联系人，请重新输入：" << endl;
				goto DELPERSON;
			}
			else
			{
				delPerson(&abs, tmp);
				cout << "删除成功" << endl;
			}
			break;
		}
		case '4': //查找联系人
		{
			cout << "请输入要查找的联系人姓名：" << endl;
			string tmpname;
			cin >> tmpname;
			int tmp = findPerson(&abs, tmpname);
			if (tmp == -1)
			{
				cout << "查无此人" << endl;
				system("pause");
				system("cls"); //清屏操作
			}
			else
			{
				cout << endl;
				cout << "姓名：" << abs.personArray[tmp].name << endl;
				cout << "性别：" << (abs.personArray[tmp].sex == 1 ? "男" : "女") << endl;
				cout << "年龄：" << abs.personArray[tmp].age << endl;
				cout << "电话：" << abs.personArray[tmp].number << endl;
				cout << "地址：" << abs.personArray[tmp].address << endl;
				cout << endl;
				system("pause");
				system("cls"); //清屏操作
			}
				break;
		}
		case '5': //修改联系人
			modifyPerson(&abs);
			break;
		case '6': //清空联系人
			cleanPerson(&abs);
			break;
		case '0': //退出通讯录
			cout << "退出成功！" << endl;
			return 0;
		default:
			cout << "未找到指令，请重新输入" << endl;
			system("pause");
			system("cls");
			break;
		}
	}

	return 0;
}