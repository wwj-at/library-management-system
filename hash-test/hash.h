#pragma once
#include <string>

//哈希函数，将ISBN号转为唯一对应的哈希值 
unsigned int hashIsbn(const std::string&);

//对照哈希函数1 
unsigned int hashIsbnSimple1(const std::string&);

//对照哈希函数2 
unsigned int hashIsbnSimple2(const std::string&);
