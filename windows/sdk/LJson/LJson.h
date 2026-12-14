
//JSON解析器
#ifndef __LJSON_H__
#define  __LJSON_H__
#endif // __LJSON_H__

#pragma once

#ifndef  _STRING_
#include <string>
#endif

#ifndef _VECTOR_
#include <vector>
#endif

#ifndef __LK_H__
#include "../LK.h"
#endif



typedef struct  _lk_JSON_VALUE
{
	union{

		bool    boolean;
		double  number;

	}value;

	std::string str;

}LJsonValue;



class LJson
{
public:
	LJson(void);
	LJson(char*strJson);
	~LJson(void);

public:

	bool IsJson();  //json验证结构
    bool IsJson(const char* szStr);  //验证串是不是json

	LJson&  Obj(std::string strKey);    //处理json串的对象
	LJson& Array(unsigned index);   //处理josn串的数组
	LJsonValue&    value();  //处理json串的值
	std::vector<std::string>& Array();
private:

	unsigned GetChildNode(const char*pStart,char flag);  //获取闭包
	bool yzJson(std::string strJson) ;//验证JSON格式是否正确
	LDataType GetValueType(std::string strVal);  //获取
	unsigned GetKeyNameIndex(std::string KeyName,std::string StrObj);   //搜索对象某个键名的序号，返回0代表不存在

private:
	bool m_Isjson;
	std::string m_json;
	std::string m_obj;
	std::vector<std::string> m_arry;
	LJsonValue m_value;
};

