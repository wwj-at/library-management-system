#include "hash.h"
#include <string>
#include <cmath>
using namespace std;

//哈希函数，将ISBN号转为唯一对应的哈希值 ，使用BKDR hash哈希函数，seed=131 
unsigned int hashIsbn(const std::string& isbn){
	unsigned int seed=131;
	unsigned int res=0;
	for( char c:isbn ){
		res=res*seed+c;
	}
	return res;
}

//对照哈希函数1，取ISBN第5-12位，将其取反作为哈希数 
unsigned int hashIsbnSimple1(const std::string& isbn){
	string s=isbn.substr(4,8);
	unsigned int res=0,e=0;
	for( char c:s ){
		c=c-'0';
		res+=c*pow(10,e);
		e++;
	}
	return res; 
}

//对照哈希函数2，取ISBN每一位，将它们的ASCII码直接相加作为哈希数 
unsigned int hashIsbnSimple2(const std::string& isbn){
	unsigned int res=0;
	for( char c:isbn ){
		res+=c;
	}
	return res;
}

