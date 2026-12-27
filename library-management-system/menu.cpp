#include <iostream>
#include <limits>
#include <ctime>
#include <string>
#include "menu.h"
#include "file.h"
using namespace std;
//获取书本基本信息
//调用BusinessStatus searchBook (const std::string& isbn,bookDetail &detail)
bool showBookBaseInfo(const std::string &isbn) {
	bookDetail temp;
	BusinessStatus status=searchBook( isbn, temp);
	switch (status) {
		case BusinessStatus::OK: {
			cout<<"书名："<<temp.book.title<<endl;
			cout<<"作者："<<temp.book.author<<endl;
			cout<<"出版社："<<temp.book.publisher<<endl;
			cout<<"总数："<<temp.book.totalNum<<"		";
			cout<<"当前库存数："<<temp.book.copyNum<<endl;
			return true;
		}
		case BusinessStatus::BOOK_NOT_FOUND: {
			cout<<"未找到书籍"<<endl;
			return false;
		}
		case BusinessStatus::INTERNAL_ERROR:
			cout<<"系统错误"<<endl;
			return false;
		case BusinessStatus::ISBN_ERROR:
			cout<<"ISBN格式错误"<<endl;
			return false;
		default:
			return false;
	}
}
//获取某本书的借阅记录
//调用BusinessStatus menuGetBookRecords(const std::string &isbn,std::vector<recordInfo>& records,string &time);
void menuGetBookRecords(const std::string &isbn) {
	vector<recordInfo> temp;
	BusinessStatus status=getBookRecords(isbn,temp);
	if(status==BusinessStatus::OK) {
		if(temp.size()==0)
			cout<<"无借阅记录"<<endl;
		else {
			//有记录则遍历打印所有记录
			for(const auto& r: temp) {
				cout<<"借阅人："<<r.reader<<"，借阅时间："
				    <<formatTime(r.recordTime);
				if(r.isReturned==1)
					cout<<"	已归还"<<endl;
				else
					cout<<"	未归还"<<endl;
			}
		}
	} else if(status==BusinessStatus::BOOK_NOT_FOUND)
		cout<<"没有这本书"<<endl;
	else
		cout<<"系统错误"<<endl;
}
//获取书本所有信息
void showBookAllInfo(const std::string &isbn) {
	if(showBookBaseInfo(isbn)) {
		cout<<endl;
		menuGetBookRecords(isbn);
	}
}
//列出所有书
//调用BusinessStatus listAllBooks(std::vector<bookInfo>& books);
void showAllBooks() {
	vector<bookInfo> allBooks;
	listAllBooks(allBooks);
	size_t total=allBooks.size();//vector::size()返回size_t类型
	if(total==0) {
		cout<<"无书籍"<<endl;
		return;
	}
	//以‘页’的形式展示所有书籍，每页20本
	size_t start=0;
	size_t pageSize=20;
	while(1) {
		size_t end=min(total, start+pageSize);
		cout<<"\n----显示第"<<start+1<<"~"<<end
		    <<"条(共"<<total<<"条)----"<<endl;
		for(size_t i=start; i<end; i++) {
			cout<<i+1<<'\t'<<"书名：《"<<allBooks[i].title<<"》"<<endl;
			cout<<"\t作者： "<<allBooks[i].author<<endl;
			cout<<"\t出版社："<<allBooks[i].publisher<<endl;
			cout<<"\t库存数："<<allBooks[i].copyNum<<endl;
			cout<<endl;
		}
		start=end;
		if(start==total) {
			cout<<"已显示所有内容"<<endl;
			break;
		}
		while(1) {
			cout<<"请选择翻页‘1’，或退出‘0’"<<endl;
			string choice;
			cin>>choice;
			cin.ignore(numeric_limits<streamsize>::max(), '\n');//清除所有输入，防止回车污染后续操作
			if(choice=="1") {
				break;
			} else if(choice=="0") {
				cout<<"已退出"<<endl;
				return;
			} else
				cout<<"输入无效，请重新输入"<<endl<<endl;
		}
	}
}
//借书
//调用BusinessStatus borrowBook(const std::string& isbn,const takeInfo& info);
void menuBorrowBook(const std::string &isbn, const takeInfo& info) {
	BusinessStatus status=borrowBook(isbn, info);
	switch (status) {
		case BusinessStatus::OK:
			cout<<"借阅成功"<<endl;
			break;
		case BusinessStatus::ALREADY_BORROWED_BY_USER:
			cout<<"不能同时借阅两本相同书籍"<<endl;
			break;
		case BusinessStatus::INVALID_INPUT:
			cout<<"借阅人不能为空"<<endl;
			break;
		case BusinessStatus::INTERNAL_ERROR:
			cout<<"系统错误"<<endl;
			break;
		default:
			break;
	}
}
//还书
void menuReturnBook(const std::string &isbn, const takeInfo& info) {
	BusinessStatus status=returnBook(isbn, info);
	switch (status) {
		case BusinessStatus::OK:
			cout<<"还书成功"<<endl;
			break;
		case BusinessStatus::NO_ACTIVE_RECORD:
			cout<<"你未借阅该书"<<endl;
			break;
		case BusinessStatus::INVALID_INPUT:
			cout<<"还书人不能为空"<<endl;
			break;
		case BusinessStatus::INTERNAL_ERROR:
			cout<<"系统错误"<<endl;
			break;
		default:
			break;
	}
}
void menu() {
	int choice = -1;
	while (true) {
		// 1. 打印菜单
		cout << "\n========== 图书管理系统 (管理员端) ==========\n";
		cout << "1. 获取书本基本信息 (按 ISBN)\n";
		cout << "2. 获取某本书的借阅记录 (按 ISBN)\n";
		cout << "3. 获取书本所有信息 (基本信息 + 借阅记录)\n";
		cout << "4. 列出所有书\n";
		cout << "5. 借书\n";
		cout << "6. 还书\n";
		cout << "0. 退出系统\n";
		cout << "=============================================\n";
		cout << "请输入选项 (0-6): ";
		// 2.偷看读取的字符，如果是'/t'或' '，则消耗；'/n'则刷新菜单
		while(cin.peek()==' '||cin.peek()=='\t')
			cin.get();
		if(cin.peek()=='\n') {
			cin.get();
			continue;
		}
		// 3. 接收输入（带一点健壮性处理）
		if (!(cin >> choice)) {
			cout << "输入无效，请输入数字！\n";
			cin.clear(); // 清除错误标志
			//清空当前行的剩余字符，直到'/'（包括）
			cin.ignore(numeric_limits<streamsize>::max(), '\n'); // 清空缓冲区
			continue;
		}
		//从缓冲区丢弃字符，直到'/'（包括）
		// 把输入选项后的回车符吃掉，防止影响后面的 getline
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		// 4. 核心逻辑
		switch (choice) {
			case 0: {
				FileStatus closed=saveData();
				if(closed==FileStatus::OK)
					cout<<"已保存更改"<<endl;
				else if(closed==FileStatus::CANNOT_OPEN)
					cout<<"文件打开失败"<<endl;
				else if(closed==FileStatus::WRITE_FAILED)
					cout<<"文件保存失败"<<endl;
				cout << "感谢使用，系统已退出。\n";
				return; // 直接结束 menu 函数
			}
			//查询书籍的基本信息
			case 1: {
				string isbn;
				cout << "请输入要查询书籍的ISBN号: ";
				getline(cin, isbn);
				if(isbnCheck(isbn))
					showBookBaseInfo(isbn);
				else
					cout<<"ISBN格式错误"<<endl;
				break;
			}
			//查询指定书籍借阅记录
			case 2: {
				string isbn;
				cout << "请输入要查询记录书籍的 ISBN: ";
				getline(cin, isbn);
				if(isbnCheck(isbn))
					menuGetBookRecords(isbn);
				else
					cout<<"ISBN格式错误"<<endl;
				break;
			}
			//获取书籍所有信息(基础信息+借阅记录)
			case 3: {
				string isbn;
				cout << "请输入要查询完整信息书籍的 ISBN: ";
				getline(cin, isbn);
				if(isbnCheck(isbn))
					showBookAllInfo(isbn);
				else
					cout<<"ISBN格式错误"<<endl;
				break;
			}
			//(按翻页)展示所有书
			case 4:
				showAllBooks();
				break;
				//借一本书
			case 5: {
				string isbn, borrower;
				cout << "请输入要借阅书籍的ISBN: ";
				getline(cin, isbn);
				if(isbnCheck(isbn)) {
					bookDetail p;
					if(searchBook(isbn, p)==BusinessStatus::BOOK_NOT_FOUND) {
						cout<<"未找到该书籍"<<endl;
						break;
					} else {
						cout<<"书名：《"<<p.book.title<<"》"<<endl;
						if(p.book.copyNum==0) {
							cout<<"该书已被借完"<<endl;
						} else {
							cout << "请输入借书人姓名: ";
							getline(cin, borrower);
							takeInfo temp;
							temp.reader=borrower;
							menuBorrowBook(isbn, temp);
						}
					}
				} else
					cout<<"ISBN格式错误"<<endl;
				break;
			}
			//还一本书
			case 6: {
				string isbn, returner;
				cout << "请输入要归还的书籍ISBN: ";
				getline(cin, isbn);
				if(isbnCheck(isbn)) {
					bookDetail p;
					if(searchBook(isbn, p)==BusinessStatus::BOOK_NOT_FOUND) {
						cout<<"未找到该书籍"<<endl;
						break;
					} else {
						cout<<"书名：《"<<p.book.title<<"》"<<endl;
						if(p.book.copyNum==p.book.totalNum) {
							cout<<"该书未被借阅"<<endl;
						} else {
							cout << "请输入还书人姓名: ";
							getline(cin, returner);
							takeInfo temp;
							temp.reader=returner;
							menuReturnBook(isbn, temp);
						}
					}
				} else
					cout<<"ISBN格式错误"<<endl;
				break;
			}
			default:
				cout << "无效选项，请输入 0~6 之间的数字！\n";
				break;
		}
		cout<<endl;
	}
}
