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

//哈希表的类定义 
class hashTable{
private:
	vector<bookNode*> buckets;//桶数组，装书籍结点 
	int bookNum=0;//书籍总数 
public:
	//初始化分配空桶 
	hashTable(int count=1009) { buckets.assign(count,nullptr); }
	//返回桶数 
	int bucketSize() { return buckets.size(); }
	//返回书籍数 
	int bookCount() { return bookNum; }
	//在桶中书籍链表查找书籍节点
	bookNode* findBookNode(const string& isbn){
		unsigned int hashNum=hashIsbn(isbn);
		size_t index=hashNum%buckets.size();
		bool res=false;
		bookNode *p=buckets[index];
		while(p){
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
		for( bookNode* p:buckets ){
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
		bookNode* p=findBookNode(isbn);
		if( p==nullptr )
			return TableStatus::NOT_FOUND;
		recordNode* rp=p->recordHead;
		while(rp!=nullptr){
			rec.push_back(rp->record);
			rp=rp->next;
		}
		return TableStatus::OK;
	}
	//取走一本书 
	TableStatus getOne(const string& isbn){
		bookNode* p=findBookNode(isbn);
		if( p==nullptr )
			return TableStatus::NOT_FOUND;
		if( p->book.copyNum==0 )
			return TableStatus::NO_COPY;
		p->book.copyNum--;
		return TableStatus::OK;
	}
	//放回一本书 
	TableStatus putBackOne(const string& isbn){
		bookNode* p=findBookNode(isbn);
		if( p==nullptr )
			return TableStatus::NOT_FOUND;
//		if( p->book.copyNum==p->book.totalNum )
//			return TableStatus::OUT_OF_MEMORY;待修改状态码STOCK_FULL
		p->book.copyNum++;
		return TableStatus::OK; 
	}
	//将书的借阅记录状态改为已还 
	TableStatus turnReturnSign(const string& isbn,const takeInfo& info){
		bookNode* p=findBookNode(isbn);
		if( p==nullptr )
			return TableStatus::NOT_FOUND;
		recordNode* rp=p->recordHead;
		while(rp!=nullptr){
			if( rp->record.reader==info.reader && rp->record.isReturned==false ){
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

//写入一条借阅记录,由文件层和业务层调用 *****************************
TableStatus addRecord(const std::string& isbn,const recordInfo& r){
	return g_table.insertRec(isbn,r);
}

//获取所有书籍的数目,由文件层调用 
TableStatus getBookCount(int &num){
	num=g_table.bookCount();
	return TableStatus::OK;
}

//获取所有书籍的信息，会先清空传入的vector，由文件层调用 *************************
TableStatus collectAllBooks(std::vector<bookInfo>& books){
	books.clear();
	return g_table.collectAllNodes(books);
}

//获取某本书的所有借阅记录,由文件层和业务层调用 ***********************
TableStatus collectRecord(const std::string& isbn,std::vector<recordInfo>& rec){
	rec.clear();
	return g_table.collectRecNodes(isbn,rec);
}

//获取某本书的信息，由业务层调用 
TableStatus findBook(const std::string& isbn,bookInfo& b){
	bookNode* p=g_table.findBookNode(isbn);
	if( p==nullptr ) return TableStatus::NOT_FOUND;
	b=p->book;
	return TableStatus::OK;
}

//取出一本书，由业务层调用 ************************
TableStatus takeOneCopy(const std::string& isbn){
	return g_table.getOne(isbn);
}

//放回一本书，由业务层调用(依赖closeRecord先校验) **********************
TableStatus putBackOneCopy(const std::string& isbn){
	return g_table.putBackOne(isbn);
}

//将借阅记录标为已还，由业务层调用 ********************
TableStatus closeRecord(const std::string& isbn,const takeInfo& info){
	return g_table.turnReturnSign(isbn,info);
}






