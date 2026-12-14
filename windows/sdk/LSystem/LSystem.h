
#ifndef __LSYSTEM_H__
#define __LSYSTEM_H__
#endif // !__LSYSTEM_H__

#ifndef  __LK_H__
#include "../LK.h"
#endif

#ifndef __IPHLPAPI_H__
#include <Iphlpapi.h>
#pragma comment(lib,"Iphlpapi.lib")
#endif


typedef void (WINAPI *LF_RtlGetNtVersionNumbers)(DWORD*, DWORD*, DWORD*);
typedef void (WINAPI *LF_GetNativeSystemInfo)( LPSYSTEM_INFO lpSystemInfo );

#ifndef _VECTOR_
#include <vector>
#endif

typedef struct
{
	DWORD dwOsMajVer;		// 0+4		Os 主版本号
	DWORD dwOsMinVer;		// 4+4		Os 次版本号
	DWORD dwOsBuildNum;		// 8+4		Os BuildNumber
	DWORD dwOS64;			// 12+4		  是否64位系统
	CHAR  szPcName[32];		// 16+32	机器名
	LIP   LanIP;		    // 48+4		内网IP	01 02 03 04 == 0x04030201 == 1.2.3.4
	CHAR  szLanIP[64];
	LIP   GatewayIP;	    // 52+4		路由IP	01 02 03 04 == 0x04030201 == 1.2.3.4
	CHAR  szGatewayIP[64];
	BYTE  Mac[6];			// 60+6		本机mac
	CHAR  szMac[32];
	BYTE  GatewayMac[6];	// 66+6		路由mac
	CHAR  szGatewayMac[32];

}LSysInfo;

typedef struct
{
	LIP LanIp;
	LIP GatewayIp;
	BYTE Mac[6];

}LAdpInfo;


//LSystem模块
class LSystem
{
public:
	LSystem(void);
	~LSystem(void);

public:

	DWORD Ip();
	CHAR* strIp();
	CHAR* strGatewayIp();
	CHAR* strMac();
	CHAR* strGatewayMac();

private:
	
	void   InitSystem();
	void   GetWinVersion();            //获取计算机系统版本信息
	bool   IsWin64();                  //验证系统是否64位
	void   GetPcName();                //获取主机名
	void   GetAdpInfo();               //获取网络配置
	void   GetFirstValidNetInfo();     //获取第一个活跃配置
	void   GetGatewyMac();             //通过路由表查询Ip对应的MAC

private:

	LSysInfo m_Info;     
	std::vector<LAdpInfo> m_Adp; //网卡列表
	CHAR  m_ErroDecription[64];       //错误信息描述

};

