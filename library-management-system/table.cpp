#include "table.h"
#include "hash.h"
using namespace std;

//借阅记录节点的结构体定义 
struct recordNode{
	recordInfo record;//借阅记录信息 
	recordNode *next=nullptr;//指向下一个记录节点 
};

//书籍节点的结构体定义 
struct bookNode{
	bookInfo book;//书籍信息 
	bookNode *next=nullptr;//指向下一个书籍节点 
	recordNode *recordHead=nullptr;//指向借阅记录链 
};

//将桶数扩容为接近两倍的质数 
size_t nextSize(size_t oldsize){
	size_t n=oldsize*2+1;
	if( n<3 ) n=3;
	while( 1 ){//判断质数 
		bool isPrime=1; 
		size_t i;
		for( i=3 ; i<=n/i ; i+=2 ){
			if( n%i==0 ){
				isPrime=0;
				break;
			}
		}
		if( isPrime ) return n;
		n+=2;
	}
}

//哈希表的类定义 
class hashTable{
private:
	vector<bookNode*> buckets;//桶数组，装书籍结点 
	int bookNum=0;//书籍总数 
public:
	//初始化分配空桶 
	hashTable(size_t count=1009) { buckets.assign(count,nullptr); }
	//返回桶数 
	int bucketSize() { return buckets.size(); }
	//返回书籍数 
	int bookCount() { return bookNum; }
	//桶数组扩容并重新散列
	TableStatus rehash(){
		size_t newsize=nextSize(buckets.size());
		vector<bookNode*> newBuckets(newsize,nullptr);//新桶数 
		for( bookNode* p:buckets ){//遍历原桶数组 
			while(p){
				bookNode* next=p->next;
				unsigned int hashNum=hashIsbn(p->book.isbn);
				size_t index=hashNum%newsize;
				p->next=newBuckets[index];//头插法，无头结点 
				newBuckets[index]=p;
				p=next;
			}
		}
		buckets.swap(newBuckets);//使用swap交换 
		return TableStatus::OK;
	} 
	//在桶中书籍链表查找书籍节点
	bookNode* findBookNode(const string& isbn){
		unsigned int hashNum=hashIsbn(isbn);//计算哈希数 
		size_t index=hashNum%buckets.size();//计算对应下标 
		bool res=false;
		bookNode *p=buckets[index];
		while(p){//在链表中查找 
			if( p->book.isbn==isbn ){
				res=true; break;
			}
			p=p->next;
		}
		if( res==true )	return p;
		return nullptr;
	}
	//向桶中书籍链表插入新书籍节点 
	TableStatus insert(const bookInfo& b){
		if( findBookNode(b.isbn)!=nullptr ){//检查是否已有此书 
			return TableStatus::DUPLICATE;
		} 
		while( 1.0*(bookNum+1)/buckets.size()>0.75 ){//判断是否需要扩容，取0.75作为阈值 
			TableStatus s=rehash();
			if( s!=TableStatus::OK )
				return s;
		}
		unsigned int hashNum=hashIsbn(b.isbn);
		size_t index=hashNum%buckets.size();
		bookNode* node=new bookNode;
		node->book=b;//使用头插法，且不使用头结点 
		node->next=buckets[index];
		buckets[index]=node;
		bookNum++;
		return TableStatus::OK;
	}
	//向书籍节点中借阅记录链插入记录节点 
	TableStatus insertRec(const string& isbn,const recordInfo& r){
		bookNode* p=findBookNode(isbn);
		if( p==nullptr )
			return TableStatus::NOT_FOUND;//未找到书 
		recordNode* rp=new recordNode;
		rp->record=r;//头插法 
		rp->next=p->recordHead;
		p->recordHead=rp;
		return TableStatus::OK;
	}
	//获取所有书籍信息 
	TableStatus collectAllNodes(vector<bookInfo>& books){
		for( bookNode* p:buckets ){//遍历所有桶数组 
			if( p==nullptr ) continue;
			bookNode* i=p;
			while(i!=nullptr){
				books.push_back(i->book);
				i=i->next;
			}
		}
		return TableStatus::OK;
	}
	//获取某本书的借阅记录 
	TableStatus collectRecNodes(const string& isbn,vector<recordInfo>& rec){
		bookNode* p=findBookNode(isbn);//调用查找书籍节点函数 
		if( p==nullptr )
			return TableStatus::NOT_FOUND;//未找到 
		recordNode* rp=p->recordHead;
		while(rp!=nullptr){//遍历借阅链表 
			rec.push_back(rp->record);
			rp=rp->next;
		}
		return TableStatus::OK;
	}
	//取走一本书 
	TableStatus getOne(const string& isbn){
		bookNode* p=findBookNode(isbn);//调用查找书籍节点函数 
		if( p==nullptr )
			return TableStatus::NOT_FOUND;
		if( p->book.copyNum==0 )//已无库存 
			return TableStatus::NO_COPY;
		p->book.copyNum--;//书籍数量减一 
		return TableStatus::OK;
	}
	//放回一本书 
	TableStatus putBackOne(const string& isbn){
		bookNode* p=findBookNode(isbn);
		if( p==nullptr )
			return TableStatus::NOT_FOUND;
		p->book.copyNum++;//书籍数量加一 
		return TableStatus::OK; 
	}
	//将书的借阅记录状态改为已还 
	TableStatus turnReturnSign(const string& isbn,const takeInfo& info){
		bookNode* p=findBookNode(isbn);
		if( p==nullptr )
			return TableStatus::NOT_FOUND;
		recordNode* rp=p->recordHead;
		while(rp!=nullptr){//遍历借阅链表 
			if( rp->record.reader==info.reader && rp->record.isReturned==false ){//要求借书人名字相同且未还书 
				rp->record.isReturned=true;
				return TableStatus::OK;
			}
			rp=rp->next;
		}
		return TableStatus::NO_UNRETURNED;
	}
};

//唯一哈希表实例 
static hashTable g_table;

//插入一本书籍,由文件层调用 
TableStatus insertBook(const bookInfo& b){
	return g_table.insert(b);
}

//写入一条借阅记录,由文件层和业务层调用 
TableStatus addRecord(const std::string& isbn,const recordInfo& r){
	return g_table.insertRec(isbn,r);
}

//获取所有书籍的数目,由文件层调用 
TableStatus getBookCount(int &num){
	num=g_table.bookCount();
	return TableStatus::OK;
}

//获取所有书籍的信息，会先清空传入的vector，由文件层调用 
TableStatus collectAllBooks(std::vector<bookInfo>& books){
	books.clear();//提前清空数组 
	return g_table.collectAllNodes(books);
}

//获取某本书的所有借阅记录,由文件层和业务层调用 
TableStatus collectRecord(const std::string& isbn,std::vector<recordInfo>& rec){
	rec.clear();//提前清空数组 
	return g_table.collectRecNodes(isbn,rec);
}

//获取某本书的信息，由业务层调用 
TableStatus findBook(const std::string& isbn,bookInfo& b){
	bookNode* p=g_table.findBookNode(isbn);
	if( p==nullptr ) return TableStatus::NOT_FOUND;//未找到书 
	b=p->book;
	return TableStatus::OK;
}

//取出一本书，由业务层调用 
TableStatus takeOneCopy(const std::string& isbn){
	return g_table.getOne(isbn);
}

//放回一本书，由业务层调用(依赖closeRecord先校验) 
TableStatus putBackOneCopy(const std::string& isbn){
	return g_table.putBackOne(isbn);
}

//将借阅记录标为已还，由业务层调用 
TableStatus closeRecord(const std::string& isbn,const takeInfo& info){
	return g_table.turnReturnSign(isbn,info);
}






