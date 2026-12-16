#include "business.h"
#include <ctime>
using namespace std;
//检查ISBN(是否满足13位且满足全是数字) 
bool isbnCheck(const string &isbn){
	if(isbn.length()!=13){
		return false;
}
	for(size_t i=0;i<isbn.length();i++){
		if(isbn[i]<'0'||isbn[i]>'9'){
			return false;
		}
	}
	return true;
}
//将time_t类型的t转为为正常时间的t 
string formatTime(time_t t){
	char date[100];
	strftime(date,sizeof(date),"%Y-%m-%d",localtime(&t));
	return date;   // 隐式转换->等价于 return std::string(date)
}
//查询一本书的信息以及借阅记录
BusinessStatus searchBook (const string& isbn,bookDetail &detail){
//1.ISBN的检查
	if(!isbnCheck(isbn)){
		return BusinessStatus::ISBN_ERROR;
	}
//2.查找书本信息 
	TableStatus status=findBook(isbn,detail.book);
	if(status==TableStatus::NOT_FOUND) {
		return 	BusinessStatus::BOOK_NOT_FOUND;
	}
	if(status!=TableStatus::OK){
		return  BusinessStatus::INTERNAL_ERROR;
	}
//3.获取这本书的借阅记录 
	status= collectRecord(isbn,detail.records);
	if(status!=TableStatus::OK){
		return  BusinessStatus::INTERNAL_ERROR;
	}
//4.查询成功 
	return BusinessStatus::OK;
}
//获取所有图书 
BusinessStatus listAllBooks(vector<bookInfo>& books){
//1.清空原来的数据 
	books.clear();
//2.获取所有图书 
	TableStatus status=collectAllBooks(books);
	if(status!=TableStatus::OK){
		return  BusinessStatus::INTERNAL_ERROR;
	}
	return BusinessStatus::OK;
} 
//获取某本书的所有借阅记录
BusinessStatus getBookRecords(const string &isbn,vector<recordInfo>& records){
//1.ISBN的检查
	if(!isbnCheck(isbn)){
		return BusinessStatus::ISBN_ERROR;
	}
//2.清空原来的数据 
	records.clear();
//3.获取借阅记录
	TableStatus status=collectRecord(isbn,records);
	if(status==TableStatus::NOT_FOUND) {
		return 	BusinessStatus::BOOK_NOT_FOUND;
}
	if(status!=TableStatus::OK){
		return  BusinessStatus::INTERNAL_ERROR;
}	
//4.获取借阅记录成功 
	return BusinessStatus::OK;
}
//借书
BusinessStatus borrowBook(const string& isbn,const takeInfo& info){
//1.ISBN的检查 
	if(!isbnCheck(isbn)){
		return BusinessStatus::ISBN_ERROR;
	}
//2.对借阅人姓名的检查(检查是否为空) 
	bool hasName = false;
	for (char ch : info.reader) {
    	if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
        	hasName = true;
        	break;
    }
}

	if (!hasName) {
    	return BusinessStatus::INVALID_INPUT;
}
	bookInfo book;
//3.查找书本信息
	TableStatus status=findBook(isbn,book);
	if(status==TableStatus::NOT_FOUND) {
		return 	BusinessStatus::BOOK_NOT_FOUND;
}
	if(status!=TableStatus::OK){
		return  BusinessStatus::INTERNAL_ERROR;
}
//4.获取借阅记录 
	vector<recordInfo>records;
	status=collectRecord(isbn,records);
	if(status!=TableStatus::OK){
		return  BusinessStatus::INTERNAL_ERROR;
}
//5.检查读者是否借过且没有归还
	for(size_t i=0;i<records.size();i++){
		if(records[i].reader==info.reader&&!records[i].isReturned){
			return  BusinessStatus::ALREADY_BORROWED_BY_USER;
	}
}
//6.减少一本可借库存 
	status=takeOneCopy(isbn);
	if(status==TableStatus::NO_COPY){
		return  BusinessStatus::NO_AVAILABLE_COPY;
}
	if(status!=TableStatus::OK){
		return  BusinessStatus::INTERNAL_ERROR;
}
//7.添加借阅记录
	recordInfo record;
	 record.reader=info.reader;
	 record.recordTime=time(nullptr);//获取当前时间 
	 record.isReturned=false;
	 status=addRecord(isbn,record);
//8.出现异常,尝试恢复 
	if(status!=TableStatus::OK){
		putBackOneCopy(isbn);
		return  BusinessStatus::INTERNAL_ERROR;
	}
//9.借书成功 
	return BusinessStatus::OK;
}
// 还书
BusinessStatus returnBook(const string& isbn, const takeInfo& info)
{
// 1. ISBN的检查
    if (!isbnCheck(isbn)) {
        return BusinessStatus::ISBN_ERROR;
    }
//2.对借阅人姓名的检查(检查是否为空)
	bool hasName = false;
	for (char ch : info.reader) {
    	if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
        	hasName = true;
        	break;
    }
}

	if (!hasName) {
    	return BusinessStatus::INVALID_INPUT;
}	
// 3. 检查书籍是否存在
    bookInfo book;
    TableStatus status = findBook(isbn, book);

    if (status == TableStatus::NOT_FOUND) {
        return BusinessStatus::BOOK_NOT_FOUND;
    }

    if (status != TableStatus::OK) {
        return BusinessStatus::INTERNAL_ERROR;
    }

// 4. 获取这本书的借阅记录
    vector<recordInfo> records;
    status = collectRecord(isbn, records);

    if (status != TableStatus::OK) {
        return BusinessStatus::INTERNAL_ERROR;
    }

// 5. 检查该读者是否有未归还的记录
    bool hasActiveRecord = false;

    for (size_t i = 0; i < records.size(); i++) {
        if (records[i].reader == info.reader &&
            !records[i].isReturned) {
            hasActiveRecord = true;
            break; 
        }
    }

    if (!hasActiveRecord) {
        return BusinessStatus::NO_ACTIVE_RECORD;
    }

// 6. 恢复一本可借库存
    status = putBackOneCopy(isbn);

    if (status != TableStatus::OK) {
        return BusinessStatus::INTERNAL_ERROR;
    }

// 7. 关闭借阅记录
    status = closeRecord(isbn, info);

    if (status != TableStatus::OK) {
// 8.关闭记录失败，尝试恢复库存
        takeOneCopy(isbn);
        return BusinessStatus::INTERNAL_ERROR;
    }

// 9. 还书成功
    return BusinessStatus::OK;
}
