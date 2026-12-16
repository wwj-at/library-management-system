#include "hash.h"
#include "file.h"
#include "types.h"
#include "status.h" 
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

int stringToInt(const string& str);
long stringToLong(const string& str);
LoadResult loadData();

vector<int> cnt(1000003,0);

int main(){
	cout<<"---使用哈希函数BKDR hash,seed=131---\n"
		<<"---测试一百万本书（已打散）---\n\n";
	clock_t c1=clock();
	LoadResult test=loadData();
	clock_t c2=clock();
	cout<<"已加载"<<test.loadedCount<<"本书"<<endl;
	cout<<"跳过"<<test.skippedLines<<"本书"<<endl;
	cout<<"读取与解析耗时："<<(double)(c2-c1)/CLOCKS_PER_SEC<<"秒\n"<<endl;
	int buckets=0;
	int maxlen=0;
	double ASL=0;//平均查找长度 
	for( auto& it:cnt ){
		if( it>maxlen ) maxlen=it;
		buckets+=(it>0);
		ASL+=1.0*it*(it+1)/2;
	}
	ASL=1.0*ASL/1e6;
	cout<<"总桶数:"<<1000003<<"\n"
		<<"用到的桶数:"<<buckets<<"\n"
		<<"装载因子:"<<1.0*1e6/1000003<<"\n"
		<<"最大链长:"<<maxlen<<"\n"
		<<"平均链长:"<<1.0*1e6/buckets<<"\n"
		<<"书本视角冲突率:"<<1.0*(1e6-buckets)/1e6<<"\n"
		<<"平均查找长度:"<<ASL<<"\n";
	return 0;
}



int stringToInt(const string& str) {
    stringstream ss(str); int val = 0; ss >> val; return val;
}
long stringToLong(const string& str) {
    stringstream ss(str); long val = 0; ss >> val; return val;
}
//两个函数将文本转化为数字 
LoadResult loadData() {
    LoadResult result; //初始化结构体LoadResult
    result.loadedCount;
    ifstream file("books1m1.txt"); 
    
    if (file.is_open()) {
        
		string line;//line用于加载后存储一整行的数据，以便后续进行解析判断B，R 
        int lineNumber = 0;//linenumber用于记录加载的行数 
		int i=0;//用于errorLines数组的下标 
		
        while (getline(file, line)) {
            
			lineNumber++;
            if (line.empty()) continue;//如果出现空行，会跳过后加载下一行 
			
            stringstream ss(line);//ss：装line的“管道”，用与下面的切割 
            string tag;//这三段的代码是用于将line中的信息分割装入“盒子”并打上“tag”标签。信息存于ss中，geiline向外抽取信息装入字符串tag中，直到遇到“，”
            getline(ss, tag, '|'); //这里先切下B，R标签用下列循环的判断 

            if (tag == "B") {
                string isbn, title, author, copyStr, totalStr,publisher;//定义标签 
                
                if (getline(ss, isbn, '|') && getline(ss, title, '|') && getline(ss, author, '|')&&getline(ss,publisher,'|') 
					&&getline(ss, copyStr, '|') && getline(ss, totalStr, '|')){//将信息抽出并赋给六个字符串 
                    
					int idx=hashIsbn(isbn)%1000003;
					cnt[idx]++;
					result.loadedCount++;//成功加载书籍数加一 
					
                } else {
                    result.skippedLines++;//这里是如果六条信息没有正确抽出，就跳过 
                    result.errorLines[i]=lineNumber;//记录坏行行号
					i++;
                }
            } 
            
            else if (tag == "R") {
                
            } else {
                result.skippedLines++;//这里因为该行的第一个标签出了问题导致跳过这一行 
                result.errorLines[i]=lineNumber;//记录坏行行号
				i++; 
            }
        }
        file.close();
    } else {
       result.loadFS=FileStatus::CANNOT_OPEN;//如果文件打开失败，返回 
    }
    return result;//返回 结构体记录的结果，坏行行号等记录 
}
