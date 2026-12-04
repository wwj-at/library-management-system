#include <iostream>
#include <limits>
#include <ctime>
#include <string>

#include "menu.h" 
#include "file.h" 
using namespace std;
//获取书本基本信息
//调用BusinessStatus searchBook (const std::string& isbn,bookDetail &detail)
bool showBookBaseInfo(const std::string &isbn){
	bookDetail temp;
	BusinessStatus status=searchBook( isbn, temp);
	switch (status) {
	case BusinessStatus::OK:{
		cout<<"书名："<<temp.book.title<<endl;
		cout<<"作者："<<temp.book.author<<"	";
		cout<<"ISBN："<<temp.book.isbn<<endl;
		cout<<"总数："<<temp.book.totalNum;
		cout<<"当前库存数："<<temp.book.copyNum<<endl;
		return true;
	}
	case BusinessStatus::BOOK_NOT_FOUND:{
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
//调用BusinessStatus getBookRecords(const std::string &isbn,std::vector<recordInfo>& records,string &time);
void getBookRecords(const std::string &isbn){
	vector<recordInfo> temp;
	BusinessStatus status=getBookRecords(isbn,temp);
	if(status==BusinessStatus::OK){
		for(const auto& r: temp){
			cout<<"借阅人："<<r.reader<<"，借阅时间："
			<<formatTime(r.recordTime)<<"，已归还："<<r.isReturned<<endl;
		}
	}
	else if(status==BusinessStatus::BOOK_NOT_FOUND)
		cout<<"没有这本书"<<endl;
	else if(status==BusinessStatus::ISBN_ERROR)
		cout<<"ISBN格式错误"<<endl;
	else
		cout<<"系统错误"<<endl;
}
//获取书本所有信息
void showBookAllInfo(const std::string &isbn){
	if(showBookBaseInfo(isbn)){
		cout<<endl;
		getBookRecords(isbn);
	}
}
//列出所有书
//调用BusinessStatus listAllBooks(std::vector<bookInfo>& books); 
void showAllBooks(){
	vector<bookInfo> allBooks;
	listAllBooks(allBooks);
	cout<<"共"<<allBooks.size()<<"本书"<<endl;
	for(const auto& r: allBooks){
		cout<<"书名：《"<<r.title<<"》"<<endl;
		cout<<"作者"<<r.author<<"	库存数"<<r.copyNum<<endl;
	}
//	bool i;
//	cout<<"请输入1或0。1：翻到下一页；0：退出显示书籍"<<endl;
//	cin>>i;
}
//借书
//调用BusinessStatus borrowBook(const std::string& isbn,const takeInfo& info);
void menuBorrowBook(const std::string &isbn, const takeInfo& info){
	BusinessStatus status=borrowBook(isbn, info);
	switch (status) {
	case BusinessStatus::OK:
		cout<<"借阅成功"<<endl;
		break;
	case BusinessStatus::BOOK_NOT_FOUND:
		cout<<"未找到书籍"<<endl;
		break;
	case BusinessStatus::NO_AVAILABLE_COPY:
		cout<<"该书暂时已全部借出"<<endl;
		break;
	case BusinessStatus::ALREADY_BORROWED_BY_USER:
		cout<<"不能同时借阅两本相同书籍"<<endl;
		break;
	case BusinessStatus::INVALID_INPUT:
		cout<<"借阅人不能为空"<<endl;
		break;
	case BusinessStatus::ISBN_ERROR:
		cout<<"ISBN格式错误"<<endl;
		break;
	case BusinessStatus::INTERNAL_ERROR:
		cout<<"系统错误"<<endl;
		break;
	default:
		break;
	}
}
//还书
void menuReturnBook(const std::string &isbn, const takeInfo& info){
	BusinessStatus status=returnBook(isbn, info);
	switch (status) {
	case BusinessStatus::OK:
		cout<<"还书成功"<<endl;
		break;
	case BusinessStatus::NO_ACTIVE_RECORD:
		cout<<"你未借阅该书"<<endl;
		break;
	case BusinessStatus::ISBN_ERROR:
		cout<<"ISBN格式错误"<<endl;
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
		// 2. 接收输入（带一点健壮性处理）
		if (!(cin >> choice)) {
			cout << "输入无效，请输入数字！\n";
			cin.clear(); // 清除错误标志
			//从缓冲区丢弃字符，直到'/'（包括）
			cin.ignore(numeric_limits<streamsize>::max(), '\n'); // 清空缓冲区
			continue;
		}
		//从缓冲区丢弃字符，直到'/'（包括）
		// 把输入选项后的回车符吃掉，防止影响后面的 getline
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		// 3. 核心逻辑
		switch (choice) {
		case 0:
			if(saveData()==FileStatus::OK)
				cout<<"已保存更改"<<endl;
			cout << "感谢使用，系统已退出。\n";
			return; // 直接结束 menu 函数
			case 1: {
				string isbn;
				cout << "请输入要查询的 ISBN号: ";
				getline(cin, isbn);
				showBookBaseInfo(isbn);
				break;
			}
			case 2: {
				string isbn;
				cout << "请输入要查询记录的 ISBN: ";
				getline(cin, isbn);
				getBookRecords(isbn);
				break;
			}
			case 3: {
				string isbn;
				cout << "请输入要查询完整信息的 ISBN: ";
				getline(cin, isbn);
				showBookAllInfo(isbn);
				break;
			}
			case 4:
			showAllBooks();
			break;
			case 5: {
				string isbn, borrower;
				cout << "请输入要借阅的 ISBN: ";
				getline(cin, isbn);
				cout << "请输入借书人姓名: ";
				getline(cin, borrower);
				takeInfo temp;
				temp.reader=borrower;
				menuBorrowBook(isbn, temp);
				break;
			}
			case 6: {
				string isbn, returner;
				cout << "请输入要归还的 ISBN: ";
				getline(cin, isbn);
				cout << "请输入还书人姓名: ";
				getline(cin, returner);
				takeInfo temp;
				temp.reader=returner;
				menuReturnBook(isbn, temp);
				break;
			}
		default:
			cout << "无效选项，请输入 0~6 之间的数字！\n";
			break;
		}
		cout<<endl;
	}
}
