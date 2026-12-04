#include <iostream>
#include "menu.h"
#include "file.h"
using namespace std;
int main(){
	LoadResult test=loadData();
	cout<<"跳过"<<test.skippedLines<<"本书"<<endl;
	cout<<"已加载"<<test.loadedCount<<"本书"<<endl;
	menu();
	
	return 0;
}
