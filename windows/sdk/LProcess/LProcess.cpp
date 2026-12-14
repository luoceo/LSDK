#include "StdAfx.h"
#include "LProcess.h"


LProcess::LProcess(void)
{
}


LProcess::~LProcess(void)
{
}


DWORD LProcess::GetActiveSessionId()
{
	DWORD dwSessionId = 0;  
	PWTS_SESSION_INFO pSessionInfo = NULL;  
	DWORD dwCount = 0;  

	WTSEnumerateSessions(WTS_CURRENT_SERVER_HANDLE, 0, 1, &pSessionInfo, &dwCount);  

	for(DWORD i = 0; i < dwCount; i++)  
	{  
		WTS_SESSION_INFO si = pSessionInfo[i];  
		if(WTSActive == si.State)  
		{  
			dwSessionId = si.SessionId;  
			break;  
		}  
	}  

	WTSFreeMemory(pSessionInfo);  
	return dwSessionId;  
}


BOOL LProcess::IsFullToken( HANDLE hProcess )
{

	HANDLE hToken = NULL;
	DWORD dwSize;
	TOKEN_ELEVATION_TYPE elevationType;
	if(hProcess==NULL) hProcess=GetCurrentProcess();
	if(!OpenProcessToken(hProcess,TOKEN_QUERY,&hToken)) return  FALSE;
	if(!GetTokenInformation(hToken,TokenElevationType,&elevationType,sizeof(TOKEN_ELEVATION_TYPE),&dwSize)) return FALSE;
	CloseHandle(hToken);
	if(elevationType==TokenElevationTypeLimited) return FALSE;
	return TRUE;

}

BOOL LProcess::IsAdminToken( HANDLE hProcess/*=NULL*/ )
{

	HANDLE hToken = NULL;
	DWORD dwSize;
	TOKEN_ELEVATION elevation;
	TOKEN_ELEVATION_TYPE elevationType;
	BOOL bIsMember=FALSE;
	if(hProcess==NULL) hProcess=GetCurrentProcess();
	if(!OpenProcessToken(hProcess,TOKEN_QUERY,&hToken)) return  FALSE;

	if(GetTokenInformation(hToken,TokenElevationType,&elevationType,sizeof(TOKEN_ELEVATION_TYPE),&dwSize))
	{
		if(elevationType==TokenElevationTypeLimited)
		{

			BYTE adminSID[SECURITY_MAX_SID_SIZE];
			dwSize=sizeof(adminSID);
			if(CreateWellKnownSid(WinBuiltinAdministratorsSid,NULL,&adminSID,&dwSize))
			{
				HANDLE hUnFilterToken=NULL;

				if(GetTokenInformation(hToken,TokenLinkedToken,(VOID*)&hUnFilterToken,sizeof(HANDLE),&dwSize))
				{
					CheckTokenMembership(hUnFilterToken,&adminSID,&bIsMember);
					CloseHandle(hUnFilterToken);
				}

			}

		}else{

			if(GetTokenInformation(hToken,TokenElevation,&elevation,sizeof(TOKEN_ELEVATION),&dwSize))
			{
				if(elevation.TokenIsElevated) bIsMember=TRUE;
			}

		}
	}

	CloseHandle(hToken);

	return bIsMember;
}

BOOL LProcess::IsProcRunAsAdmin()
{

	SID_IDENTIFIER_AUTHORITY NtAuthority = SECURITY_NT_AUTHORITY;
	PSID AdministratorsGroup; 
	BOOL bIsMember = AllocateAndInitializeSid(
		&NtAuthority,
		2,
		SECURITY_BUILTIN_DOMAIN_RID,
		DOMAIN_ALIAS_RID_ADMINS,
		0, 0, 0, 0, 0, 0,
		&AdministratorsGroup); 

	if(!bIsMember) return FALSE;

	if(!CheckTokenMembership(NULL,AdministratorsGroup,&bIsMember)) bIsMember=FALSE;
	FreeSid(AdministratorsGroup); 

	return bIsMember;


}

BOOL LProcess::EnablePrivilege( HANDLE hProcess/*=NULL*/,LPCTSTR lpName/*=SE_DEBUG_NAME*/ )
{
	BOOL bRet=FALSE;
	HANDLE hToken=NULL;
	TOKEN_PRIVILEGES tp;
	tp.PrivilegeCount=1;
	tp.Privileges[0].Attributes=SE_PRIVILEGE_ENABLED;

	if(hProcess==NULL) hProcess=GetCurrentProcess();

	if(!OpenProcessToken(hProcess,TOKEN_ALL_ACCESS,&hToken)) return FALSE;

	if(LookupPrivilegeValue(NULL,lpName,&tp.Privileges[0].Luid))
	{
		bRet=AdjustTokenPrivileges(hToken,FALSE,&tp,NULL,NULL,0);

	}
	CloseHandle(hToken);

	return bRet;

}

HANDLE LProcess::GetUserToken()
{

	HANDLE hToken=NULL;
	HANDLE hUserToken=NULL;
	DWORD dwSid=this->GetActiveSessionId();

	if(!WTSQueryUserToken(dwSid,&hToken)) 
	{
		DWORD dwPid=0;
		PROCESSENTRY32 ProcEntry={0};
		HANDLE hSnap=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
		if(hSnap==INVALID_HANDLE_VALUE) return NULL;
		ProcEntry.dwSize=sizeof(PROCESSENTRY32);
		DWORD exeSessionId = 0; 
		if(Process32First(hSnap,&ProcEntry))
		{

			do  
			{  
				if (lstrcmpi(ProcEntry.szExeFile, TEXT("explorer.exe")) == 0)  
				{  
					exeSessionId = 0; 
					if (ProcessIdToSessionId(ProcEntry.th32ProcessID, &exeSessionId) && exeSessionId == dwSid)  
					{  
						dwPid = ProcEntry.th32ProcessID;  
						break;  
					}  
				}  

			} while (Process32Next(hSnap, &ProcEntry));  

		}

		if(dwPid==0) return NULL;

		HANDLE hProcess = ::OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, dwPid);  
		if (hProcess == NULL) return NULL; 
		if(!::OpenProcessToken(hProcess, TOKEN_ALL_ACCESS_P,&hToken)) 
		{
			CloseHandle(hProcess);  
			return NULL;  
		}

	}
	TOKEN_LINKED_TOKEN admin;  
	DWORD dwRet=0;
	BOOL bRet = GetTokenInformation(hToken, TokenLinkedToken, &admin, sizeof(TOKEN_LINKED_TOKEN), &dwRet);  

	if (!bRet) // vista 以前版本不支持TokenLinkedToken  
	{   
        this->EnablePrivilege();
		DuplicateTokenEx(hToken,MAXIMUM_ALLOWED,NULL,SecurityIdentification,TokenPrimary,&hUserToken);   //复制访问令牌
	}  
	else  
	{  
		hUserToken = admin.LinkedToken;  

	}  


	return hUserToken;

}

#ifdef _UNICODE
#define tsprintf  wsprintf
#else
#define tsprintf  sprintf
#endif

BOOL LProcess::RunUserProcess( LPCTSTR lpExeName,LPCTSTR lpCmdLine,DWORD dwFlage,PROCESS_INFORMATION*pProcInfo )
{

	HANDLE hUserToken=this->GetUserToken();

	if(hUserToken==NULL) return FALSE;

	LPVOID pEvn=NULL;
	DWORD dwCreateFlags=dwFlage;
	STARTUPINFO si;

	//继承环境块
	if(CreateEnvironmentBlock(&pEvn,hUserToken,TRUE))  
	{  
		dwCreateFlags|=CREATE_UNICODE_ENVIRONMENT;  
	}  

	ZeroMemory(&si,sizeof(si));
	ZeroMemory(pProcInfo,sizeof(PROCESS_INFORMATION));
	si.cb = sizeof(si);  
	si.dwFlags = STARTF_USESHOWWINDOW;  
	si.wShowWindow = SW_SHOWNORMAL; 

	TCHAR cmd[MAX_PATH]={0};

	tsprintf(cmd,TEXT("%s %s"),lpExeName,lpCmdLine);

	return CreateProcessAsUser(hUserToken,lpExeName,cmd,NULL,NULL,FALSE,dwCreateFlags,pEvn,NULL,&si,pProcInfo);

}

BOOL LProcess::ShellExeAsAdmin( LPCTSTR lpExeName,LPCTSTR lpCmdLine, int nShow)
{
	SHELLEXECUTEINFO sei={sizeof(SHELLEXECUTEINFO)};

	//要求以管理员权限运行
	sei.lpVerb=TEXT("runas");
	sei.hwnd=NULL;
	sei.lpVerb=_T("open");
	sei.nShow=nShow;
	sei.fMask=SEE_MASK_NOCLOSEPROCESS;
	sei.lpParameters=lpCmdLine;
	//自启动
	sei.lpFile=lpExeName;

	if(!ShellExecuteEx(&sei))
	{

		DWORD dwStatus=GetLastError(); 

		if(dwStatus==ERROR_CANCELLED)
		{
			//log:用户点击取消
			return FALSE;

		}else if(dwStatus==ERROR_FILE_NOT_FOUND)
		{
			//log:可执行文件错误
			return FALSE;

		}


	}
	return TRUE;
}


BOOL LProcess::CreateCuiProcess( IN LPCTSTR lpszApplicationName,IN LPTSTR lpszCommandLine, OUT LPPROCESS_INFORMATION lpProcessInformation,IN BOOL bCursorType/*=TRUE*/,IN BOOL bNewCW/*=TRUE*/,IN BOOL bDebuged/*=FALSE*/,IN BOOL bSuspended/*=FALSE*/ )
{
	DWORD fdwCreateFlages=CREATE_DEFAULT_ERROR_MODE;

	STARTUPINFO si={sizeof(STARTUPINFO)};

	//
	if(bDebuged)
	{
		fdwCreateFlages|=DEBUG_ONLY_THIS_PROCESS;//调试直接子进程
	}
	if(bSuspended)
	{
		fdwCreateFlages|=CREATE_SUSPENDED;//挂起主线程
	}
	if(!bDebuged)
	{
		if(bNewCW)
		{
			fdwCreateFlages|=CREATE_NEW_CONSOLE;//创建新的控制台窗口
			si.dwX=100;
			si.dwY=100;
			si.dwXSize=600;
			si.dwYSize=400;
		}else{

			fdwCreateFlages|=CREATE_NO_WINDOW; //不创建任何控制台窗口

		}
	}


	if(bCursorType)
	{
		si.dwFlags=STARTF_FORCEOFFFEEDBACK;
	}

	TCHAR cmd[MAX_PATH]={0};

	tsprintf(cmd,TEXT("%s %s"),lpszApplicationName,lpszCommandLine);

	if(CreateProcess(lpszApplicationName,cmd,NULL,NULL,TRUE,fdwCreateFlages,NULL,NULL,&si,lpProcessInformation))//创建进程
	{
		return TRUE;
	}

	return FALSE;
}

BOOL LProcess::CreateGuiProcess( IN LPCTSTR lpszApplicationName,IN LPTSTR lpszCommandLine, OUT LPPROCESS_INFORMATION lpProcessInformation,IN BOOL bCursorType/*=TRUE*/,IN BOOL bDebuged/*=FALSE*/,IN BOOL bSuspended/*=FALSE*/ )
{


	DWORD fdwCreateFlages=CREATE_NO_WINDOW;

	STARTUPINFO si={sizeof(STARTUPINFO)};

	//
	if(bDebuged)
	{
		fdwCreateFlages|=DEBUG_ONLY_THIS_PROCESS;//调试直接子进程
	}
	if(bSuspended)
	{
		fdwCreateFlages|=CREATE_SUSPENDED;//挂起主线程
	}

	if(bCursorType)
	{
		si.dwFlags=STARTF_FORCEOFFFEEDBACK;
	}

	TCHAR cmd[MAX_PATH]={0};

	tsprintf(cmd,TEXT("%s %s"),lpszApplicationName,lpszCommandLine);

	if(CreateProcess(lpszApplicationName,cmd,NULL,NULL,TRUE,fdwCreateFlages,NULL,NULL,&si,lpProcessInformation))//创建进程
	{

		return TRUE;
	}

	return FALSE;
}

BOOL LProcess::RunDefExplore(LPCTSTR params)
{
	BOOL bRet = FALSE;
	LEnv Env;
	
	LRegValue * RegValue = Env.RegRead(HKEY_CLASSES_ROOT, TEXT("http\\shell\\open\\command"), TEXT(""));

	if (RegValue == NULL)
	{
	  return	this->ShellExeAsAdmin(TEXT("C:\\Program Files (x86)\\Internet Explorer\\iexplore.exe"), params);
	}
	else
	{
		TCHAR* broswer = (TCHAR*)RegValue->Temp;
		broswer += 1;
		if (broswer != NULL)
		{
			TCHAR *p = broswer;
			while (*p)
			{
				if (*p == TEXT('"')) { *p = 0; break; }
				p++;
			}
		}

		bRet= this->ShellExeAsAdmin(broswer, params);
		Env.FreeRegValue(RegValue);
	}

	return bRet;
}

BOOL LProcess::KillProc( DWORD dwPid )
{
	if(dwPid==0)
	{
		ExitProcess(0);
		return TRUE;
	}

	HANDLE hProc=OpenProcess(KEY_ALL_ACCESS,FALSE,dwPid);

	if(hProc==NULL)
	{
		return FALSE;
	}

	if(TerminateProcess(hProc,0))
	{
		return TRUE;
	}

	return FALSE;
}

PWSTR* LProcess::GetProcCmdLine( OUT int* pNumArgs )
{
	return CommandLineToArgvW(GetCommandLineW(),pNumArgs);
}

//环境变量是以NULL分割的一串字符串
PTSTR LProcess::GetProcEnv()
{
	return GetEnvironmentStrings();

}

DWORD LProcess::GetProcEnvValue( PCTSTR pszName,PTSTR pszValue,DWORD cchValue )
{
	return GetEnvironmentVariable(pszName,pszValue,cchValue);
}

DWORD LProcess::ExpandProcEnvValue( PCTSTR pszSrc,PTSTR pszDst,DWORD chSize )
{
	return ExpandEnvironmentStrings(pszSrc,pszDst,chSize);
}

BOOL LProcess::SetProcEnvValue( LPCTSTR lpName,LPCTSTR lpValue )
{
	return SetEnvironmentVariable(lpName,lpValue);
}

DWORD LProcess::GetProcCurrentDir( PTSTR pszCurDir,DWORD cchCurDir )
{
	return GetCurrentDirectory(cchCurDir,pszCurDir);
}

BOOL LProcess::SetProcCurrentDir( PCTSTR pszCurDir )
{
	//SetEnvironmentVariable();
	return SetCurrentDirectory(pszCurDir);
}

DWORD LProcess::GetProcFileName( DWORD dwPid,PTSTR pszBuffer,DWORD&dwBytes )
{
	return 0;

}

