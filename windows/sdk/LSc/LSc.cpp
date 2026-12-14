#include "../StdAfx.h"
#include "LSc.h"


LSc::LSc(void)
{
}


LSc::~LSc(void)
{
}

BOOL LSc::Create( LPCTSTR lpScName,LPCTSTR lpDisplayName,DWORD dwAccess,DWORD dwType,DWORD dwStart,DWORD dwErrorCtr,LPCTSTR lpImagePath,LPCTSTR lpDepend,BOOL bStart )
{

	//打开SCM

	SC_HANDLE schSCManager = :: OpenSCManager(  
		NULL,                    // local computer  
		NULL,                    // ServicesActive database   
		SC_MANAGER_ALL_ACCESS);  // full access rights   

	if (NULL == schSCManager)   return FALSE;
	//
	SC_HANDLE schService = ::CreateService(   
		schSCManager,                   // SCM database   
		lpScName,                       // name of service   
		lpDisplayName,                  // service name to display   
		dwAccess,                       // desired access   
		dwType,                         // service type   
		dwStart,                        // start type   
		dwErrorCtr,                     // error control type   
		lpImagePath,                    // path to service's binary   
		NULL,                           // no load ordering group   
		NULL,                           // no tag identifier   
		lpDepend,                       // no dependencies   
		NULL,                           // LocalSystem account   
		NULL);                          // no password   

	if (schService == NULL)   
	{    
		::CloseServiceHandle(schSCManager);  
		return FALSE;  
	}  
	if(bStart) ::StartService(schService,0,NULL); //自启动
	::CloseServiceHandle(schService);   
	::CloseServiceHandle(schSCManager);  

	return TRUE;


}

#ifdef _UNICODE
#define lsprintf wsprintf
#else
#define lsprintf  sprintf
#endif

void LSc::CreateByReg( LPCTSTR lpScName,LPCTSTR lpDisplayName,DWORD dwType,DWORD dwStart,DWORD dwErrorCtr,LPCTSTR lpImagePath,LPCTSTR lpDepend,LPCTSTR lpDescription )
{
	DWORD dwErroCtrx=dwErrorCtr;
	DWORD dwStartx=dwStart;
	DWORD dwTypex=dwType;
	LEnv Env;
	TCHAR szSubKey[MAX_PATH]={0};
	lsprintf(szSubKey,TEXT("SYSTEM\\CurrentControlSet\\services\\%s\\"),lpScName);
	if(lpDepend!=NULL) Env.RegSet(HKEY_LOCAL_MACHINE,szSubKey,TEXT("DependOnService"),REG_MULTI_SZ,(BYTE*)lpDepend,lstrlen(lpDepend)*sizeof(TCHAR));
	if(lpDescription!=NULL) Env.RegSet(HKEY_LOCAL_MACHINE,szSubKey,TEXT("Description"),REG_SZ,(BYTE*)lpDescription,lstrlen(lpDescription)*sizeof(TCHAR));
	Env.RegSet(HKEY_LOCAL_MACHINE,szSubKey,TEXT("DisplayName"),REG_SZ,(BYTE*)lpDisplayName,lstrlen(lpDisplayName)*sizeof(TCHAR));
	Env.RegSet(HKEY_LOCAL_MACHINE,szSubKey,TEXT("ErroControl"),REG_DWORD,(BYTE*)(&dwErroCtrx),sizeof(DWORD));
	Env.RegSet(HKEY_LOCAL_MACHINE,szSubKey,TEXT("ImagePath"),REG_EXPAND_SZ,(BYTE*)lpImagePath,lstrlen(lpImagePath)*sizeof(TCHAR));
	Env.RegSet(HKEY_LOCAL_MACHINE,szSubKey,TEXT("ObjectName"),REG_SZ,(BYTE*)TEXT("LocalSystem"),lstrlen(TEXT("LocalSystem"))*sizeof(TCHAR));
	Env.RegSet(HKEY_LOCAL_MACHINE,szSubKey,TEXT("Type"),REG_DWORD,(BYTE*)(&dwTypex),sizeof(DWORD));


}

BOOL LSc::Delete( LPCTSTR lpScName )
{
	SC_HANDLE schSCManager = ::OpenSCManager(  NULL,NULL,SC_MANAGER_ALL_ACCESS);   

	if (NULL == schSCManager) return FALSE;  

	SC_HANDLE schService= :: OpenService(schSCManager,lpScName,SERVICE_ALL_ACCESS);

	if(schService==NULL) return FALSE;

	return ::DeleteService(schService);

}

BOOL LSc::Start( LPCTSTR lpScName,DWORD dwArgNum,LPCTSTR* lpStrArgVectors)
{

	SC_HANDLE schSCManager = ::OpenSCManager(  NULL,NULL,SC_MANAGER_ALL_ACCESS);   

	if (NULL == schSCManager) return FALSE;  

	SC_HANDLE schService= :: OpenService(schSCManager,lpScName,SERVICE_ALL_ACCESS);

	if(schService==NULL) return FALSE;

	return ::StartService(schService,dwArgNum,lpStrArgVectors);

}

BOOL LSc::Stop( LPCTSTR lpScName )
{
	SC_HANDLE schSCManager = ::OpenSCManager(  NULL,NULL,SC_MANAGER_ALL_ACCESS);   

	if (NULL == schSCManager) return FALSE;  

	SC_HANDLE schService= :: OpenService(schSCManager,lpScName,SERVICE_ALL_ACCESS);

	if(schService==NULL) return FALSE;
	SERVICE_STATUS scStatus;
	return ::ControlService(schService,SERVICE_CONTROL_STOP,&scStatus);
}
