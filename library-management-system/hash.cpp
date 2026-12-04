#include "hash.h"
#include <string>
#include <cmath>
using namespace std;

//将ISBN号转为唯一对应的哈希值 
unsigned int hashIsbn(const std::string& isbn){
	string s=isbn.substr(4,8);
	int res=0,e=0;
	for( char c:s ){
		c=c-'0';
		res+=c*pow(10,e);
		e++;
	}
	return res;
}

//对照用——另一种算法 
unsigned int hashIsbnSimple(const std::string& isbn){
	int res=0;
	for( char c:isbn ){
		c=c-'0';
		res+=c;
	}
	return res;
}
