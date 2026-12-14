#pragma once
#ifndef  LHOOKAPI
//#define LHOOKAPI extern "C" __declspec(dllimport)
#define LHOOKAPI extern "C"
#endif

#include <WinSock2.h>
#pragma comment(lib,"WS2_32.lib")
#include "../../sdk/LHook/LHook.h"


typedef int(__stdcall *LHOOK_WSARecv)(
	SOCKET s,
	LPWSABUF lpBuffer,
	DWORD dwBufferCount,
	LPDWORD lpNumberOfBytesRecvd,
	LPDWORD lpFlages,
	LPWSAOVERLAPPED lpoverlapped,
	LPWSAOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine
	);


LHOOKAPI BOOL SetInlineHook(const TCHAR* szHookDll, const char* lpHookProcName, const TCHAR* pszDll, const char* lpDllProcName);
LHOOKAPI BOOL SetPeHook(LPCTSTR pNameOfPe, DWORD OldFuncAddr, PDWORD pNewFuncAddr);
LHOOKAPI FARPROC GetDllProcAddr(const char* procName,const TCHAR* DllName);
LHOOKAPI BOOL EnablePrivilege();


//WSARecv函数原型
LHOOKAPI int __stdcall LInlineWSARecv(
	SOCKET s,
	LPWSABUF lpBuffer,
	DWORD dwBufferCount, 
	LPDWORD lpNumberOfBytesRecvd, 
	LPDWORD lpFlages,
	LPWSAOVERLAPPED lpoverlapped, 
	LPWSAOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine
);//自定义函数


int __stdcall LWSARecv(
 
	 SOCKET s,
	 LPWSABUF lpBuffer,
	 DWORD dwBufferCount,
	 LPDWORD lpNumberOfBytesRecvd,
	 LPDWORD lpFlages,
	 LPWSAOVERLAPPED lpoverlapped,
	 LPWSAOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine
 
 );