//进程系统
#pragma once

#ifndef __LPROCESS_H__
#define __LPROCESS_H__
#endif

#ifndef _WINDOWS_
#include <Windows.h>
#endif
#include <TlHelp32.h>
#include <Psapi.h>
#pragma comment(lib,"Kernel32.lib")
#pragma comment(lib,"Psapi.lib")
#pragma comment(lib,"Shell32.lib")
#include <Wtsapi32.h>  
#pragma comment(lib, "wtsapi32.lib")  
#include <Userenv.h>  
#pragma comment(lib,"userenv.lib") 

#ifndef __LENV_H__
#include "../LEnv/LEnv.h"
#endif // !__LENV_H__




class LProcess
{
public:
	LProcess(void);
	~LProcess(void);

public:

	DWORD GetActiveSessionId();  //获取当前活动会话ID

	//验证进程令牌是否受限制,默认当前进程
	BOOL IsFullToken(HANDLE hProcess=NULL);

	//验证进程是否在管理员权限下运行,默认当前进程
	BOOL IsAdminToken(HANDLE hProcess=NULL);

	BOOL IsProcRunAsAdmin();//判断当前进程是否以管理员身份运行

	BOOL EnablePrivilege(HANDLE hProcess=NULL,LPCTSTR lpName=SE_DEBUG_NAME); // 提升指定进程特权级，默认当前进程

	HANDLE GetUserToken();   //获取当前活动用户令牌

	BOOL RunUserProcess(LPCTSTR lpExeName,LPCTSTR lpCmdLine,DWORD dwFlage,PROCESS_INFORMATION*pProcInfo);   //创建用户会话下的进程

	BOOL ShellExeAsAdmin(LPCTSTR lpExeName,LPCTSTR lpCmdLine,int nShow=SW_SHOWNORMAL);    //通过管理员身份运行一个程序

	//创建控制台进程
	BOOL CreateCuiProcess(IN LPCTSTR lpszApplicationName,IN LPTSTR lpszCommandLine, OUT LPPROCESS_INFORMATION lpProcessInformation,IN BOOL bCursorType=TRUE,IN BOOL bNewCW=TRUE,IN BOOL bDebuged=FALSE,IN  BOOL bSuspended=FALSE);

	//创建Ui进程
	BOOL CreateGuiProcess(IN LPCTSTR lpszApplicationName,IN LPTSTR lpszCommandLine, OUT LPPROCESS_INFORMATION lpProcessInformation,IN BOOL bCursorType=TRUE,IN BOOL bDebuged=FALSE,IN  BOOL bSuspended=FALSE);



	//打开默认浏览器

	BOOL RunDefExplore( LPCTSTR params);

	//@func:杀死一个指定进程
	//@params: 指定进程的PID
	//@return: 成功返回TRUE，失败返回FALSE
	//@remarks:PID为0时代表退出当前进程
	BOOL KillProc(DWORD dwPid);

	//@func:获取当前进程的命令行参数字符串并解析成数组
	//@params: 一个接收数组元素个数的缓冲区
	//@return: 成功则返回指向一个包含有进程命令行是最棒的缓冲区指针，失败返回NULL，
	PWSTR* GetProcCmdLine(OUT int* pNumArgs);

	//@func:获取并解析当前进程的环境变量
	//@params: 一个接收数组元素个数的缓冲区
	//@return: 成功则返回指向一个包含有进程完整环境变量字符串指针数组的缓冲区指针，失败返回NULL
	PTSTR GetProcEnv();

	//@func:获取当前进程指定环境变量的值
	//@params: 预期的变量名称、接收变量值的缓冲区、缓冲区的长度
	//@return: 成功返回变量值的字符数，失败返回0
	//@remarks:可以给cchValue参数传0，此时返回变量值的实际字符数量
	DWORD GetProcEnvValue(PCTSTR pszName,PTSTR pszValue,DWORD cchValue);

	//@func: 扩展（或替换）一个环境变量的值
	//@params: 包含可替换环境变量字符串的一个字符串地址、用于接收扩展字符串的一个缓冲区地址、缓冲区的最大大小
	//@return: 成功，返回保存扩展字符串的缓冲区所需的字符数，失败返回0
	//@remarks:可以给cchValue参数传0，此时返回变量值的实际字符数量，如果提供的缓存区长度小于需要的值，可替换变量就不会扩展，而是被替换为空字符串
	DWORD ExpandProcEnvValue(PCTSTR pszSrc,PTSTR pszDst,DWORD chSize);


	//@func:添加或修改进程的一个环境变量值
	//@params: 预设置的环境变量名、预设置的环境变量值
	//@return: 成功返回TRUE，失败返回FALSE
	//@remarks:如果预设置的环境变量名不存在，则会自动创建这个环境变量，如果lpValue传NULL表示清除一个现成值
	BOOL SetProcEnvValue(LPCTSTR lpName,LPCTSTR lpValue);

	//@func:获取进程当前的驱动器和目录
	//@params: 保存目录字符串的缓冲区地址、缓冲区的最大长度
	//@return: 成功，返回保存目录符串的缓冲区所需的字符数（包括'\0'），失败返回0
	//@remarks:可以给cchCurDir参数传0，此时返回变量值的实际字符数量
	DWORD GetProcCurrentDir(PTSTR pszCurDir,DWORD cchCurDir);

	//@func:设置进程当前的驱动器和目录
	//@params: 待设置的目录字符串
	//@return: 成功返回TRUE，失败返回FALSE
	//@remarks:
	BOOL SetProcCurrentDir(PCTSTR pszCurDir);

	//@func:获取一个进程的可执行文件名
	//@params: 指定进程的PID、存放文件名的缓冲区、缓冲区长度
	//@return: 成功返回文件名长度，失败返回0
	//@remarks:PID为0时代表退出当前进程
	DWORD GetProcFileName(DWORD dwPid,PTSTR pszBuffer,DWORD&dwBytes);


};

/******************************************************************

    nShow 与 ShellExecute 的该参数一致：

	SW_HIDE 隐藏窗口，活动状态给令一个窗口
	SW_MINIMIZE 最小化窗口，活动状态给令一个窗口
	SW_RESTORE 用原来的大小和位置显示一个窗口，同时令其进入活动状态
	SW_SHOW 用当前的大小和位置显示一个窗口，同时令其进入活动状态
	SW_SHOWMAXIMIZED 最大化窗口，并将其激活
	SW_SHOWMINIMIZED 最小化窗口，并将其激活
	SW_SHOWMINNOACTIVE 最小化一个窗口，同时不改变活动窗口
	SW_SHOWNA 用当前的大小和位置显示一个窗口，不改变活动窗口
	SW_SHOWNOACTIVATE 用最近的大小和位置显示一个窗口，同时不改变活动窗口
	SW_SHOWNORMAL 与SW_RESTORE相同

	*/