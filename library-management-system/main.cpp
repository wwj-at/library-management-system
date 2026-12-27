#include <iostream>
#include <ctime>
#include "menu.h"
#include "file.h"
using namespace std;
int main(){
	clock_t c1=clock();
	LoadResult test=loadData();
	if(test.loadFS==FileStatus::CANNOT_OPEN)
		cout<<"文件打开失败"<<endl;
	else{
		cout<<"已加载"<<test.loadedCount<<"本书"<<endl;
		if(test.skippedLines>0){
			cout<<"部分数据读取失败，共"<<test.skippedLines<<"行"<<endl;
		}
		clock_t c2=clock();
		cout<<"时长："<<(double)(c2-c1)/CLOCKS_PER_SEC<<"秒"<<endl;
		menu();
	}
	return 0;
}
