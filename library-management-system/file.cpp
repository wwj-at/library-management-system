#include "file.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include "table.h"
using namespace std;

//两个函数将文本转化为数字 
int stringToInt(const string& str) {
    stringstream ss(str); int val = 0; ss >> val; return val;
}
long stringToLong(const string& str) {
    stringstream ss(str); long val = 0; ss >> val; return val;
}

//加载书籍信息： 
LoadResult loadData() {
    LoadResult result; //初始化结构体LoadResult
    ifstream file("books5000.txt"); //以只读的方式打开文件 
    
    if (file.is_open()) {
        
		string line;//line用于加载后存储一整行的数据，以便后续进行解析判断B，R （B和R是用于分辨书籍信息和借阅记录的标签） 
        int lineNumber = 0;//linenumber用于记录的行数 ，包括空行坏行 
        string risbn = ""; // 全局记录当前书的 ISBN
		int i=0;//用于errorLines数组的下标 
		
        while (getline(file, line)) {
            
			lineNumber++;
            if (line.empty()) continue;//如果出现空行，会跳过后这一行后加载下一行 
            
			//切割信息：将line中的信息分割装入“盒子”并打上“tag”标签。信息存于ss中，geiline向外抽取信息装入字符串tag中，直到遇到“|”
            stringstream ss(line);//ss：装line的“管道”，用与下面的切割 
            
            string tag;// 定义B和R的第一个盒子的标签，用于判断 
            getline(ss, tag, '|'); //这里先切下B，R标签用下列循环的判断 

            if (tag == "B") {
                string isbn, title, author, copyStr, totalStr,publisher;//定义标签 
                
                if (getline(ss, isbn, '|')  && getline(ss, author, '|')&&getline(ss,publisher,'|') 
					&&getline(ss, copyStr, '|') && getline(ss, totalStr, '|')&& getline(ss, title)){//将信息抽出并赋给六个字符串 
                    
					bookInfo b;//定义结构体，将信息赋给b后用于后续插入 
					
                    b.isbn = isbn; 
					b.title = title; 
					b.author = author;
					b.publisher=publisher;
                    b.copyNum = stringToInt(copyStr); 
					b.totalNum = stringToInt(totalStr);
					
					if (insertBook(b)==TableStatus::OK){ // 调用哈希层接口insertBook将书籍信息插入 
						risbn = b.isbn; // 记录当前书的 ISBN
						result.loadedCount++;//成功加载书籍数加一 
					}
					
                } else {
                    result.skippedLines++;//如果六条信息没有正确抽出，就跳过 
                    result.errorLines[i]=lineNumber;//记录坏行行号
					i++;//errorLines数组下标移动 
                }
            } 
            
            else if (tag == "R") {
                string reader, timeStr, returnStr;//定义标签 
                
                if (getline(ss, reader, '|') && getline(ss, timeStr, '|') && getline(ss, returnStr, '|'))//将信息抽出赋给三个字符串 
				 {
                    recordInfo r;//定义结构体，将信息赋给r后用于后续插入 
                    
                    r.reader = reader; 
					r.recordTime = (time_t)stringToLong(timeStr); 
					r.isReturned = (stringToInt(returnStr) == 1);
                    
                    if (!risbn.empty()) {// 调用哈希层接口addRecord插入记录 risbn 
                        addRecord(risbn, r); 
                    }
                    
                } else {
                    result.skippedLines++;//这里如果三条信息没有正确抽出跳过 
                    result.errorLines[i]=lineNumber;//记录坏行行号 
					i++;
                }
            } else {
                result.skippedLines++;//当该行的第一个标签不为“B”或“R”时，跳过这一行 
                result.errorLines[i]=lineNumber;//记录坏行行号
				i++; 
            }
        }
        file.close();
    } else {
       result.loadFS=FileStatus::CANNOT_OPEN;//如果文件打开失败，返回 
    }
    return result;//返回结构体记录的结果，坏行行号等记录 
}

//保存更新的数据 
FileStatus saveData() {
   
    vector<bookInfo> books;//定义数组books存储书籍信息 
    collectAllBooks(books);//调用哈希层接口collectAllBooks获取书籍信息 
    
    //检查数组内是否为空，防止哈希层传入空数据，导致在下面删除文本内数据后，所有数据被删除 
    if (books.empty()) {
        return FileStatus::WRITE_FAILED; 
    }
    
    ofstream file("books5000.txt", ios::trunc); //ios::trunc是在文件打开时将文件内容清除
    if (!file.is_open()) return FileStatus::CANNOT_OPEN; //文件打开失败时，返归状态码 

    
    for (int i = 0; i < books.size(); ++i) {//books.size()是 <vector>自带的函数，表示数组内存了几本书 
        
		// 写入书籍信息
        file << "B|" << books[i].isbn << "|"
             << books[i].author << "|"
             << books[i].publisher << "|"
             << books[i].copyNum << "|"
             << books[i].totalNum << "|"
             << books[i].title << "\n";
             
        vector<recordInfo> bookRecords;//定义数组bookRecords存储借阅记录信息 
        
        if(collectRecord(books[i].isbn, bookRecords) == TableStatus::OK) {// 拿着书的 ISBN 去底层拉取对应的记录，如果没有查到记录直接跳过 
			for (int j = bookRecords.size() - 1; j >= 0; j--) {// 倒序遍历写入，这里是因为传回来的数据需要让最新的记录放在最下方，便于在另一层的头插法放置 
         	   file << "R|" << bookRecords[j].reader << "|"
          	        << bookRecords[j].recordTime << "|"
         	        << (bookRecords[j].isReturned ? 1 : 0) << "\n";
        	}
		}
        
    }
    
    file.flush();//清除缓冲区 
		if (!file) {//检查文件是否为空
    		file.close();
   		 return FileStatus::WRITE_FAILED;//写入失败，返回状态码 
		}
	file.close();
	if (!file) return FileStatus::WRITE_FAILED;//文件关闭失败 
   	return FileStatus::OK;
}
