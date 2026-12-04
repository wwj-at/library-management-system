#pragma once
#include "status.h"
#include "types.h"
#include <vector>
#include "table.h"
#include <ctime>
//存bookInfo和这本书的借阅记录records[]
struct bookDetail{
	bookInfo book;
	std::vector<recordInfo> records;
};
//判断isbn输入
bool isbnCheck(const std::string &isbn);
//时间转换
std::string formatTime(std::time_t t); 
//查询一本书的信息以及借阅记录
BusinessStatus searchBook (const std::string& isbn,bookDetail &detail);
//获取所有图书 
BusinessStatus listAllBooks(std::vector<bookInfo>& books); 
//获取某本书的所有借阅记录 
BusinessStatus getBookRecords(const std::string &isbn,std::vector<recordInfo>& records);
//借书 
BusinessStatus borrowBook(const std::string& isbn,const takeInfo& info);
//还书 
BusinessStatus returnBook(const std::string& isbn,const takeInfo& info);
