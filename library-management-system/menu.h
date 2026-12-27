#pragma once
#include <vector>
#include "types.h"
#include "status.h"
#include "business.h"
bool showBookBaseInfo(const std::string &isbn);//获取书本基本信息
void menuGetBookRecords(const std::string &isbn);//获取某本书的借阅记录
void showBookAllInfo(const std::string &isbn);//获取书本所有信息
void showAllBooks();//列出所有书
void menuBorrowBook(const std::string &isbn, const takeInfo& info);//借书
void menuReturnBook(const std::string &isbn, const takeInfo& info);//还书
void menu();
