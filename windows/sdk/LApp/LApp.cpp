#include "LApp.h"


LApp::LApp()
{
}


LApp::~LApp()
{
}
#ifdef _UNICODE
#define tsprintf  wsprintf
#else
#define tsprintf  sprintf
#endif

BOOL LApp::CreateDesktopLink(LPCTSTR lpLinkName, LPCTSTR lpLinkPath, LPCTSTR lpDescription, LPCTSTR lpArgments, int iShow)
{

	if (lpLinkPath == NULL) return FALSE;
	if (lpLinkName == NULL) return FALSE;

	BOOL bRet = FALSE;
	CoInitialize(NULL);
	HRESULT hr;
	IShellLink* pLink;    //IShellLink对象指针  
	IPersistFile* ppf;      //IPersisFil对象指针  

	//创建IShellLink对象  
	hr = CoCreateInstance(CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER, IID_IShellLink, (void**)&pLink);
	if (FAILED(hr)) { CoUninitialize(); return FALSE; }

	//从IShellLink对象中获取IPersistFile接口  
	hr = pLink->QueryInterface(IID_IPersistFile, (void**)&ppf);
	if (FAILED(hr)) { pLink->Release(); CoUninitialize(); return FALSE; }

	TCHAR szBuffer[MAX_PATH] = { 0 };
	LPITEMIDLIST pIdl = NULL;
	pLink->SetPath(lpLinkPath);
	if (lpArgments) pLink->SetArguments(lpArgments);
	pLink->SetShowCmd(iShow);
	if (lpDescription != NULL) pLink->SetDescription(lpDescription);

	TCHAR Namebuf[MAX_PATH] = { 0 };
	DWORD dwNameLen = lstrlen(lpLinkName);
	memcpy(Namebuf, lpLinkName, dwNameLen * sizeof(TCHAR));
	DWORD i = 0;
	while (i < dwNameLen)
	{
		if (lstrcmpi(&Namebuf[i], TEXT(".lnk")) == 0)
		{
			Namebuf[i] = 0;
			break;
		}

		i++;
	}
	// 创建桌面快捷方式
	if (SHGetSpecialFolderLocation(NULL, CSIDL_DESKTOP, &pIdl) == S_OK)
	{
		if (SHGetPathFromIDList(pIdl, szBuffer))
		{
			tsprintf(szBuffer, TEXT("%s\\%s.lnk"), szBuffer, Namebuf);
			CoTaskMemFree(pIdl);
			bRet = SUCCEEDED(ppf->Save(szBuffer, TRUE));
		}
	}
	ppf->Release();
	pLink->Release();
	CoUninitialize(); //释放com接口
	return bRet;
}

void LApp::RemovDesctopLink(LPCTSTR lpLinkName)
{
	TCHAR szBuffer[MAX_PATH] = { 0 };
	LPITEMIDLIST pIdl = NULL;

	TCHAR Namebuf[MAX_PATH] = { 0 };
	DWORD dwNameLen = lstrlen(lpLinkName);
	memcpy(Namebuf, lpLinkName, dwNameLen * sizeof(TCHAR));
	DWORD i = 0;
	while (i < dwNameLen)
	{
		if (lstrcmpi(&Namebuf[i], TEXT(".lnk")) == 0)
		{
			Namebuf[i] = 0;
			break;
		}

		i++;
	}

	// 创建桌面快捷方式
	if (SHGetSpecialFolderLocation(NULL, CSIDL_DESKTOP, &pIdl) == S_OK)
	{
		if (SHGetPathFromIDList(pIdl, szBuffer))
		{
			CoTaskMemFree(pIdl);
			tsprintf(szBuffer, TEXT("%s\\%s.lnk"), szBuffer, Namebuf);
			DeleteFile(szBuffer);
		}
	}
}

BOOL LApp::CreateSysStartMenu(LPCTSTR lpLinkName, LPCTSTR lpLinkPath, LPCTSTR lpDescription, LPCTSTR lpArgments, int iShow)
{
	if (lpLinkPath == NULL) return FALSE;
	if (lpLinkName == NULL) return FALSE;
	CoInitialize(NULL);
	HRESULT hr;
	IShellLink* pLink;    //IShellLink对象指针  
	IPersistFile* ppf;      //IPersisFil对象指针  

	BOOL bRet = FALSE;
	hr = CoCreateInstance(CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER, IID_IShellLink, (void**)&pLink);
	if (FAILED(hr)) { CoUninitialize(); return FALSE; }

	//从IShellLink对象中获取IPersistFile接口  
	hr = pLink->QueryInterface(IID_IPersistFile, (void**)&ppf);
	if (FAILED(hr)) { pLink->Release(); CoUninitialize(); return FALSE; }

	TCHAR szBuffer[MAX_PATH] = { 0 };
	LPITEMIDLIST pIdl = NULL;

	pLink->SetPath(lpLinkPath);
	if (lpArgments) pLink->SetArguments(lpArgments);
	pLink->SetShowCmd(iShow);
	if (lpDescription != NULL) pLink->SetDescription(lpDescription);

	TCHAR Namebuf[MAX_PATH] = { 0 };
	DWORD dwNameLen = lstrlen(lpLinkName);
	memcpy(Namebuf, lpLinkName, dwNameLen * sizeof(TCHAR));
	DWORD i = 0;
	tsprintf(szBuffer, TEXT("%s"), TEXT("C:\\ProgramData\\Microsoft\\Windows\\Start Menu\\Programs"));
	TCHAR* p = Namebuf;
	while (i < dwNameLen)
	{

		if (Namebuf[i] == TEXT('\\'))
		{
			Namebuf[i] = 0;
			tsprintf(&szBuffer[lstrlen(szBuffer)], TEXT("\\%s"), p);
			CreateDirectory(szBuffer, NULL);
			p = &Namebuf[i + 1];
		}

		if (lstrcmpi(&Namebuf[i], TEXT(".lnk")) == 0)
		{
			Namebuf[i] = 0;
			break;
		}

		i++;
	}

	tsprintf(&szBuffer[lstrlen(szBuffer)], TEXT("\\%s.lnk"), p);
	bRet = SUCCEEDED(ppf->Save(szBuffer, TRUE));
	ppf->Release();
	pLink->Release();
	CoUninitialize(); //释放com接口
	return bRet;
}

void LApp::RemovSysStartMenu(LPCTSTR lpLinkName)
{
	TCHAR szBuffer[MAX_PATH] = { 0 };
	LPITEMIDLIST pIdl = NULL;

	TCHAR Namebuf[MAX_PATH] = { 0 };
	DWORD dwNameLen = lstrlen(lpLinkName);
	memcpy(Namebuf, lpLinkName, dwNameLen * sizeof(TCHAR));
	DWORD i = 0;
	while (i < dwNameLen)
	{
		if (lstrcmpi(&Namebuf[i], TEXT(".lnk")) == 0)
		{
			Namebuf[i] = 0;
			break;
		}

		i++;
	}
	memset(szBuffer, 0, MAX_PATH);
	tsprintf(szBuffer, TEXT("%s\\%s.lnk"), TEXT("C:\\ProgramData\\Microsoft\\Windows\\Start Menu\\Programs"), Namebuf);
	DeleteFile(szBuffer);
	//ShellExecute(NULL, TEXT("startunpin"), szBuffer, NULL, NULL, 0);//取消开始菜单固定

}

void LApp::CreateUserStartMenu(LPCTSTR lpLinkName, LPCTSTR lpLinkPath, LPCTSTR lpDescription, LPCTSTR lpArgments, int iShow)
{
	if (lpLinkPath == NULL) return;
	if (lpLinkName == NULL) return;
	CoInitialize(NULL);
	HRESULT hr;
	IShellLink* pLink;    //IShellLink对象指针  
	IPersistFile* ppf;      //IPersisFil对象指针  

	BOOL bRet = FALSE;
	hr = CoCreateInstance(CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER, IID_IShellLink, (void**)&pLink);
	if (FAILED(hr)) { CoUninitialize(); return; }

	//从IShellLink对象中获取IPersistFile接口  
	hr = pLink->QueryInterface(IID_IPersistFile, (void**)&ppf);
	if (FAILED(hr)) { pLink->Release(); CoUninitialize(); return; }

	TCHAR szBuffer[MAX_PATH] = { 0 };
	TCHAR Temp[MAX_PATH] = { 0 };
	LPITEMIDLIST pIdl = NULL;

	pLink->SetPath(lpLinkPath);
	if (lpArgments) pLink->SetArguments(lpArgments);
	pLink->SetShowCmd(iShow);
	if (lpDescription != NULL) pLink->SetDescription(lpDescription);

	TCHAR Namebuf[MAX_PATH] = { 0 };
	DWORD dwNameLen = lstrlen(lpLinkName);
	memcpy(Namebuf, lpLinkName, dwNameLen * sizeof(TCHAR));
	DWORD i = 0;

	while (i < dwNameLen)
	{
		if (lstrcmpi(&Namebuf[i], TEXT(".lnk")) == 0)
		{
			Namebuf[i] = 0;
			break;
		}
		i++;
	}

	if (SHGetSpecialFolderLocation(NULL, CSIDL_PROGRAMS, &pIdl) == S_OK)
	{
		memset(szBuffer, 0, MAX_PATH);
		if (SHGetPathFromIDList(pIdl, szBuffer))
		{
			CoTaskMemFree(pIdl);
			tsprintf(szBuffer, TEXT("%s\\%s.lnk"), szBuffer, Namebuf);
			hr = ppf->Save(szBuffer, TRUE);
		}
	}


	//
	if (SHGetSpecialFolderLocation(NULL, CSIDL_APPDATA, &pIdl) == S_OK)
	{
		memset(szBuffer, 0, MAX_PATH);
		if (SHGetPathFromIDList(pIdl, Temp))
		{
			CoTaskMemFree(pIdl);
			tsprintf(szBuffer, TEXT("%s\\%s\\%s.lnk"), Temp, TEXT("Microsoft\\Internet Explorer\\Quick Launch"), Namebuf);
			hr = ppf->Save(szBuffer, TRUE);
			//memset(szBuffer, 0, MAX_PATH);
			//tsprintf(szBuffer, TEXT("%s\\%s\\%s.lnk"), Temp, TEXT("Microsoft\\Internet Explorer\\Quick Launch\\User Pinned\\TaskBar"), Namebuf);
			//if(SUCCEEDED(ppf->Save(szBuffer, TRUE))) 
			ShellExecute(NULL, TEXT("TaskbarPin"), szBuffer, NULL, NULL, SW_SHOW); // 锁定程序到任务栏

			//memset(szBuffer, 0, MAX_PATH);
			//tsprintf(szBuffer, TEXT("%s\\%s\\%s.lnk"), Temp, TEXT("Microsoft\\Internet Explorer\\Quick Launch\\User Pinned\\StartMenu"), Namebuf);
			//if (SUCCEEDED(ppf->Save(szBuffer, TRUE))) 
			ShellExecute(NULL, TEXT("StartPin"), szBuffer, NULL, NULL, SW_SHOW); // 锁定程序到开始菜单

		}
	}
	ppf->Release();
	pLink->Release();
	CoUninitialize(); //释放com接口
}

void LApp::RemovUserStartMenu(LPCTSTR lpLinkName)
{
	TCHAR szBuffer[MAX_PATH] = { 0 };
	TCHAR Temp[MAX_PATH] = { 0 };
	LPITEMIDLIST pIdl = NULL;
	TCHAR Namebuf[MAX_PATH] = { 0 };
	DWORD dwNameLen = lstrlen(lpLinkName);
	memcpy(Namebuf, lpLinkName, dwNameLen * sizeof(TCHAR));
	DWORD i = 0;
	while (i < dwNameLen)
	{
		if (lstrcmpi(&Namebuf[i], TEXT(".lnk")) == 0)
		{
			Namebuf[i] = 0;
			break;
		}

		i++;
	}

	if (SHGetSpecialFolderLocation(NULL, CSIDL_PROGRAMS, &pIdl) == S_OK)
	{
		memset(szBuffer, 0, MAX_PATH);
		if (SHGetPathFromIDList(pIdl, szBuffer))
		{
			CoTaskMemFree(pIdl);
			tsprintf(szBuffer, TEXT("%s\\%s.lnk"), szBuffer, Namebuf);
			DeleteFile(szBuffer);
		}
	}


	//
	if (SHGetSpecialFolderLocation(NULL, CSIDL_APPDATA, &pIdl) == S_OK)
	{
		memset(szBuffer, 0, MAX_PATH);
		if (SHGetPathFromIDList(pIdl, Temp))
		{
			CoTaskMemFree(pIdl);
			tsprintf(szBuffer, TEXT("%s\\%s\\%s.lnk"), Temp, TEXT("Microsoft\\Internet Explorer\\Quick Launch"), Namebuf);
			ShellExecute(NULL, TEXT("taskbarunpin"), szBuffer, NULL, NULL, 0);//取消任务栏固定
			ShellExecute(NULL, TEXT("startunpin"), szBuffer, NULL, NULL, 0);//取消开始菜单固定
			DeleteFile(szBuffer);

			/*
			memset(szBuffer, 0, MAX_PATH);
			tsprintf(szBuffer, TEXT("%s\\%s\\%s.lnk"), Temp, TEXT("Microsoft\\Internet Explorer\\Quick Launch\\User Pinned\\TaskBar"), Namebuf);
			DeleteFile(szBuffer);

			memset(szBuffer, 0, MAX_PATH);
			tsprintf(szBuffer, TEXT("%s\\%s\\%s.lnk"), Temp, TEXT("Microsoft\\Internet Explorer\\Quick Launch\\User Pinned\\StartMenu"), Namebuf);
			DeleteFile(szBuffer);
			*/


		}
	}

}

void LApp::EnumCurrentApp(std::vector<LAppInfo>& AppArr, bool b64)
{
	AppArr.clear();
	LPCTSTR lpSubKey = TEXT("SOFTWARE\\Wow6432Node\\Microsoft\\Windows\\CurrentVersion\\Uninstall");
	if (b64) lpSubKey = TEXT("SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall");
	DWORD index = 0;
	LAppInfo AppInfo;
	DWORD dwSize;
	DWORD dwType;
	LSTATUS lRet = 0;
	HKEY hKey;
	HKEY hSubKey;
	FILETIME ftWrite;
	TCHAR Temp[MAX_PATH];
	lRet = ::RegOpenKeyEx(HKEY_LOCAL_MACHINE, lpSubKey, 0, KEY_READ, &hKey);
	if (lRet == ERROR_SUCCESS)
	{
		while (lRet == ERROR_SUCCESS)
		{
			memset(&AppInfo, 0, sizeof(LAppInfo));
			dwSize = 128;
			lRet = ::RegEnumKeyEx(hKey, index, AppInfo.AppId, &dwSize, NULL, NULL, NULL, &ftWrite);
			if (lRet == ERROR_SUCCESS)
			{
				AppInfo.AppId[128] = 0;
				memset(Temp, 0, MAX_PATH);
				tsprintf(Temp, TEXT("%s\\%s"), lpSubKey, AppInfo.AppId);
				dwSize = MAX_PATH;
				if (ERROR_SUCCESS != ::RegOpenKeyEx(HKEY_LOCAL_MACHINE, Temp, 0, KEY_READ, &hSubKey)) continue;

				::RegQueryValueEx(hSubKey, TEXT("DisplayName"), 0, &dwType, (BYTE*)(AppInfo.DisplayName), &dwSize);
				::RegQueryValueEx(hSubKey, TEXT("DisplayVersion"), 0, &dwType, (BYTE*)(AppInfo.DisplayVersion), &dwSize);
				::RegQueryValueEx(hSubKey, TEXT("DisplayIcon"), 0, &dwType, (BYTE*)(AppInfo.DisplayIcon), &dwSize);
				::RegQueryValueEx(hSubKey, TEXT("InstallSource"), 0, &dwType, (BYTE*)(AppInfo.InstallSource), &dwSize);
				::RegQueryValueEx(hSubKey, TEXT("InstallLocation"), 0, &dwType, (BYTE*)(AppInfo.InstallLocation), &dwSize);
				::RegQueryValueEx(hSubKey, TEXT("InstallDate"), 0, &dwType, (BYTE*)(AppInfo.InstallDate), &dwSize);
				::RegQueryValueEx(hSubKey, TEXT("UninstallString"), 0, &dwType, (BYTE*)(AppInfo.UninstallString), &dwSize);
				::RegQueryValueEx(hSubKey, TEXT("LocalPackage"), 0, &dwType, (BYTE*)(AppInfo.LocalPackage), &dwSize);
				::RegQueryValueEx(hSubKey, TEXT("Publisher"), 0, &dwType, (BYTE*)(AppInfo.Publisher), &dwSize);
				::RegQueryValueEx(hSubKey, TEXT("URLUpdateInfo"), 0, &dwType, (BYTE*)(AppInfo.URLUpdateInfo), &dwSize);
				::RegQueryValueEx(hSubKey, TEXT("HelpLink"), 0, &dwType, (BYTE*)(AppInfo.HelpLink), &dwSize);
				::RegQueryValueEx(hSubKey, TEXT("Comments"), 0, &dwType, (BYTE*)(AppInfo.Comments), &dwSize);
				::RegQueryValueEx(hSubKey, TEXT("SystemComponent"), 0, &dwType, (BYTE*)(&AppInfo.SystemComponent), &dwSize);
				::RegQueryValueEx(hSubKey, TEXT("EstimatedSize"), 0, &dwType, (BYTE*)(&AppInfo.EstimatedSize), &dwSize);
				::RegQueryValueEx(hSubKey, TEXT("VersionMajor"), 0, &dwType, (BYTE*)(&AppInfo.VersionMajor), &dwSize);
				::RegQueryValueEx(hSubKey, TEXT("VersionMinor"), 0, &dwType, (BYTE*)(&AppInfo.VersionMinor), &dwSize);
				::RegCloseKey(hSubKey);

				if (lstrlen(AppInfo.DisplayName) > 0) AppArr.push_back(AppInfo);

			}
			index++;
		}
		::RegCloseKey(hKey);
	}


}

BOOL LApp::AppInstall(LPCTSTR AppName, LPCTSTR DisplayVersion, LPCTSTR DisplayIcon, LPCTSTR UninstallString, LPCTSTR Publisher)
{
	if (AppName == NULL || UninstallString == NULL) return FALSE;
	BOOL bRet = TRUE;
	TCHAR Temp[MAX_PATH] = { 0 };
	LEnv Env;
	tsprintf(Temp, TEXT("%s\\%s"), TEXT("SOFTWARE\\Wow6432Node\\Microsoft\\Windows\\CurrentVersion\\Uninstall"), AppName);
	bRet = Env.RegSet(HKEY_LOCAL_MACHINE, Temp, TEXT("DisplayName"), REG_SZ, (BYTE*)AppName, lstrlen(AppName) * sizeof(TCHAR));
	bRet = Env.RegSet(HKEY_LOCAL_MACHINE, Temp, TEXT("UninstallString"), REG_EXPAND_SZ, (BYTE*)UninstallString, lstrlen(UninstallString) * sizeof(TCHAR));
	if (DisplayIcon) Env.RegSet(HKEY_LOCAL_MACHINE, Temp, TEXT("DisplayIcon"), REG_SZ, (BYTE*)DisplayIcon, lstrlen(DisplayIcon) * sizeof(TCHAR));
	if (Publisher) Env.RegSet(HKEY_LOCAL_MACHINE, Temp, TEXT("Publisher"), REG_SZ, (BYTE*)Publisher, lstrlen(Publisher) * sizeof(TCHAR));
	if (DisplayVersion)
	{
		TCHAR v[64] = { 0 };
		DWORD hV = 0;
		DWORD lV = 0;
		DWORD i = 0;
		DWORD vLen = lstrlen(DisplayVersion);
		while (i < vLen)
		{
			v[i] = DisplayVersion[i];
			if (DisplayVersion[i] == TEXT(',')) v[i] = TEXT('.');
			i++;
		}
		Env.RegSet(HKEY_LOCAL_MACHINE, Temp, TEXT("DisplayVersion"), REG_SZ, (BYTE*)v, lstrlen(DisplayIcon) * sizeof(TCHAR));
		this->strV2dwV(DisplayVersion, &hV, &lV);
		Env.RegSet(HKEY_LOCAL_MACHINE, Temp, TEXT("VersionMajor"), REG_DWORD, (BYTE*)&hV, sizeof(DWORD));
		Env.RegSet(HKEY_LOCAL_MACHINE, Temp, TEXT("VersionMinor"), REG_DWORD, (BYTE*)&lV, sizeof(DWORD));

	}

	return bRet;
}

void LApp::AppUninstall(LPCTSTR AppName)
{
	TCHAR Temp[MAX_PATH] = { 0 };
	LEnv Env;
	tsprintf(Temp, TEXT("%s\\%s"), TEXT("SOFTWARE\\Wow6432Node\\Microsoft\\Windows\\CurrentVersion\\Uninstall"), AppName);
	Env.RegRemove(HKEY_LOCAL_MACHINE, Temp);
}

BOOL LApp::IsAppInstall(LPCTSTR AppName)
{

	if (AppName == NULL) return FALSE;
	TCHAR Temp[MAX_PATH] = { 0 };
	LEnv Env;
	tsprintf(Temp, TEXT("%s\\%s"), TEXT("SOFTWARE\\Wow6432Node\\Microsoft\\Windows\\CurrentVersion\\Uninstall"), AppName);
	LRegValue* RegValue = NULL;
	RegValue = Env.RegRead(HKEY_LOCAL_MACHINE, Temp, TEXT("DisplayName"));
	if (RegValue)
	{
		Env.FreeRegValue(RegValue);
		return TRUE;
	}
	return FALSE;
}


void LApp::strV2dwV(LPCTSTR strVersion, DWORD* dwMVersion, DWORD* dwLVersion)
{
	DWORD dwLen = 0;
	int Index = 0;
	int Index0 = 0;
	DWORD dwHM = 0;
	DWORD dwHL = 0;
	DWORD dwLM = 0;
	DWORD dwLL = 0;
	int i = 0;
	int j = 0;
	DWORD x = 0;
	const TCHAR* p = strVersion;
	int iCount = lstrlen(strVersion);
	Index = -1;

	while (i < iCount)
	{
		if (strVersion[i] == TEXT(','))
		{
			Index = i;
			break;
		}
		i++;
	}
	dwLen = (Index == -1) ? iCount - Index0 : Index - Index0;

	//
	i = 0;
	while (dwLen > 0)
	{
		x = 1;
		j = dwLen - 1;
		while (j > 0)
		{
			x *= 10;
			j--;
		}
		dwHM += (p[Index0 + i] - 0x30) * x;
		i++;
		dwLen--;
	}

	//
	Index0 = Index + 1;
	Index = -1;
	i = Index0;
	while (i < iCount)
	{
		if (strVersion[i] == TEXT(','))
		{
			Index = i;
			break;
		}

		i++;
	}
	if (Index0 < iCount)
	{
		dwLen = (Index == std::wstring::npos) ? iCount - Index0 : Index - Index0;
		i = 0;
		while (dwLen > 0)
		{
			x = 1;
			j = dwLen - 1;
			while (j > 0)
			{
				x *= 10;
				j--;
			}
			dwHL += (p[Index0 + i] - 0x30) * x;
			i++;
			dwLen--;
		}

	}

	//
	Index0 = Index + 1;
	Index = -1;
	i = Index0;
	while (i < iCount)
	{
		if (strVersion[i] == TEXT(','))
		{
			Index = i;
			break;
		}

		i++;
	}
	if (Index0 < iCount)
	{
		dwLen = (Index == std::wstring::npos) ? iCount - Index0 : Index - Index0;
		i = 0;
		while (dwLen > 0)
		{
			x = 1;
			j = dwLen - 1;
			while (j > 0)
			{
				x *= 10;
				j--;
			}
			dwLM += (p[Index0 + i] - 0x30) * x;
			i++;
			dwLen--;
		}

	}

	//
	Index0 = Index + 1;
	Index = -1;
	i = Index0;
	while (i < iCount)
	{
		if (strVersion[i] == TEXT(','))
		{
			Index = i;
			break;
		}

		i++;
	}
	if (Index0 < iCount)
	{
		dwLen = (Index == std::wstring::npos) ? iCount - Index0 : Index - Index0;
		i = 0;
		while (dwLen > 0)
		{
			x = 1;
			j = dwLen - 1;
			while (j > 0)
			{
				x *= 10;
				j--;
			}
			dwLL += (p[Index0 + i] - 0x30) * x;
			i++;
			dwLen--;
		}

	}

	*dwMVersion = ((dwHM << 16) & 0xffff0000) + dwLM;
	*dwLVersion = ((dwHL << 16) & 0xffff0000) + dwLL;

}





/*

struct LAppInfo
{
TCHAR  AppId[64];           //注册表键(ID)
TCHAR  DisplayName[64];     //显示名称
TCHAR  DisplayVersion[16];  //显示版本号
TCHAR  DisplayIcon[256];    //图标地址
TCHAR  InstallSource[256];  //
TCHAR  InstallLocation[256];//安装目录
TCHAR  InstallDate[16];     //安装日期
TCHAR  UninstallString[256];//卸载指令
TCHAR  LocalPackage[256];   //本地安装包路径
TCHAR  Publisher[64];       //发布者
TCHAR  URLUpdateInfo[256];  //更新地址
TCHAR  HelpLink[256];       //帮助连接
TCHAR  Comments[256];       //备注
DWORD  SystemComponent;     //是否系统组件
DWORD  EstimatedSize;       //大小
DWORD  VersionMajor;        //主版本号
DWORD  VersionMinor;        //副版本号
};
*/