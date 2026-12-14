
#include "LEnv.h"


LEnv::LEnv(void)
{

}


LEnv::~LEnv(void)
{


}

LRegValue* LEnv::RegRead(HKEY hRootKey, LPCTSTR lpSubKey, LPCTSTR lpValueKey, BOOL b64 /* =FALSE*/)
{

	REGSAM	RegSam = KEY_QUERY_VALUE;
	HKEY	hKey = NULL;
	DWORD	dwType = 0;
	LSTATUS   lRet = 0;
	DWORD   dwSize = 0;
	LRegValue* RegValue = NULL;
	if (NULL == lpSubKey || NULL == lpValueKey) return NULL;

#ifdef _WIN64
	if (!b64)	RegSam |= KEY_WOW64_32KEY;	// 64bit process read 32bit registry view
#else // #ifdef _WIN64
	if (b64)	RegSam |= KEY_WOW64_64KEY;	// 32bit process read 64bit registry view
#endif // #ifdef _WIN64
	lRet = ::RegOpenKeyEx(hRootKey, lpSubKey, 0, RegSam, &hKey);
	if (lRet != ERROR_SUCCESS) return NULL;
	//////////////////////////////////////////////////////////////////////////
	lRet = ::RegQueryValueEx(hKey, lpValueKey, 0, &dwType, NULL, &dwSize);
	if (lRet == ERROR_SUCCESS || lRet == ERROR_MORE_DATA)
	{

		RegValue = new LRegValue;
		if (RegValue)
		{
			RegValue->Temp = new BYTE[dwSize + 1];
			if (RegValue->Temp)
			{
				memset(RegValue->Temp, 0, dwSize + 1);
				lRet = ::RegQueryValueEx(hKey, lpValueKey, 0, &dwType, RegValue->Temp, &dwSize);
			}
		}


	}

	if (ERROR_SUCCESS != lRet) this->FreeRegValue(RegValue);
	RegValue->dwSize = dwSize;
	RegValue->dwType = dwType;
	::RegCloseKey(hKey); hKey = NULL;

	return RegValue;

}


BOOL LEnv::RegSet(HKEY hRootKey, LPCTSTR lpSubKey, LPCTSTR lpValueKey, DWORD Type, BYTE* lpBuf, DWORD dwSize, BOOL b64/*=FALSE*/)
{
	LSTATUS	lRet = 0;
	HKEY	hKey = NULL;
	REGSAM	RegSam = KEY_ALL_ACCESS;
	DWORD	dwDispostion = 0;
	if (lpSubKey == NULL || lpValueKey == NULL) return FALSE;
#ifdef _WIN64
	if (!b64)	RegSam |= KEY_WOW64_32KEY;	// 64bit process read 32bit registry view
#else // #ifdef _WIN64
	if (b64)	RegSam |= KEY_WOW64_64KEY;	// 32bit process read 64bit registry view
#endif // #ifdef _WIN64

	BOOL bRet = ::RegOpenKeyEx(hRootKey, lpSubKey, 0, RegSam, &hKey);
	if (bRet != ERROR_SUCCESS)
	{
		if (bRet != ERROR_FILE_NOT_FOUND) return FALSE;
		bRet = this->RegCreate(hRootKey, lpSubKey, NULL, &hKey, b64);
		if (!bRet) return FALSE;
	}

	//////////////////////////////////////////////////////////////////////////
	lRet = ::RegSetValueEx(hKey, lpValueKey, 0, Type, lpBuf, dwSize);
	if (lRet != ERROR_SUCCESS) return FALSE;

	::RegCloseKey(hKey); hKey = NULL;
	return TRUE;

}

BOOL LEnv::RegCreate(HKEY hRootKey, LPCTSTR lpSubKey, LPTSTR lpClass, PHKEY pOpenKey, BOOL b64)
{
	*pOpenKey = NULL;
	if (lpSubKey == NULL) return FALSE;
	TCHAR sub[MAX_PATH] = { 0 };
	HKEY hRet = 0;
	LSTATUS lRet = 0;
	DWORD dwDiscription = 0;
	REGSAM	RegSam = KEY_ALL_ACCESS;
#ifdef _WIN64
	if (!b64)	RegSam |= KEY_WOW64_32KEY;	// 64bit process read 32bit registry view
#else // #ifdef _WIN64
	if (b64)	RegSam |= KEY_WOW64_64KEY;	// 32bit process read 64bit registry view
#endif // #ifdef _WIN64
	int index = this->FindTchar(lpSubKey, TEXT('\\'));
	while (index != -1)
	{
		lstrcpyn(sub, lpSubKey, index + 1);
		lRet = ::RegCreateKeyEx(hRootKey, (LPCTSTR)sub, 0, lpClass, REG_OPTION_NON_VOLATILE, RegSam, NULL, &hRet, &dwDiscription);
		index = this->FindTchar(lpSubKey, TEXT('\\'), index + 1);
	}

	if (index == -1) index = lstrlen(lpSubKey);
	lstrcpyn(sub, lpSubKey, index + 1);
	lRet = ::RegCreateKeyEx(hRootKey, (LPCTSTR)sub, 0, lpClass, REG_OPTION_NON_VOLATILE, RegSam, NULL, &hRet, &dwDiscription);
	*pOpenKey = hRet;

	return lRet == ERROR_SUCCESS;
}

int LEnv::FindTchar(LPCTSTR lpStr, TCHAR a, DWORD dwFrom/*=0*/)
{
	if (lpStr == NULL) return -1;
	TCHAR* p = (TCHAR*)lpStr;
	DWORD count = lstrlen(lpStr);
	DWORD index = 0;
	DWORD i = dwFrom;
	while (i < count)
	{

		if (p[i] == TEXT('\\'))
		{
			index = i;
			break;
		}

		i++;
	}

	if (index == 0 && i == count) return -1;

	return i;
}

BOOL LEnv::RegDelete(HKEY hRootKey, LPCTSTR lpSubKey, LPCTSTR lpValueKey, BOOL b64/*=FALSE*/)
{
	LSTATUS	lRet = 0;
	REGSAM	RegSam = KEY_ALL_ACCESS;
	HKEY	hKey = NULL;

	if (lpSubKey == NULL || lpValueKey == NULL) return FALSE;

#ifdef _WIN64
	if (!b64)	RegSam |= KEY_WOW64_32KEY;	// 64bit process read 32bit registry view
#else // #ifdef _WIN64
	if (b64)	RegSam |= KEY_WOW64_64KEY;	// 32bit process read 64bit registry view
#endif // #ifdef _WIN64
	lRet = ::RegOpenKeyEx(hRootKey, lpSubKey, 0, RegSam, &hKey);

	if (lRet != ERROR_SUCCESS) return FALSE;

	lRet = ::RegDeleteValue(hKey, lpValueKey);
	::RegCloseKey(hKey);
	return lRet == ERROR_SUCCESS;
}

BOOL LEnv::RegRemove(HKEY hRootKey, LPCTSTR lpSubKey)
{

	if (lpSubKey == NULL) return FALSE;
	if (RegDeleteKey(hRootKey, lpSubKey) == ERROR_SUCCESS) return TRUE;
	BOOL bRet = FALSE;
	LSTATUS lResult;
	DWORD dwSize;
	TCHAR szName[MAX_PATH] = { 0 };
	HKEY hKey;
	FILETIME ftWrite;
	DWORD szLen = lstrlen(lpSubKey);
	TCHAR* szPath = new TCHAR[MAX_PATH];
	if (szPath == NULL) return FALSE;
	memset(szPath, 0, MAX_PATH * sizeof(TCHAR));
	lstrcpy(szPath, lpSubKey);
	if (szPath[szLen - 1] == TEXT('\\')) szPath[szLen - 1] = TEXT('\0');
	lResult = RegOpenKeyEx(hRootKey, szPath, 0, KEY_READ, &hKey);
	if (lResult == ERROR_SUCCESS)
	{

		szPath[lstrlen(lpSubKey) - 1] = TEXT('\\');
		dwSize = MAX_PATH;
		DWORD index = 0;
		while (lResult == ERROR_SUCCESS)
		{
			dwSize = MAX_PATH;
			lResult = RegEnumKeyEx(hKey, index, szName, &dwSize, NULL, NULL, NULL, &ftWrite);
			if (lResult == ERROR_SUCCESS)
			{
				lstrcpy(&(szPath[lstrlen(szPath)]), szName);
				bRet = this->RegRemove(hRootKey, szPath);
			}

			index++;
		}

		RegCloseKey(hKey);
	}
	lResult = RegDeleteKey(hRootKey, szPath);
	delete[]szPath;
	if (lResult == ERROR_SUCCESS)   return TRUE;

	return bRet;
}

BOOL LEnv::AddSysEnv(DWORD Type, LPCTSTR Name, BYTE* Value, DWORD dwSize)
{

	return this->RegSet(HKEY_LOCAL_MACHINE, TEXT("System\\CurrentControlSet\\Control\\Session Manager\\Environment"), Name, Type, Value, dwSize);
}

BOOL LEnv::DelSysEnv(LPCTSTR Name)
{
	return this->RegDelete(HKEY_LOCAL_MACHINE, TEXT("System\\CurrentControlSet\\Control\\Session Manager\\Environment"), Name);
}

BOOL LEnv::AddUserEnv(DWORD Type, LPCTSTR Name, BYTE* Value, DWORD dwSize)
{
	return this->RegSet(HKEY_CURRENT_USER, TEXT("Environment"), Name, Type, Value, dwSize);
}

BOOL LEnv::DelUserEnv(LPCTSTR Name)
{
	return this->RegDelete(HKEY_CURRENT_USER, TEXT("Environment"), Name);
}


BOOL LEnv::ExpandSysPath(LPCTSTR lpEnv)
{

	LPCTSTR lpBuf = (LPCTSTR)this->RegRead(HKEY_LOCAL_MACHINE, TEXT("System\\CurrentControlSet\\Control\\Session Manager\\Environment"), TEXT("path"));
	if (lpBuf == NULL) return FALSE;

	DWORD dwLen = lstrlen(lpBuf) + lstrlen(lpEnv);
	TCHAR* Temp = new TCHAR[dwLen + 2];

	if (Temp == NULL) return FALSE;

	memset(Temp, 0, (dwLen + 2) * sizeof(TCHAR));
	lstrcpy(Temp, lpBuf);
	Temp[lstrlen(lpBuf)] = TEXT(';');
	lstrcpy(&(Temp[lstrlen(Temp)]), lpEnv);

	return this->RegSet(HKEY_LOCAL_MACHINE, TEXT("System\\CurrentControlSet\\Control\\Session Manager\\Environment"), TEXT("path"), REG_EXPAND_SZ, (BYTE*)Temp, (dwLen + 1) * sizeof(TCHAR));
}

BOOL LEnv::RemovSysPath(LPCTSTR lpEnv)
{

	LPCTSTR lpBuf = (LPCTSTR)this->RegRead(HKEY_LOCAL_MACHINE, TEXT("System\\CurrentControlSet\\Control\\Session Manager\\Environment"), TEXT("path"));
	if (lpBuf == NULL) return FALSE;
	LPTSTR lpEnd = (LPTSTR)lpBuf;
	DWORD dwLenEvn = lstrlen(lpEnv);
	DWORD dwLenBuf = lstrlen(lpBuf);
	while (lpEnd < lpBuf + dwLenBuf)
	{

		if (_memicmp(lpEnd, lpEnv, dwLenEvn * sizeof(TCHAR)) == 0 && *(lpEnd - 1) == TEXT(';')) break;

		lpEnd++;
	}
	DWORD dwLeft = lstrlen(lpEnd);
	if (dwLeft == 0) return FALSE;
	lstrcpy(lpEnd - 1, lpEnd + dwLenEvn);
	return this->RegSet(HKEY_LOCAL_MACHINE, TEXT("System\\CurrentControlSet\\Control\\Session Manager\\Environment"), TEXT("path"), REG_EXPAND_SZ, (BYTE*)lpBuf, (dwLenBuf - dwLenEvn) * sizeof(TCHAR));

}

void LEnv::FreeRegValue(LRegValue* value)
{
	if (value)
	{
		if (value->Temp)
		{
			delete[]value->Temp;
			value->Temp = NULL;
		}
		delete value;
		value = NULL;
	}
}

