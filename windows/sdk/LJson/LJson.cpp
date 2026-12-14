#include "StdAfx.h"
#include "LJson.h"


LJson::LJson(void)
{

	this->m_json="";
	this->m_obj="";
	this->m_arry.clear();
	this->m_Isjson=false;
}


LJson::LJson( char*strJson )
{
	const char*pStart=strJson;
	int len=strlen(pStart);
	this->m_Isjson=false;
	unsigned x=0;

	if(len>0)
	{
		while(*pStart!=0x0)
		{
			if(*pStart<=0x20 && x % 2==0)
			{
				pStart++;
				continue;
			}
			this->m_json+=*pStart;
			if(*pStart=='"') x++;
			pStart++;
		}
	}

	if(this->yzJson(this->m_json.c_str()))
	{
	   this->m_Isjson=true;
	   this->m_obj=this->m_json;
	}


}



LJson::~LJson(void)
{
}


bool LJson::yzJson( std::string strJson )
{


	std::string strTemp="";
	std::string Val="";
	const char*pStr=NULL;
	unsigned long index=0;
	unsigned long endx=0;
	unsigned NodeLen=0;

	LDataType Type=GetValueType(strJson);

	if(Type==_undefined)  return false;
	if(Type<_array)       return true;
    strJson=strJson.substr(1,strJson.length()-2); //剥皮

	if(Type==_object)
	{
	   
		if(strJson.length()>0 && strJson.length()<4)  return false;  //不允许键名为空
		if(strJson.length()>0 && strJson.at(0)!=0x22) return false;
		if((index=strJson.find(0x22,1))==std::string::npos) return false;
		if(strJson.at(index+1)!=':') return false;
		strJson=strJson.substr(index+2,strJson.length()-index-2);

	}

	if(strJson.length()==0) return true;

	//循环验证
	unsigned i=0;
	unsigned j=0;
	while(i<strJson.length()-1)
	{
	
		NodeLen=0;

		//验证子节点

		if(strJson.at(i)=='[' || strJson.at(i)=='{')
		{
			NodeLen=this->GetChildNode(&((strJson.c_str())[i]),strJson.at(i)); //获得子节点

			if(NodeLen>0)
			{

				strTemp=strJson.substr(i,NodeLen);


				if(!(this->yzJson(strTemp.c_str())))  return false;	 
			}

		}else{
			     NodeLen=strJson.length()-i;

                 if( strJson.at(i)==0x22 && (index=strJson.find(0x22,i+1))!=std::string::npos)  NodeLen=index-i+1;

	             else  if((index=strJson.find(',',i))!=std::string::npos)  NodeLen=index-i;

				 strTemp=strJson.substr(i,NodeLen);
		         if(!(this->yzJson(strTemp.c_str())))  return false;

		}
		i+=NodeLen;                          //指向兄弟节点起始
		if(  i<strJson.length()-1 && strJson.at(i)!=',')     return false;
		i+=1; //跳过逗号

		//如果是对象需满足对象格式
		if((i<strJson.length()-1) && Type==_object)
		{
			if(strJson.at(i)!= 0x22) return false;
			if((index=strJson.find(0x22,i+1))==std::string::npos) return false;
			if(index<i) return false;    //
			if(strJson.at(index+1)!=':') return false;
			i=index+2; //跳过键名

		}


	}

	return true;

}



bool LJson::IsJson(const char* szStr)
{
	std::string strJson="";
	const char*pStart=szStr;
	int len=strlen(pStart);
	unsigned x=0;

	if(len>0)
	{

		while(*pStart!=0x0)
		{

			if(*pStart<=0x20 && x%2==0)
			{
				pStart++;
				continue;
			}
			strJson+=*pStart;
			if(*pStart=='"') x++;
			pStart++;
		}
	}

	return this->yzJson(strJson);
	
}

bool LJson::IsJson()
{
	return this->m_Isjson;
}


LJson& LJson::Obj( std::string strKey )
{

	unsigned index=0;
	unsigned NodeLen=0;
	unsigned pindex=0;
	index=this->GetKeyNameIndex(strKey,this->m_obj);
	if(index>0)
	{
		char a=m_obj.at(index);
		NodeLen=this->m_obj.length()-index-1;
	    if(this->m_obj.at(index+1)=='[' || this->m_obj.at(index+1)=='{')
		{
			NodeLen=this->GetChildNode(&((this->m_obj.c_str())[index+1]),this->m_obj.at(index+1));
			
		}else if( this->m_obj.at(index+1)==0x22 && (pindex=this->m_obj.find(0x22,index+2))!=std::string::npos)  NodeLen=pindex-index;

		 else  if((pindex=this->m_obj.find(",",index+1))!=std::string::npos) NodeLen= pindex-index-1;
			
		
		 this->m_obj=this->m_obj.substr(index+1,NodeLen);

	}
	else
	{
		this->m_obj = "";
	}

	return *this;
}

LJson& LJson::Array(unsigned index)
{
	this->m_arry.clear();
	std::string obj=m_obj;
	std::string Child="";
	unsigned pindex=0;
	unsigned NodeLen=0;
	
	//解析数组
	if(this->GetValueType(obj)!=_array) { this->m_obj = ""; return *this; }

	while(obj.length()>2)
	{	
		NodeLen=obj.length()-2;
		if(obj.at(1)=='{' || obj.at(1)=='[' )   NodeLen=this->GetChildNode(&((obj.c_str())[1]),obj.at(1));

		else if( obj.at(1)==0x22 && (pindex=obj.find(0x22,2))!=std::string::npos)  NodeLen=pindex;

		else  if((pindex=obj.find(",",2))!=std::string::npos)                      NodeLen= pindex-1;

		Child=obj.substr(1,NodeLen);
		this->m_arry.push_back(Child);

		obj=obj.substr(NodeLen+1,obj.length()-NodeLen-1);

	}
	if (this->m_arry.size() <= index) { this->m_obj = ""; return *this; }
	this->m_obj = this->m_arry[index];
	return *this;
}

std::vector<std::string>& LJson::Array()
{
	this->m_arry.clear();

	std::string obj=m_obj;
	std::string Child="";
	unsigned pindex=0;
	unsigned NodeLen=0;

	//解析数组
	if(this->GetValueType(obj)==_array)
	{

		while(obj.length()>2)
		{

			NodeLen=obj.length()-2;
			if(obj.at(1)=='{' || obj.at(1)=='[' )   NodeLen=this->GetChildNode(&((obj.c_str())[1]),obj.at(1));
			else if( obj.at(1)==0x22 && (pindex=obj.find(0x22,2))!=std::string::npos)  NodeLen=pindex;

			else  if((pindex=obj.find(",",2))!=std::string::npos)                      NodeLen= pindex-1;

			Child=obj.substr(1,NodeLen);
			this->m_arry.push_back(Child);

			obj=obj.substr(NodeLen+1,obj.length()-NodeLen-1);

		}

	}
	this->m_obj=this->m_json;
	return this->m_arry;

}

LJsonValue& LJson::value()
{
	memset(&(this->m_value),0,sizeof(LJsonValue));
	if(this->GetValueType(m_obj)==_boolean)  this->m_value.value.boolean=(m_obj=="TRUE" || m_obj=="true");
	else
	if(this->GetValueType(m_obj)==_number)   this->m_value.value.number=atof(m_obj.c_str());
	else
	if(this->GetValueType(m_obj)==_string)   this->m_value.str=m_obj.substr(1,m_obj.length()-2);
	else
    this->m_value.str=m_obj;
	this->m_obj=this->m_json;
	return this->m_value;
}

unsigned LJson::GetChildNode(const char*pStart,char flag )
{
	const char*pUp=pStart;  //上行
	const char*pDown=pStart;  //下行

	unsigned i=1;   //上行计数
	unsigned j=0;   //引号计数
	bool y=false;
	while(*pDown!=0x0)
	{
	   
		if(*pDown==0x22) j+=1;
		if(*pDown==flag+2 && j%2==0)  //标记不在字符串内
		{
			y=true;
			break;
		}

		pDown++;
	}

	if(y)
	{
	    pUp=pDown;
		while(pUp>pStart)
		{
		    if(*pUp==0x22) j-=1;
			
			if(*pUp==flag && j%2==0)
			{
			    i+=1;
			}
			pUp--;
		}

		while(i>0)
		{
			if(*pDown==0x22) j+=1;
		    
			if(*pDown==flag+2 && j%2==0) i-=1;

			if(*pDown==flag && j%2==0) i+=1;

         pDown++;
		}

	}

	return pDown-pStart;

}


LDataType LJson::GetValueType( std::string strVal )
{
	if(strVal.length()==0) return _undefined;

	if(strVal.front()==0x22 && strVal.back()==0x22) return  _string;

	if(strVal.front()=='[' && strVal.back()==']')    return  _array;

	if(strVal.front()=='{' && strVal.back()=='}')    return  _object;

	if(strVal=="TRUE" || strVal=="true" )           return  _boolean;

	if(strVal=="FALSE" || strVal=="false" )         return  _boolean;

	if(strVal=="NULL" || strVal=="null" )           return  _null;

	//数字验证支持小数
	unsigned j=0;
	for(unsigned i=0;i<strVal.length();i++)
	{
		if(strVal.at(i)==0x2e)
		{
			j+=1;
			continue;
		}
		if(j>1)  break;
		if(strVal.at(i)<'0' || strVal.at(i)>'9')   return _undefined;
	}
	return _number;
}


unsigned LJson::GetKeyNameIndex( std::string KeyName,std::string StrObj )
{
	unsigned NodeLen=0;
	unsigned Ret=0;
	unsigned CurIndex=0;
	unsigned index=0;
	unsigned pindex=0;
	unsigned NameLen=0;
	std::string obj=StrObj;
	std::string name="";
	unsigned i=0;

	if(this->GetValueType(obj)==_object && obj.length()>4)
	{
		//obj=obj.substr(1,obj.length()-2);

		while(obj.length()>4)
		{
			NodeLen=0;
			if(obj.at(1) != 0x22 ) break;
			index= obj.find(0x22,2);
			if(index == std::string::npos) break;
			if(obj.at(index+1)!=':') break;
			if(index<3) break;                 //键名不能为空

			index+=1;
			CurIndex+=index;                   //记录':'的位置

			name=obj.substr(2,index-3);

			if(name==KeyName) 
			{
				Ret=CurIndex;
				break;
			}

			//

			NodeLen=obj.length()-index-1;  //默认长度

			if(obj.at(index+1)=='[' || obj.at(index+1)=='{')  NodeLen=this->GetChildNode(&((obj.c_str())[index+1]),obj.at(index+1));

			else if( obj.at(index+1)==0x22 && (pindex=obj.find(0x22,index+2))!=std::string::npos)  NodeLen=pindex-index;

			else  if((pindex=obj.find(",",index+1))!=std::string::npos) NodeLen= pindex-index-1;

			index+=NodeLen+1;
			CurIndex+=NodeLen;
			CurIndex+=1; //下一段的起始下标
			obj=obj.substr(index,obj.length()-index); //下一逗号开始

		}


	}

	return Ret;
}



