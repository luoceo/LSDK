#ifndef _LAPP_H__
#define _LAPP_H__
#endif // !_LAPP_H__
#pragma once
#ifndef _WINDOWS_
#include <Windows.h>
#endif // !_WINDOWS_

#include <ShlObj.h>
#pragma comment(lib,"ole32.lib")

#ifndef __LENV_H__
#include "../LEnv/LEnv.h"
#endif // !__LENV_H__


#include <vector>


struct LAppInfo
{
	TCHAR  AppId[128];                 //注册表键(ID)
	TCHAR  DisplayName[64];            //显示名称
	TCHAR  DisplayVersion[64];         //显示版本号
	TCHAR  DisplayIcon[MAX_PATH];      //图标地址
	TCHAR  InstallSource[MAX_PATH];    //
	TCHAR  InstallLocation[MAX_PATH];  //安装目录
	TCHAR  InstallDate[16];            //安装日期
	TCHAR  UninstallString[MAX_PATH];  //卸载指令
	TCHAR  LocalPackage[MAX_PATH];     //本地安装包路径
	TCHAR  Publisher[64];              //发布者
	TCHAR  URLUpdateInfo[MAX_PATH];    //更新地址
	TCHAR  HelpLink[MAX_PATH];         //帮助连接
	TCHAR  Comments[MAX_PATH];         //备注
	DWORD  SystemComponent;            //是否系统组件
	DWORD  EstimatedSize;              //大小
	DWORD  VersionMajor;               //主版本号
	DWORD  VersionMinor;               //副版本号
};

class LApp
{
public:
	LApp();
	~LApp();

public:

	//创建桌面快捷方式
	BOOL CreateDesktopLink(LPCTSTR lpLinkName, LPCTSTR lpLinkPath, LPCTSTR lpDescription, LPCTSTR lpArgments=NULL, int iShow = SW_SHOWNORMAL);

	//删除桌面快捷方式
	void RemovDesctopLink(LPCTSTR lpLinkName);

	//创建系统目录开始菜单
	BOOL CreateSysStartMenu(LPCTSTR lpLinkName, LPCTSTR lpLinkPath, LPCTSTR lpDescription, LPCTSTR lpArgments = NULL, int iShow = SW_SHOWNORMAL);

	//删除系统目录开始菜单
	void RemovSysStartMenu(LPCTSTR lpLinkName);

	//创建用户目录开始菜单
	void CreateUserStartMenu(LPCTSTR lpLinkName, LPCTSTR lpLinkPath, LPCTSTR lpDescription, LPCTSTR lpArgments = NULL, int iShow = SW_SHOWNORMAL);

	//删除用户目录开始菜单
	void RemovUserStartMenu(LPCTSTR lpLinkName);

	//枚举当前系统安装的所有应用
	void EnumCurrentApp(std::vector<LAppInfo> &AppArr,bool b64);

	//注册表安装程序
	BOOL AppInstall(LPCTSTR AppName,LPCTSTR DisplayVersion,LPCTSTR DisplayIcon,LPCTSTR UninstallString, LPCTSTR Publisher);

	//从注册表卸载程序
	void AppUninstall(LPCTSTR AppName);

	//通过注册表判断软件是否已经安装过
	BOOL IsAppInstall(LPCTSTR AppName);

private:

	
	void strV2dwV(LPCTSTR strVersion, DWORD* dwMVersion, DWORD*dwLVersion);

};

