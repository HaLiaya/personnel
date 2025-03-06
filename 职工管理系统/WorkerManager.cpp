#include "WorkerManager.h"
WorkerManager::WorkerManager() {//构造函数
	ifstream ifile;
	ifile.open(FILENAME, ios::in);
	if (!ifile.is_open()) {//文件不存在的情况
		cout << "文件不存在" << endl;//测试输出
		//初始化属性
		this->m_worker_num = 0;//初始化记录人数
		this->m_FileIsEmpty = true;//初始化文件是否为空
		this->m_Worker_Array = NULL;//初始化数组指针
		ifile.close();
		return;
	}
	else {
		char ch;
		ifile >> ch;
		if (ifile.eof()) {//如果文件存在但数据为空
			//初始化属性
			cout << "文件为空" << endl;//测试输出
			this->m_worker_num = 0;//初始化记录人数
			this->m_FileIsEmpty = true;//初始化文件是否为空
			this->m_Worker_Array = NULL;//初始化数组指针
			ifile.close();
			return;
		}
		else {//如果文件存在且有数据
			this->m_worker_num = this->get_WorkerNum();
			this->m_FileIsEmpty = false;
			this->m_Worker_Array = new Abstract_Worker * [this->m_worker_num];
			this->Init_worker(); 
			return;
		}
		
	}
	
}
void WorkerManager::Show_Menu() {
	cout << "********************************************" << endl;
	cout << "************欢迎使用职工管理系统************" << endl;
	cout << "************* 0.退出管理程序 ***************" << endl;
	cout << "************* 1.增加职工信息 ***************" << endl;
	cout << "************* 2.显示职工信息 ***************" << endl;
	cout << "************* 3.删除离职职工 ***************" << endl;
	cout << "************* 4.修改职工信息 ***************" << endl;
	cout << "************* 5.查找职工信息 ***************" << endl;
	cout << "************* 6.按照编号排序 ***************" << endl;
	cout << "************* 7.清空所有文档 ***************" << endl;
	cout << "********************************************" << endl;
	cout << endl;

}
void WorkerManager::exitsystem() {//退出系统
	cout << "欢迎下次使用" << endl;
	system("pause");
	exit(0);
}
void WorkerManager::Add_worker() {
	int add_num = 0,newSize=0;
	cout << "您要添加的人数:";
	cin >> add_num;
	if (add_num > 0) {
		//计算新空间大小
		newSize = this->m_worker_num + add_num;
		//开辟新空间
		Abstract_Worker ** newspace = new Abstract_Worker *[newSize];
		//将原有空间下的内存存放到新空间下
		if (this->m_Worker_Array != NULL) {
			for (int i = 0; i < this->m_worker_num; i++) {
				newspace[i] = this->m_Worker_Array[i];
			}
		}
		//输入新数据
		for (int i = 0; i < add_num; i++) {
			int id, id_is_valid = 0; string name; int did;
			cout << "请输入第" << i + 1 << "个新职工编号：";
			cin >> id;
			while (id_is_valid == 0&&!this->m_FileIsEmpty) {
				for (int j = 0; j < this->m_worker_num + i; j++) {
					if (newspace[j]->m_id == id)
					{
						id_is_valid = 0;
						cout << "编号重复" << endl;
						break;
					}else id_is_valid = 1;
				}
				if(!id_is_valid){
				cout << "请输入第" << i + 1 << "个新职工编号：";
				cin >> id;}
			}
			cout << "请输入第" << i + 1 << "个新职工姓名：";
			cin >> name;

			cout << "请选择该职工的岗位：" << endl;
			cout << "1、普通职工" << endl;
			cout << "2、经理" << endl;
			cout << "3、老板" << endl;
			cin >> did;
			Abstract_Worker* new_wk = NULL;
			switch (did)
			{
				case 1:new_wk = new Employee(id, name, did); break;
				case 2:new_wk = new Manager(id, name, did); break;
				case 3:new_wk = new Boss(id, name, did); break;
				default:
					break;
			}
			newspace[this->m_worker_num + i] = new_wk;
		}
		//释放原有空间
		delete[] this->m_Worker_Array;
		//更改新空间的指向
		this->m_Worker_Array = newspace;
		//更新当前员工数
		this->m_worker_num = newSize;
		//提示信息
		cout << "成功添加" << add_num << "名新员工！" << endl;
		//更新职工数不为空
		this->m_FileIsEmpty = false;
		this->save();
	}
	else {
		cout << "您输入的数量有误" << endl;
		/*return;*/
	}
	system("pause");
	system("cls");
}
void WorkerManager::save() {
	ofstream ofile;
	ofile.open(FILENAME, ios::out);//容易出问题
	for (int i = 0; i < this->m_worker_num; i++) {
		ofile << this->m_Worker_Array[i]->m_id << " "
			<< this->m_Worker_Array[i]->m_name << " "
			<< this->m_Worker_Array[i]->m_DepId << endl;
		
	}ofile.close();

}

int WorkerManager::get_WorkerNum() {
	ifstream ifs;
	ifs.open(FILENAME, ios::in);//打开文件 读

	int id;
	string name;
	int dId;
	int num = 0;
	if(ifs.is_open())
	while (ifs >> id && ifs >> name && ifs >> dId)
	{
		//统计人数变量
		num++;
	}cout << "员工个数" << num << endl;
	ifs.close();
	return num;
}
void WorkerManager::Init_worker() {
	ifstream ifile;
	ifile.open(FILENAME, ios::in);
	int id;
	string name;
	int did;
	int index = 0;Abstract_Worker* worker = NULL;
	while (ifile >> id && ifile >> name && ifile >> did) {
		
		if (did == 1) {
			worker = new Employee(id, name, did);
		}else if (did == 2) {
			worker = new Manager(id, name, did);
		}else if (did == 3) {
			worker = new Boss(id, name, did);
		}
		this->m_Worker_Array[index] = worker;
		index++;
	}
	ifile.close();
}
void WorkerManager::Show_worker() {
	ifstream ifile;
	ifile.open(FILENAME,ios::in);
	
	if(this->m_FileIsEmpty)
	{
		cout << "文件不存在或文件为空" << endl;

	}
	else {
		for (int i = 0; i < this->m_worker_num; i++) {

			this->m_Worker_Array[i]->Show_info();
		}
	}

	system("pause");
	system("cls");
}
int WorkerManager::IsExist(int id) {
	for (int i = 0; i < this->m_worker_num; i++) {
		if (this->m_Worker_Array[i]->m_id == id)
			return i;
	}return -1;

}
void WorkerManager::Delete_worker() {
	int id, exist_id = 0;
	if (this->m_FileIsEmpty) {
		cout << "文件不存在或文件为空" << endl; 
		system("pause");
		system("cls"); 
		return;
	}
	cout << "请输入想要删除的职工的职工编号" << endl;
	cin >> id;
	exist_id = this->IsExist(id);
	if (exist_id == -1) {
		cout << "查无此人" << endl;
		system("pause");
		system("cls");
	}
	else {
			for (int i = exist_id; i < this->m_worker_num-1; i++) {
				this->m_Worker_Array[i] = this->m_Worker_Array[i+1];
			}this->m_worker_num--;
			save();
			if (this->m_worker_num == 0)this->m_FileIsEmpty = true;
			cout << "删除成功" << endl;
			system("pause");
			system("cls");
	}

}
void WorkerManager::Modify_worker() {
	if (this->m_FileIsEmpty) {
		cout << "文件不存在或文件为空" << endl;
		system("pause");
		system("cls");
		return;
	}
	else {
		cout << "请输入要修改的职工编号" << endl;
		int id;
		cin >> id;
		int exist_id = IsExist(id);
		if (exist_id == -1) {
			cout << "查无此人" << endl;
			system("pause");
			system("cls");
		}else{
			cout << "该职工当前信息:"; 
			this->m_Worker_Array[exist_id]->Show_info();
			delete this->m_Worker_Array[exist_id];
			int id; string name; int did;
			cout << "请输入职工新编号：";
			cin >> id;

			cout << "请输入职工新姓名：";
			cin >> name;

			cout << "请选择该职工的新岗位：" << endl;
			cout << "1、普通职工" << endl;
			cout << "2、经理" << endl;
			cout << "3、老板" << endl;
			cin >> did;
			Abstract_Worker* new_wk = NULL;
			switch (did)
			{
			case 1:new_wk = new Employee(id, name, did); break;
			case 2:new_wk = new Manager(id, name, did); break;
			case 3:new_wk = new Boss(id, name, did); break;
			default:
				break;
			}
			this->m_Worker_Array[exist_id] = new_wk;
		}
	}
}
void WorkerManager::Search_worker() {
	if (this->m_FileIsEmpty) {
		cout << "文件不存在或文件为空" << endl;
		system("pause");
		system("cls");
		return;
	}
	else {
		int s_mode = 0, id = 0; int exist_id = 0,exist_name = 0; string name;
		cout << "请选择查找方式：" << endl
			<< "1、按编号查找" << endl
			<< "2、按姓名查找" << endl;
		cin >> s_mode;
		switch (s_mode) {
		case 1:
			cout << "请输入想要查找的编号" << endl;
			cin >> id;
				exist_id = IsExist(id);
			if (exist_id == -1) {
				cout << "查无此人" << endl;
			}
			else {
				cout << "为您查到以下信息：" << endl;
				this->m_Worker_Array[exist_id]->Show_info();
			}
			break;
		case 2:
			cout << "请输入想要查找的姓名" << endl;
			cin >> name;
			for (int i = 0; i < this->m_worker_num; i++) {
				if (this->m_Worker_Array[i]->m_name == name) {
					cout << "为您查到职工：" << endl;
					this->m_Worker_Array[i]->Show_info();
					exist_name = 1;
				}
			}
			if (!exist_name)cout << "查无此人" << endl;
			break;
		default:cout << "输入有误，退出查找" << endl; break;
		}
		system("pause");
		system("cls");
	}
}
void WorkerManager::Sort_Worker() {
	if (this->m_FileIsEmpty) {
		cout << "文件不存在或文件为空" << endl;
		system("pause");
		system("cls");
		return;
	}
	else {
		cout << "选择排序方式" << endl
			<< "1、按编号升序" << endl
			<< "2、按编号降序" << endl;
		int sel = 0;
		cin >> sel;
		int miniormax_id = 0; Abstract_Worker *temp_worker = NULL;
			for (int i = 0; i < this->m_worker_num; i++) {
				miniormax_id = i;
				for (int j = i; j < this->m_worker_num; j++) {
					if (sel == 1) {
						if(j==0)cout << "进行升序排序：" << endl;
						if (this->m_Worker_Array[j]->m_id < this->m_Worker_Array[miniormax_id]->m_id) {
							miniormax_id = j;
						}
					}
					else if (sel == 2) {
						if (j == 0)cout << "进行降序排序：" << endl;
						if (this->m_Worker_Array[j]->m_id > this->m_Worker_Array[miniormax_id]->m_id) {
							miniormax_id = j;
						}
					}
					else break;
				}
				if(miniormax_id !=i){
					temp_worker = this->m_Worker_Array[i];
					this->m_Worker_Array[i] = this->m_Worker_Array[miniormax_id];
					this->m_Worker_Array[miniormax_id] = temp_worker;
				
				}
				
			}this->save();
			this->Show_worker();
	}
	
}
void WorkerManager::Clean_file() {
	int clean;
	cout << "确认清空文件吗？" << endl
		 << "1、确认" << endl
		 << "2、取消" << endl;
	cin >> clean;
	if (clean == 1) {
		//清空文件
		ofstream ofs(FILENAME, ios::trunc);//删除文件后重新创建
		ofs.close();
		if (this->m_FileIsEmpty == false && this->m_Worker_Array != NULL) {
			//删除堆区的每个职工对象
			for(int i=0;i<this->m_worker_num;i++){
				delete this->m_Worker_Array[i];
			}
			//职工数置0
			this->m_worker_num = 0;
			//删除堆区数组指针
			delete[] this->m_Worker_Array;
			this->m_Worker_Array = NULL;
			//文件空置1
			this->m_FileIsEmpty = true;
			cout << "清空成功" << endl;
	}

	}
	else { cout << "已取消清空" << endl; }
	system("pause");
	system("cls");
}
WorkerManager::~WorkerManager() {//析构函数
	if (this->m_Worker_Array != NULL) {
		for (int i = 0; i < this->m_worker_num; i++) {
			delete this->m_Worker_Array[i];
		}
	}
	delete[]this->m_Worker_Array;
	this->m_Worker_Array = NULL;
}