#ifndef __LPOOL_H__
#define __LPOOL_H__
#endif // !__LPOOL_H__
#include<Windows.h>

//默认块大小
#define  DEFAULT_BLOCK_SIZE  1024*1024    

template <typename T>

//池数据单元结构模板
struct LPoolUnit
{
	unsigned char bStatus; //状态标识
	T    mUnit;   // 元素
	
};


template <typename T>

//池单元结点结构模板
struct LPoolNode
{
	LPoolNode<T>* pNext;
	LPoolUnit<T>* pUnit;

};


//HZC池模板
template <typename T>
class LPool
{

public:
	LPool();

   ~LPool();

public:
	static LPool<T>* Create(unsigned long dwBlockSize=0);     // 池创建函数，参数:分配内存块的单位大小

	T*  NewUnit();                                            //从池中获取一个可用单元，成功则返回单元ID，失败返回-1；

	void   ReSetUnit(void* pAddr);                            //重置一个单元

	unsigned long  Size();                            //

	T* operator [](unsigned long i)
	{
	     if((i<this->m_Size)&&(this->m_Size>0))
		 {
			 unsigned long dwIndex=i/this->m_dwNumOfBlock;
			 unsigned long x=i-dwIndex*this->m_dwNumOfBlock;
			 LPoolNode<T>* pNode=this->m_pNode;
			 while(dwIndex)
			 {
			     pNode=pNode->pNext;
				 dwIndex-=1;
			 }

			 if(pNode)
			 {
				 return (&(pNode->pUnit[i].mUnit));
			 }
		 }

       return NULL;
	}

private:


	CRITICAL_SECTION m_cs;                              //关键段

	unsigned long  m_dwNumOfBlock;

	unsigned long  m_dwCurBlockNum;

	unsigned long  m_Size;       

	LPoolNode<T>  *m_pNode;

};




template <typename T>
LPool<T>::LPool()
{
	this->m_pNode=NULL;
	this->m_dwCurBlockNum=0;
	this->m_dwNumOfBlock=0;
	this->m_Size=0;
	InitializeCriticalSection(&this->m_cs);

}

template <typename T>
LPool<T>::~LPool()
{

	LPoolNode<T> *p;
	
	while(this->m_pNode)
	{  
		p=this->m_pNode;
		this->m_pNode=this->m_pNode->pNext;
		if(p->pUnit)
		{
		   delete [](p->pUnit);
		}
		delete p;
		
	}

	this->m_dwCurBlockNum=0;
	this->m_dwNumOfBlock=0;
	this->m_Size=0;
	DeleteCriticalSection(&this->m_cs);

}

template <typename T>
LPool<T> *LPool<T>::Create( unsigned long dwBlockSize/*=0*/ )
{
	unsigned long BlockSize= dwBlockSize > sizeof(T) ? dwBlockSize : DEFAULT_BLOCK_SIZE; //块大小默认1M

	LPool<T> *pPool=new LPool<T>();

	if(pPool==NULL)  return NULL;

	DWORD dwUnitNum=(BlockSize+sizeof(T))/sizeof(T);

	DWORD dwAllocSize=dwUnitNum*sizeof(T);
	pPool->m_pNode=new LPoolNode<T>;

	if(pPool->m_pNode)
	{
	    pPool->m_pNode->pUnit=new LPoolUnit<T>[dwUnitNum];
		if( pPool->m_pNode->pUnit)
		{
		
			memset(pPool->m_pNode->pUnit,0,dwAllocSize);
			pPool->m_pNode->pNext=NULL;
			pPool->m_dwCurBlockNum=1;
			pPool->m_dwNumOfBlock=dwUnitNum;
			return pPool;

		}

	}
	delete pPool;
	return NULL;



}


template <typename T>
T *LPool<T>::NewUnit()
{
	LPoolNode<T> *pPreNode = this->m_pNode;
	LPoolNode<T> *pNode = this->m_pNode;
	T* Ret=NULL;
	EnterCriticalSection(&this->m_cs);
	while(pNode)
	{

		for(unsigned i=0;i<this->m_dwNumOfBlock;i++)
		{
			if(this->m_pNode->pUnit[i].bStatus==0)
			{
				
			   this->m_pNode->pUnit[i].bStatus=1;
			   Ret=(&(this->m_pNode->pUnit[i].mUnit));
			   break;
			}
		}
		pPreNode = pNode;
		pNode = pNode->pNext;

	}

	if(Ret==NULL)
	{
		unsigned long dwAllocSize=this->m_dwNumOfBlock*sizeof(T);
		//分配新块

		pNode=new LPoolNode<T>;
		if(pNode)
		{
		  pNode->pUnit=new LPoolUnit<T>[this->m_dwNumOfBlock];
		  if(pNode->pUnit)
		  {

			 memset(pNode->pUnit,0,dwAllocSize);
		     pNode->pNext=NULL;
			 pPreNode->pNext=pNode;
			 this->m_dwCurBlockNum+=1;
			 pNode->pUnit[0].bStatus=1;
			 Ret= &(pNode->pUnit->mUnit);

		  }

		}
		delete pNode;

	}
	

	if(Ret)
	{
	  this->m_Size+=1;
	}

	LeaveCriticalSection(&this->m_cs);
	return Ret;


}

template <typename T>
void LPool<T>::ReSetUnit( void* pAddr )
{

	LPoolUnit<T>*  pUnit=(LPoolUnit<T>*)((BYTE*)pAddr-1);

	if(pUnit)
	{
		EnterCriticalSection(&this->m_cs);
		if(pUnit->bStatus==1)
		{

			memset(pUnit,0,sizeof(LPoolUnit<T>));
			pUnit->bStatus=0;
			this->m_Size-=1;
		}

		LeaveCriticalSection(&this->m_cs);

	}
	

}

template <typename T>
unsigned long LPool<T>::Size()
{
	return this->m_Size;
}

