
//系统环境操作控制类

#ifndef __LENV_H__
#define __LENV_H__
#endif 
#pragma once

#ifndef _WINDOWS_
#include <Windows.h>
#endif
#pragma comment(lib,"Advapi32.lib")

struct LRegValue
{
	DWORD dwSize;
	DWORD dwType;
	BYTE* Temp;
};


class LEnv
{
public:
	LEnv(void);
	~LEnv(void);


public:

	BOOL  RegCreate(HKEY hRootKey,LPCTSTR lpSubKey,LPTSTR lpClass,PHKEY pOpenKey,BOOL b64=FALSE);

	LRegValue* RegRead(HKEY hRootKey,LPCTSTR lpSubKey,LPCTSTR lpValueKey,BOOL b64=FALSE );

	BOOL  RegSet(HKEY hRootKey,LPCTSTR lpSubKey,LPCTSTR lpValueKey,DWORD Type,BYTE* lpBuf,DWORD dwSize,BOOL b64=FALSE);

	BOOL  RegDelete(HKEY hRootKey,LPCTSTR lpSubKey,LPCTSTR lpValueKey,BOOL b64=FALSE);

	BOOL  RegRemove(HKEY hRootKey,LPCTSTR lpSubKey); //移除指定子项下的所有键和值

	BOOL  AddSysEnv(DWORD Type,LPCTSTR Name, BYTE *Value,DWORD dwSize);      //通过注册表新增系统环境变量

	BOOL  DelSysEnv(LPCTSTR Name);   //通过注册表删除系统环境变量

	BOOL  AddUserEnv(DWORD Type, LPCTSTR Name, BYTE *Value, DWORD dwSize);      //通过注册表新增当前用户环境变量

	BOOL  DelUserEnv(LPCTSTR Name);            //通过注册表删除当前用户环境变量

	BOOL  ExpandSysPath(LPCTSTR lpEnv);   //扩展path变量

	BOOL  RemovSysPath(LPCTSTR lpEnv);    //从path变量中移除某个值

	void  FreeRegValue( LRegValue* value);    //释放RegValue对象
private:

	int FindTchar(LPCTSTR lpStr,TCHAR a ,DWORD dwFrom=0);


};

// REG_SZ: 字符串
// REG_BINARY: 二进制
// REG_DWORD: // DWORD32
// REG_QWORD: //64位值
//REG_MULTI_SZ: //多字符串值
//REG_EXPAND_SZ: //可扩充字符串