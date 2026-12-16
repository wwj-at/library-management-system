#pragma once
enum class TableStatus{
	OK,//成功 
	NOT_FOUND,//键不存在 
	DUPLICATE,//键已存在 
	NO_COPY,//库存已为零  
	NO_UNRETURNED,//没有未还的记录 
	OUT_OF_MEMORY//分配失败 
};

enum class BusinessStatus{
	OK,//借阅成功
	ISBN_ERROR,//ISBN错误 
	BOOK_NOT_FOUND,//没有这本书
	NO_AVAILABLE_COPY,//这本书暂时都已借出
	ALREADY_BORROWED_BY_USER,//已被同一人借阅，不能再借
	NO_ACTIVE_RECORD,//这本书没有被借出过
	INVALID_INPUT,//借阅人不能为空
	INTERNAL_ERROR,//系统错误
};

enum class FileStatus{
	OK,//成功 
	CANNOT_OPEN,//文件打开失败 
	WRITE_FAILED//文件写入失败 
};


struct LoadResult{
	FileStatus loadFS=FileStatus::OK; //loadFS用于表示函数的返回状态码 
	int loadedCount=0;//已加载的书籍数量 
	int skippedLines=0;//跳过的总行数，就是一共跳过了几行 
	int errorLines[500]={0};//用于记录坏行的位置  
};

