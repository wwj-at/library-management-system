#pragma once
#include <string>

//将ISBN号转为唯一对应的哈希值 
unsigned int hashIsbn(const std::string&);

//对照用——另一种算法 
unsigned int hashIsbnSimple(const std::string&);
