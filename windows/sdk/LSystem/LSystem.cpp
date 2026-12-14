#include "StdAfx.h"
#include "LSystem.h"



LSystem::LSystem( void )
{
	ZeroMemory(&this->m_Info,sizeof(LSysInfo));
	ZeroMemory(this->m_ErroDecription,64);
	this->m_Adp.clear();
	this->InitSystem();
}

LSystem::~LSystem( void )
{

}


void LSystem::InitSystem()
{

	//1、获取系统版本信息

	this->GetWinVersion();

	//2、系统位

	this->m_Info.dwOS64=this->IsWin64();

	//3、获取主机名

	this->GetPcName();


	//4、获取网卡配置

	this->GetAdpInfo();


	//5、获取当前网络配置

	this->GetFirstValidNetInfo();

	//6、获取网关MAC

	this->GetGatewyMac();

}


void LSystem::GetWinVersion()
{


	HMODULE hNtDll = NULL;

	if (hNtDll = ::GetModuleHandle(TEXT("ntdll.dll")))
	{
		LF_RtlGetNtVersionNumbers pfRtlGetNtVersionNumbers;
		pfRtlGetNtVersionNumbers = (LF_RtlGetNtVersionNumbers)::GetProcAddress(hNtDll, "RtlGetNtVersionNumbers");
		if (pfRtlGetNtVersionNumbers)
		{
			pfRtlGetNtVersionNumbers(&(this->m_Info.dwOsMajVer), &(this->m_Info.dwOsMinVer), &(this->m_Info.dwOsBuildNum));
			if ( this->m_Info.dwOsBuildNum )
			{
				this->m_Info.dwOsBuildNum &= 0x0fffffff;
			}
		}
	}

}

bool LSystem::IsWin64()
{
	BOOL bResult = FALSE;
	HMODULE hKernel32 = NULL;
	LF_GetNativeSystemInfo lfFun = NULL;
	SYSTEM_INFO si = {0};

	hKernel32 = ::GetModuleHandleA("Kernel32.dll");
	if ( hKernel32 )
	{
		lfFun = (LF_GetNativeSystemInfo)::GetProcAddress( hKernel32, "GetNativeSystemInfo" );
		if ( lfFun )
		{
			lfFun(&si);
			if (si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_AMD64 || si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_IA64 )
			{
				bResult = TRUE;
			}
		}
	}

	return bResult;
}

void LSystem::GetPcName()
{
	DWORD dwBytes=sizeof(this->m_Info.szPcName)-1;

	::GetComputerNameA(this->m_Info.szPcName,&dwBytes);
}

void LSystem::GetAdpInfo()
{
	DWORD dwResult=0;
	DWORD dwErro=0;
	PIP_ADAPTER_INFO pAdapterInfo=NULL;
	PIP_ADAPTER_INFO pThisInfo=NULL;
	LAdpInfo adpInfo={0};
	DWORD dwIP1 = 0;
	DWORD dwIP2 = 0;
	DWORD dwIP3 = 0;
	DWORD dwIP4 = 0;
	ULONG uInfoLen=0;

	do 
	{

		pAdapterInfo=(PIP_ADAPTER_INFO)new BYTE[sizeof(IP_ADAPTER_INFO)];

		if(pAdapterInfo==NULL) break;
		dwResult = GetAdaptersInfo(pAdapterInfo, &uInfoLen);

		if(dwResult==ERROR_BUFFER_OVERFLOW)
		{
			delete [] pAdapterInfo;
			pAdapterInfo=(PIP_ADAPTER_INFO)new BYTE[uInfoLen];
			if(pAdapterInfo==NULL)  break;
			dwResult = GetAdaptersInfo(pAdapterInfo, &uInfoLen);
			if(dwResult) break;
		}
		pThisInfo=pAdapterInfo;

		DWORD i=1;
		while(pThisInfo)
		{
			
			ZeroMemory(&adpInfo,sizeof(LAdpInfo));
			memcpy(adpInfo.Mac,pThisInfo->Address,6);
			sscanf_s( pThisInfo->IpAddressList.IpAddress.String, "%u.%u.%u.%u", &dwIP1, &dwIP2, &dwIP3, &dwIP4 );
			adpInfo.LanIp.cIP1 = (BYTE)dwIP1;
			adpInfo.LanIp.cIP2 = (BYTE)dwIP2;
			adpInfo.LanIp.cIP3 = (BYTE)dwIP3;
			adpInfo.LanIp.cIP4 = (BYTE)dwIP4;

			sscanf_s( pThisInfo->GatewayList.IpAddress.String, "%u.%u.%u.%u", &dwIP1, &dwIP2, &dwIP3, &dwIP4 );

			adpInfo.GatewayIp.cIP1 = (BYTE)dwIP1;
			adpInfo.GatewayIp.cIP2 = (BYTE)dwIP2;
			adpInfo.GatewayIp.cIP3 = (BYTE)dwIP3;
			adpInfo.GatewayIp.cIP4 = (BYTE)dwIP4;

			this->m_Adp.push_back(adpInfo);
			pThisInfo=pThisInfo->Next;
	
		}


	} while (0);

	if(pAdapterInfo)  delete[] pAdapterInfo;

	dwErro=GetLastError();
	if(dwErro)
	{
	   ZeroMemory(this->m_ErroDecription,64);
	   sprintf_s(this->m_ErroDecription,"GetAdpInfo ErroCode:%d",dwErro);
	}


}

void LSystem::GetFirstValidNetInfo()
{

	DWORD dwResult = 0;
	BOOL bFound = FALSE;

	BYTE szMac[6] = {0};
	BYTE szMacNull[6] = {0};
	ZeroMemory( szMacNull, sizeof(szMacNull) );

	for(DWORD i=0;i<this->m_Adp.size();i++)
	{
		if ( memcmp( this->m_Adp[i].Mac, szMacNull, 6 ) )
		{
			if ( (this->m_Adp[i].LanIp.dwIP) && (this->m_Adp[i].GatewayIp.dwIP ))
			{
				// 只有IP、网关、MAC都有值的才要
				this->m_Info.LanIP.dwIP=this->m_Adp[i].LanIp.dwIP;
				this->m_Info.GatewayIP.dwIP=this->m_Adp[i].GatewayIp.dwIP;
				memcpy(this->m_Info.Mac,this->m_Adp[i].Mac,6);
				sprintf_s(this->m_Info.szLanIP,"%u.%u.%u.%u",this->m_Info.LanIP.cIP1,this->m_Info.LanIP.cIP2,this->m_Info.LanIP.cIP3,this->m_Info.LanIP.cIP4);
				sprintf_s(this->m_Info.szGatewayIP ,"%u.%u.%u.%u",this->m_Info.GatewayIP.cIP1,this->m_Info.GatewayIP.cIP2,this->m_Info.GatewayIP.cIP3,this->m_Info.GatewayIP.cIP4);
				sprintf_s(this->m_Info.szMac,"%02X%02X%02X%02X%02X%02X",this->m_Info.Mac[0],this->m_Info.Mac[1],this->m_Info.Mac[2],this->m_Info.Mac[3],this->m_Info.Mac[4],this->m_Info.Mac[5]);
				return;
			}
		}

	}

}

void LSystem::GetGatewyMac()
{
	DWORD	dwErro = 0;
	DWORD	dwLen = 0;
	do 
	{
		dwLen = 6;
		dwErro = ::SendARP(this->m_Info.GatewayIP.dwIP, 0, (PULONG)(this->m_Info.GatewayMac), &dwLen);
		if ( dwErro ) break;

	} while (0);
	dwErro = GetLastError();
	if(dwErro)
	{
		ZeroMemory(this->m_ErroDecription,64);
		sprintf_s(this->m_ErroDecription,"GetGatewayMac ErroCode:%d",dwErro);

		return;
	}
	sprintf_s(this->m_Info.szGatewayMac,"%02X%02X%02X%02X%02X%02X",this->m_Info.GatewayMac[0],this->m_Info.GatewayMac[1],this->m_Info.GatewayMac[2],this->m_Info.GatewayMac[3],this->m_Info.GatewayMac[4],this->m_Info.GatewayMac[5]);
}

DWORD LSystem::Ip()
{
	return this->m_Info.LanIP.dwIP;
}

CHAR* LSystem::strIp()
{
	return this->m_Info.szLanIP;
}

CHAR* LSystem::strGatewayIp()
{
	return this->m_Info.szGatewayIP;
}

CHAR* LSystem::strMac()
{
	return this->m_Info.szMac;
}

CHAR* LSystem::strGatewayMac()
{
	return this->m_Info.szGatewayMac;
}

