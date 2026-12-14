#pragma once

#ifndef __LHOOK_H__
#define __LHOOK_H__
#endif // !__LHOOK_H__

#ifndef _WINDOWS_
#include<Windows.h>
#endif // !_WINDOWS_

#include <vector>
typedef struct
{
	LPVOID procAddr;    //替换或被替换函数地址
	BYTE  codeBuf[5];  //入口代码缓存
}LInlineCode;


class LHook
{
public:
	LHook();
	~LHook();

public:

	void Init();

	BOOL EnablePrivilege();

	BOOL InjectByThread(DWORD pId, LPCTSTR szDllName); //远程线程注入DLL

	BOOL SetInlineHook(const TCHAR* szHookDll, const char* lpHookProcName, const TCHAR* pszDll, const char* lpDllProcName);  // 安装inline挂钩

	BOOL RemoveInlineHook(const TCHAR* szHookDll, const char* lpHookProcName); //移除inline挂钩,

	BOOL SetPeHook(LPCTSTR pNameOfPe, DWORD OldFuncAddr, PDWORD pNewFuncAddr);//安装PE挂钩

	FARPROC GetDllProcAddr(const char * procName, const TCHAR * DllName);

private:
	
	BOOL InlineWrite(LPVOID pStartAddr, LPCVOID lpBuf, SIZE_T nSiz);  //修改指定位置代码

	void AddInlineCode(LInlineCode* pCode);        //

	int GetInlineCode(LPVOID procAddr);//

	void SetV(BYTE*lpbuf, DWORD dwnewv);

private:

	std::vector<LInlineCode> InlineCodeArr;

	CRITICAL_SECTION g_cs;//修改代码同步
	CRITICAL_SECTION g_ac;//安装移除同步
};

