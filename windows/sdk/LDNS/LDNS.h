#pragma once
#ifndef __LDNS_H__
#define __LDNS_H__
#endif // !__LDNS_H__


#ifndef __LK_H__
#include "../LK.h"
#endif

#ifndef _VECTOR_
#include <vector>
#endif


#define LDNS_TRY_TIMES  3      //UDP响应解析失败尝试次数
#define LDNS_TRY_SLEEP  200    //失败尝试间隔200毫秒


#define LDNS_PORT  53             //DNS 协议服务固定端口
#define LDNS_MAXPACK_SIZE  1024   //响应报文最大长度限制
#define LDNS_MAXDATA_SIZE  256    //单条数据最大长度
//预定义请求类型

#define LDNS_TYPE_A      0x0001   //获取IPV4 IP 1
#define LDNS_TYEP_NS     0x0002   //查询域名服务器 2
#define LDNS_TYPE_CNAME  0x0005   //查询规范名称 5
#define LDNS_TYPE_SOA    0x0006   //开始授权 6
#define LDNS_TYPE_WKS    0x000b   //熟知服务 11
#define LDNS_TYPE_PTR    0x000c   //把IP地址转换成域名 12
#define LDNS_TYPE_HINFO  0x000d   //主机信息 13
#define LDNS_TYPE_MX     0x000F   //邮件交换 15
#define LDNS_TYPE_AAAA   0x001c   //由域名获得IPv6地址 28
#define LDNS_TYPE_AXFR   0x00fc   //传送整个区的请求 252
#define LDNS_TYPE_ANY    0x00FF   //对所有记录的请求 255


//DNS基于UDP
typedef struct
{
	unsigned short SessionId;    // 会话标志，用于识别会话的请求和相应相对应
	unsigned short Flags;        // 状态标志，用于识别包类型、操作类型、响应状态等
	unsigned short QuestionCount;  // 查询问题区域数目
	unsigned short AnswerCount;    // 回答区域数目
	unsigned short AuthorityCount;    //  授权区域的数目
	unsigned short AdditionalCount; // 附加区域的数目

} LDNSHeader; //DNS报文头部结构

typedef union
{
	struct 
	{
		unsigned short Type;    // 查询类型，表明资源纪录的类型
		unsigned short Class;   // 查询类，对于Internet信息，总是IN

	} QueryEntry;  //请求区域头部
	struct 
	{
		unsigned short Type;    //
		unsigned short Class;   //
		unsigned short  TTL[2];     // 生成时间,以秒为单位，表示的是资源记录的生命周期,使用时转换为unsigned long
		unsigned short DataLen; // 资源数据长度,该字段是一个可变长字段，表示按照查询段的要求返回的相关资源记录的数据

	} ResponEntry; //响应区域头部，响应区域包括：回答区、授权区、附加区

}LDNSEntry;  //DNS报文数据区各区域头部结构

typedef struct
{
	char szIp[32];
	char szMsk[32];
	unsigned long Context;
} LDNSInfo;


typedef struct
{
	LDNSEntry Entry;
	char *Question;
	char *Answer;

} LDNSData;

class LDNS
{
public:
	LDNS();
	~LDNS();

public:

	bool  GetLocalDNSList(std::vector<LDNSInfo>&DnsVector);  //获取本机DNS服务器列表

	char* EncodePack(unsigned short SessionId,const char* Params,unsigned short Type,unsigned long *pSize);                  //打包请求
	
	bool  DecodePack(char* pack,unsigned short SessionId);                                                                  //响应解包

	unsigned long GetIpFromDns(const char* Host,unsigned long TimeOut=2000 );    //通过域名服务器获取IP

	char* GetHostFromDns(const char* strIp, unsigned long TimeOut = 2000);  //通过DNS查询域名

	bool Query(unsigned short SessionId, const char* Params, unsigned short Type,unsigned long TimeOut); //  向DNS发起请求操作

private:

	bool GetLocalDNSList();   //

	bool DecodeData(char * pack, char * pData, char *pBuf, unsigned long * pDataLen);   //从包内解析数据

private:

	std::vector<LDNSInfo> m_DnsVector;

	std::vector<LDNSData> m_Question;

	std::vector<LDNSData> m_Answer;

	std::vector<LDNSData> m_Authority;

	std::vector<LDNSData> m_Additional;

};



/*

typedef struct {
          char HostName[MAX_HOSTNAME_LEN + 4];//本地计算机的主机名称
          char DomainName[MAX_DOMAIN_NAME_LEN + 4];//本地计算机已注册的域名
          PIP_ADDR_STRING CurrentDnsServer;//使用DnsServerList为本地计算机获取DNS服务
          IP_ADDR_STRING DnsServerList;//本地可用DNS服务器的IP_ADDR_STRING结构体链表
          UINT NodeType;//本地计算机节点类型
          char ScopeId[MAX_SCOPE_ID_LEN + 4];//DHCP范围内的名字
          UINT EnableRouting;//指定本地计算机路由功能是否开启
          UINT EnableProxy;//指定本地计算机是否作为ARP代理
          UINT EnableDns;//指定本地计算机DNS是否开启
} FIXED_INFO, *PFIXED_INFO;


typedef struct _IP_ADDR_STRING{
          struct _IP_ADDR_STRING* Next; // 指向表中的下一个IP_ADDR_STRING结构
          IP_ADDRESS_STRING IpAddress;  //  一个字符串，它描述了点分十进制IP地址
          IP_MASK_STRING IpMask;        // 与上面的IpAddress关联的IP地址掩码
          DWORD Context;                // 网络表入口。这个值对应着AddIPAddredd和DeleteIPAddress函数中的NTEContext参数.
}IP_ADDR_STRING;

*/
