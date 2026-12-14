#include "stdafx.h"
#include "LHook.h"


LHook::LHook()
{
	this->Init();
}


LHook::~LHook()
{
}

void LHook::Init()
{
	memset(&this->g_ac, 0, sizeof(CRITICAL_SECTION));
	memset(&this->g_cs, 0, sizeof(CRITICAL_SECTION));

	InitializeCriticalSection(&this->g_ac);
	InitializeCriticalSection(&this->g_cs);

}

BOOL LHook::EnablePrivilege()
{
	HANDLE hToken = NULL;

	TOKEN_PRIVILEGES tp;
	tp.PrivilegeCount = 1;
	tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;

	if (OpenProcessToken(GetCurrentProcess(), TOKEN_ALL_ACCESS, &hToken))
	{

		if (LookupPrivilegeValue(NULL, SE_DEBUG_NAME, &tp.Privileges[0].Luid))
		{

			if (AdjustTokenPrivileges(hToken, FALSE, &tp, NULL, NULL, 0))
			{
				CloseHandle(hToken);
				return TRUE;
			}
		}
	}

	if (hToken)
	{
		CloseHandle(hToken);
	}
	return FALSE;
}

BOOL LHook::InjectByThread(DWORD pId, LPCTSTR szDllName)
{
	//1、打开指定进程
	HANDLE hprocess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pId);
	if (hprocess == NULL) return FALSE;

	//2、获取注入线程函数地址
	PTHREAD_START_ROUTINE InjectProc = NULL;
	HMODULE hDll = GetModuleHandle(TEXT("Kernel32"));
	if (hDll == NULL) return FALSE;
	InjectProc = (PTHREAD_START_ROUTINE)GetProcAddress(hDll, "LoadLibraryW");
	if (InjectProc == NULL) return FALSE;

	//3、在指定进程中开辟空间写入要注入的DLL文件名作为远程线程函数参数
	DWORD dwDNSize = sizeof(WCHAR)*(lstrlen(szDllName) + 1);
	LPVOID ParamAddr = VirtualAllocEx(hprocess, NULL, dwDNSize, MEM_COMMIT, PAGE_READWRITE);
	if (ParamAddr == NULL) return FALSE;

	//写入参数
	DWORD dwWriteSize = 0;
	BOOL re = WriteProcessMemory(hprocess, ParamAddr, szDllName, dwDNSize, &dwWriteSize);
	if (!re)
	{
		VirtualFreeEx(hprocess,ParamAddr,dwDNSize, MEM_DECOMMIT);
		return FALSE;
	}

	//4、创建远程线程并注入DLL
	DWORD pThreadId = 0;
	HANDLE hpThread = CreateRemoteThread(hprocess, NULL, 0, InjectProc, ParamAddr, 0, &pThreadId);
	if (hpThread == NULL)
	{
		VirtualFreeEx(hprocess, ParamAddr, dwDNSize, MEM_DECOMMIT);
		return FALSE;
	}

	CloseHandle(hpThread);
	return TRUE;

}

BOOL LHook::SetInlineHook(const TCHAR * szHookDll, const char * lpHookProcName, const TCHAR * pszDll, const char * lpDllProcName)
{
	//1、加载被挂钩DLL并获取被挂钩函数地址保存其相应代码
	HMODULE hHookDll = GetModuleHandle(szHookDll);
	if (hHookDll == NULL) hHookDll = LoadLibrary(szHookDll);
	if (hHookDll == NULL) return FALSE;

	//得到被挂钩函数地址
	LPVOID HookProc = GetProcAddress(hHookDll, lpHookProcName);
	if (HookProc == NULL) return FALSE;

	//2、计算跳转函数在被挂钩进程中的实际地址
	HMODULE hDll = GetModuleHandle(pszDll);
	if (hDll == NULL) hDll = LoadLibrary(pszDll);
	LPVOID DllProc = GetProcAddress(hDll, lpDllProcName);
	if (DllProc == NULL) return FALSE;


	//4、获取跳转函数的相对地址
	BYTE NewCode[5] = { 0 };//
	NewCode[0] = 0xe9;//Call指令
	*(DWORD*)(NewCode + 1) = (DWORD)((LONGLONG)DllProc - (LONGLONG)HookProc - 5);

	//5、替换被挂钩函数入口代码
	//添加安装记录

	LInlineCode OldCode = {0};
	OldCode.procAddr = HookProc;
	BOOL bRet=ReadProcessMemory(GetCurrentProcess(), (LPCVOID)HookProc, OldCode.codeBuf, 5, NULL);
	if (bRet)
	{
		this->AddInlineCode(&OldCode);
		OutputDebugString(TEXT("开始修改inline代码"));
		//替换代码
		EnterCriticalSection(&this->g_cs);
		bRet = this->InlineWrite((LPVOID)HookProc, NewCode, 5);
		LeaveCriticalSection(&this->g_cs);
	}

	return bRet;
}

BOOL LHook::RemoveInlineHook(const TCHAR * szHookDll, const char * lpHookProcName)
{
	HMODULE hHookDll = GetModuleHandle(szHookDll);
	if (hHookDll == NULL) return FALSE;
	//得到被挂钩函数地址
	LPVOID HookProc = GetProcAddress(hHookDll, lpHookProcName);
	if (HookProc == NULL) return FALSE;

	int index = this->GetInlineCode(HookProc);
	if (index == -1) return FALSE;

	//针对堆多线程，挂起当前进程其他所有线程
	EnterCriticalSection(&this->g_cs);
	BOOL bRet = this->InlineWrite(HookProc,this->InlineCodeArr[index].codeBuf,5);
	LeaveCriticalSection(&this->g_cs);
	return bRet;
}

BOOL LHook::SetPeHook(LPCTSTR pNameOfPe, DWORD OldFuncAddr, PDWORD pNewFuncAddr)
{
	if (OldFuncAddr == NULL || pNewFuncAddr == NULL) return FALSE;

	PIMAGE_DATA_DIRECTORY RelocationDDir;
	PIMAGE_BASE_RELOCATION RelocationDir, RelocationEnd;
	ULONG Count;
	ULONG_PTR Address;
	PUSHORT TypeOffset;
	LONGLONG Delta;

	//1、获取模块的基地址

	HMODULE hImageOfPe = GetModuleHandleW(pNameOfPe);
	if (hImageOfPe == NULL) FALSE;

	//2、判断是否正确PE格式
	IMAGE_DOS_HEADER *lpImageOfPeDosHeader = (IMAGE_DOS_HEADER*)hImageOfPe;
	if (lpImageOfPeDosHeader->e_magic != 0x5a4d) return FALSE;

	//3、获取NT头并验证
	IMAGE_NT_HEADERS32 *lpImageOfpeNtHeader = (IMAGE_NT_HEADERS32  *)((unsigned char *)hImageOfPe + lpImageOfPeDosHeader->e_lfanew);

	if (lpImageOfpeNtHeader->FileHeader.Characteristics&IMAGE_FILE_RELOCS_STRIPPED) return FALSE;

	//4、

#define IMAGE_DIRECTORY_ENTRY_BASERELOC 5 
	RelocationDDir = &(lpImageOfpeNtHeader->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC]);
	if ((RelocationDDir->VirtualAddress) == 0 || (RelocationDDir->Size) == 0) return FALSE;
	Delta = (LONGLONG)((BYTE*)hImageOfPe - (lpImageOfpeNtHeader->OptionalHeader.ImageBase));
	RelocationDir = (PIMAGE_BASE_RELOCATION)((BYTE*)hImageOfPe + (RelocationDDir->VirtualAddress));
	RelocationEnd = (PIMAGE_BASE_RELOCATION)((BYTE*)RelocationDir + (RelocationDDir->Size));

#define RVA(m, b) ((PVOID)((BYTE*)(b) + (DWORD)(m)))

	while (RelocationDir < RelocationEnd && (RelocationDir->SizeOfBlock) > 0)
	{
		Count = (RelocationDir->SizeOfBlock - sizeof(IMAGE_BASE_RELOCATION)) / sizeof(USHORT);
		Address = (ULONG_PTR)RVA(RelocationDir->VirtualAddress, hImageOfPe);
		TypeOffset = (WORD*)(RelocationDir + 1);

		SHORT Offset;
		USHORT Type;
		ULONG i = 0;

		for (i = 0; i < Count; i++)
		{
			Offset = (*TypeOffset) & 0xFFF;
			Type = (*TypeOffset) >> 12;

			if (IMAGE_REL_BASED_HIGHLOW == Type)
			{
				PULONG LongPtr = (PULONG)RVA(Offset, Address);
				DWORD dwThisv = *(DWORD*)(*LongPtr);
				DWORD dwfunimp = 0;

				if (dwThisv == OldFuncAddr)
				{
					dwfunimp = (DWORD)pNewFuncAddr;

				}

				if (dwfunimp != 0)
				{
					SetV((BYTE*)(LongPtr), dwfunimp);

					return TRUE;
				}
			}
			TypeOffset++;
		}

		RelocationDir = (PIMAGE_BASE_RELOCATION)TypeOffset;


	}

	return FALSE;
}

FARPROC LHook::GetDllProcAddr(const char * procName, const TCHAR * DllName)
{
	HMODULE hMoudule = GetModuleHandle(DllName);
	if (hMoudule == NULL) hMoudule = LoadLibrary(DllName);
	if (hMoudule)
	{
		return GetProcAddress(hMoudule, procName);
	}

	return NULL;
}

BOOL LHook::InlineWrite(LPVOID pStartAddr, LPCVOID lpBuf, SIZE_T nSiz)
{
	DWORD dwtemp = 0;
	DWORD dwOldProtect;
	DWORD dwWriteSize = 0;
	HANDLE hProcess = GetCurrentProcess();
	BOOL re = 0;
	re = VirtualProtectEx(hProcess, pStartAddr, nSiz, PAGE_READWRITE, &dwOldProtect);

	//修改内存内容
	re = WriteProcessMemory(hProcess, pStartAddr, lpBuf, nSiz, &dwWriteSize);
	VirtualProtectEx(hProcess, pStartAddr, nSiz, dwOldProtect, &dwtemp);//还原内存保护模式

	if (!(re && (dwWriteSize == nSiz))) return FALSE;

	return TRUE;
	
}

void LHook::AddInlineCode(LInlineCode * pCode)
{
	EnterCriticalSection(&this->g_ac);
	int index = InlineCodeArr.size();
	for (size_t i = 0; i<this->InlineCodeArr.size(); i++)
	{
		
		if (InlineCodeArr[i].procAddr == pCode->procAddr)
		{
			LeaveCriticalSection(&this->g_ac);
			return ;
		}
	
	}
	this->InlineCodeArr.push_back(*pCode);
	LeaveCriticalSection(&this->g_ac);

}

int LHook::GetInlineCode(LPVOID procAddr)
{
	
	EnterCriticalSection(&this->g_ac);
	int index = InlineCodeArr.size();
	for (size_t i = 0; i<this->InlineCodeArr.size(); i++)
	{

		if (InlineCodeArr[i].procAddr == procAddr)
		{
			LeaveCriticalSection(&this->g_ac);
			return i;
		}

	}
	LeaveCriticalSection(&this->g_ac);
	return -1;
}

void LHook::SetV(BYTE * lpbuf, DWORD dwnewv)
{
	DWORD dwOldProtect;
	VirtualProtect((void*)lpbuf, sizeof(DWORD), PAGE_EXECUTE_READWRITE, &dwOldProtect);
	*(DWORD*)(lpbuf) = dwnewv;
}
