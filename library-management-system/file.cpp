#include "file.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include "table.h"

using namespace std;

int stringToInt(const string& str) {
    stringstream ss(str); int val = 0; ss >> val; return val;
}
long stringToLong(const string& str) {
    stringstream ss(str); long val = 0; ss >> val; return val;
}
//两个函数将文本转化为数字 
LoadResult loadData() {
    LoadResult result; //初始化结构体LoadResult
    result.loadedCount=0;
    ifstream file("books.txt"); 
    
    if (file.is_open()) {
        
		string line;//line用于加载后存储一整行的数据，以便后续进行解析判断B，R 
        int lineNumber = 0;//linenumber用于记录加载的行数 
        string risbn = ""; // 全局记录当前书的 ISBN
		int i=0;//用于errorLines数组的下标 
		
        while (getline(file, line)) {
            
			lineNumber++;
            if (line.empty()) continue;//如果出现空行，会跳过后加载下一行 
			
            stringstream ss(line);//ss：装line的“管道”，用与下面的切割 
            string tag;//这三段的代码是用于将line中的信息分割装入“盒子”并打上“tag”标签。信息存于ss中，geiline向外抽取信息装入字符串tag中，直到遇到“，”
            getline(ss, tag, ','); //这里先切下B，R标签用下列循环的判断 

            if (tag == "B") {
                string isbn, title, author, copyStr, totalStr;//定义标签 
                
                if (getline(ss, isbn, ',') && getline(ss, title, ',') && getline(ss, author, ',') &&                 
                    getline(ss, copyStr, ',') && getline(ss, totalStr, ',')){//将信息抽出并赋给五个字符串 
                    
					bookInfo b;//定义结构体，将信息赋给b后用于后续插入 
					
                    b.isbn = isbn; 
					b.title = title; 
					b.author = author;
                    b.copyNum = stringToInt(copyStr); 
					b.totalNum = stringToInt(totalStr);
                    
					result.loadedCount++;//成功加载书籍数加一 
                    
                    risbn = b.isbn; // 记录当前书的 ISBN
                    insertBook(b); // 调用insertBook将书籍信息插入 
					
                } else {
                    result.skippedLines++;//这里是如果五条信息没有正确抽出，就跳过 
                    result.errorLines[i]=lineNumber;//记录坏行行号 
					i++;
                }
            } 
            
            else if (tag == "R") {
                string reader, timeStr, returnStr;//定义标签 
                
                if (getline(ss, reader, ',') && getline(ss, timeStr, ',') && getline(ss, returnStr, ','))//将信息抽出赋给三个字符串 
				 {
                    recordInfo r;//定义结构体，将信息赋给r后用于后续插入 
                    
                    r.reader = reader; 
					r.recordTime = (time_t)stringToLong(timeStr); 
					r.isReturned = (stringToInt(returnStr) == 1);
                    
                    if (!risbn.empty()) {
                        addRecord(risbn, r); // 调用addRecord底层插入记录 risbn 
                    }
                    
                } else {
                    result.skippedLines++;//这里如果三条信息没有正确抽出跳过 
                    result.errorLines[i]=lineNumber;//记录坏行行号 
					i++;
                }
            } else {
                result.skippedLines++;//这里因为该行的第一个标签出了问题导致跳过这一行 
                result.errorLines[i]=lineNumber;//记录坏行行号
				i++; 
            }
        }
        file.close();
    } else {
       result.loadFS=FileStatus::WRITE_FAILED;//如果文件打开失败，返回 
    }
    return result;//返回 结构体记录的结果，坏行行号等记录 
}

FileStatus saveData() {
   
    vector<bookInfo> books;
    collectAllBooks(books); //定义数组books并获取书籍信息 
    
    
    if (books.empty()) {
        return FileStatus::WRITE_FAILED; 
    }//检查数组内是否为空，防止将文本旧数据清除
    
    ofstream file("books.txt", ios::trunc); //ios::trunc是在文件打开时将文件内容清除
    if (!file.is_open()) return FileStatus::CANNOT_OPEN; 

    
    for (int i = 0; i < books.size(); ++i) {//books.size()是 <vector>自带的函数，表示数组内存了几本书 
        
        file << "B," << books[i].isbn << ","
             << books[i].title << ","
             << books[i].author << ","
             << books[i].copyNum << ","
             << books[i].totalNum << "\n";// 写入书籍信息
        
        vector<recordInfo> bookRecords;
        collectRecord(books[i].isbn, bookRecords); // 拿着书的 ISBN 去底层拉取对应的记录

        if(collectRecord(books[i].isbn, bookRecords) == TableStatus::OK) {
			for (int j = bookRecords.size() - 1; j >= 0; j--) {
         	   file << "R," << bookRecords[j].reader << ","
          	        << bookRecords[j].recordTime << ","
         	        << (bookRecords[j].isReturned ? 1 : 0) << "\n";
        	}// 倒序遍历写入，这里是因为传回来的数据需要让最新的记录放在最下方，便于在另一层的头插法放置 
		}//如果没有查到记录直接跳过 
        
    }
    
    file.close();
    return FileStatus::OK;
}









