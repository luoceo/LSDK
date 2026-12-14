#include "stdafx.h"

#ifndef _WS2TCPIP_H_
#include<WS2tcpip.h>
#pragma comment(lib,"Ws2_32.lib")
#endif

#ifndef __IPHLPAPI_H__
#include <Iphlpapi.h>
#pragma comment(lib,"Iphlpapi.lib")
#endif

#include "LDNS.h"
LDNS::LDNS()
{
	
}


LDNS::~LDNS()
{
	for (unsigned i = 0; i < this->m_Question.size(); i++)
	{
		if (this->m_Question[i].Question) delete[] this->m_Question[i].Question;
	}
	for (unsigned i = 0; i < this->m_Answer.size(); i++)
	{
		if (this->m_Answer[i].Question) delete[] this->m_Answer[i].Question;
		if (this->m_Answer[i].Answer) delete[] this->m_Answer[i].Answer;
	}
	for (unsigned i = 0; i < this->m_Authority.size(); i++)
	{
		if (this->m_Authority[i].Question) delete[] this->m_Authority[i].Question;
		if (this->m_Authority[i].Answer) delete[] this->m_Authority[i].Answer;
	}
	for (unsigned i = 0; i < this->m_Additional.size(); i++)
	{
		if (this->m_Additional[i].Question) delete[] this->m_Additional[i].Question;
		if (this->m_Additional[i].Answer) delete[] this->m_Additional[i].Answer;
	}

	this->m_Question.clear();
	this->m_Answer.clear();
	this->m_Authority.clear();
	this->m_Additional.clear();

}

bool LDNS::GetLocalDNSList(std::vector<LDNSInfo>&DnsVector)
{
	DnsVector.clear();
	//获得需要的缓冲区大小
	ULONG nLength = 0;
	if (GetNetworkParams(NULL, &nLength) != ERROR_BUFFER_OVERFLOW)
	{
		return false;
	}
	FIXED_INFO *pFixedInfo = (FIXED_INFO*)new BYTE[nLength];
	if (pFixedInfo == NULL) return false;
	memset(pFixedInfo,0,nLength);
	//获得本地的网络参数
	if (GetNetworkParams(pFixedInfo, &nLength) != ERROR_SUCCESS)
	{
		delete[] pFixedInfo;
		return false;
	}
	IP_ADDR_STRING *pCurrentDnsServer = &pFixedInfo->DnsServerList;
	LDNSInfo DnsInfo = {0};
	while (pCurrentDnsServer != NULL)
	{
		memset(&DnsInfo, 0, sizeof(LDNSInfo));
		strcpy_s(DnsInfo.szIp,sizeof(DnsInfo.szIp),pCurrentDnsServer->IpAddress.String);
		strcpy_s(DnsInfo.szMsk, sizeof(DnsInfo.szMsk), pCurrentDnsServer->IpMask.String);
		DnsInfo.Context = pCurrentDnsServer->Context;
		DnsVector.push_back(DnsInfo);
		pCurrentDnsServer = pCurrentDnsServer->Next;
	}

	return true;
}

char * LDNS::EncodePack(unsigned short SessionId,const char * Params, unsigned short Type, unsigned long * pSize)
{

	size_t size = sizeof(LDNSHeader) + strlen(Params) + sizeof(LDNSEntry)+2;
	char *buf = new char[size];
	if (buf == NULL) return NULL;
	memset(buf,0,size);

	LDNSHeader* pHeader = (LDNSHeader*)buf;

	pHeader->SessionId = SessionId;
	pHeader->Flags = htons(0x0100);       //期望递归查询
	pHeader->QuestionCount = htons(0x0001); //
	pHeader->AnswerCount = 0;   //
	pHeader->AuthorityCount = 0;   //
	pHeader->AdditionalCount=0; //

	//
	
	char*pNum = (char*)(pHeader + 1);
	size_t num = 0;
	const char*p = Params;
	size_t i=strlen(Params);
	while (i>0)
	{
		if (p[num] == '.')
		{
			i--;
			*pNum = num;
			memcpy(pNum+1,p,num);
			pNum += num + 1;
			p = &p[num+1];
			num = 0;
			continue;
		}
		num++;
		i--;
	}
	num= strlen(Params) - (p - Params);
	*pNum = num;
	memcpy(pNum + 1, p, num);
	LDNSEntry* pEntry = (LDNSEntry*)(pNum + strlen(pNum) + 1);
	pEntry->QueryEntry.Type = htons(Type);
	pEntry->QueryEntry.Class = htons(0x0001);
	*pSize = (unsigned long long)(&pEntry->ResponEntry.TTL) - (unsigned long long)buf;

	return buf;
}

bool LDNS::DecodePack(char * pack, unsigned short SessionId)
{


	char*temp = new char[LDNS_MAXDATA_SIZE];
	if (temp == NULL) return false;
	this->m_Question.clear();
	this->m_Answer.clear();
	this->m_Authority.clear();
	this->m_Additional.clear();
	LDNSHeader* pHeader = (LDNSHeader*)pack;
	if (pHeader->SessionId != SessionId) return false;

	unsigned short QuestionCount = ntohs(pHeader->QuestionCount);
	unsigned short AnswerCount = ntohs(pHeader->AnswerCount);
	unsigned short AuthorityCount = ntohs(pHeader->AuthorityCount);
	unsigned short AdditionalCount = ntohs(pHeader->AdditionalCount);
	unsigned short flag = ntohs(pHeader->Flags);

	if ((flag >> 15) == 0) return false;
	if ((flag & 0x0007) == 3) return false;
	
	char*pData = (char*)(pHeader + 1);
	
	//处理请求部分
	LDNSData DnsData;
	LDNSEntry* pDataEntry = NULL;
	unsigned long DataLen = 0;
	for (unsigned short i = 0; i < QuestionCount; i++)
	{
		memset(&DnsData,0,sizeof(LDNSData));
		DnsData.Question = new char[LDNS_MAXDATA_SIZE];
		if (DnsData.Question == NULL) continue;
		memset(DnsData.Question,0,LDNS_MAXDATA_SIZE);
		if (!this->DecodeData(pack, pData, DnsData.Question, &DataLen)) { delete[]DnsData.Question; continue; }
		if ((*pData & 0xc0) == 0)
		{
			pDataEntry = (LDNSEntry*)(pData + strlen(pData)+1);
		}
		else
		{
			pDataEntry = (LDNSEntry*)(pData + sizeof(unsigned short));
		}
		
		DnsData.Entry = *pDataEntry;
		this->m_Question.push_back(DnsData);
		pData = (char*)(pDataEntry ) +sizeof(pDataEntry->QueryEntry);
	
	}

	//处理Answer部分
	for (unsigned short i = 0; i < AnswerCount; i++)
	{
		
		memset(&DnsData, 0, sizeof(LDNSData));
		DnsData.Question = new char[LDNS_MAXDATA_SIZE];
		if (DnsData.Question == NULL) continue;
		memset(DnsData.Question, 0, LDNS_MAXDATA_SIZE);
		if (!this->DecodeData(pack, pData, DnsData.Question, &DataLen)) { delete[]DnsData.Question; continue; }
		DnsData.Answer = new char[LDNS_MAXDATA_SIZE];
		if (DnsData.Answer == NULL) { delete[]DnsData.Question; continue; }
		memset(DnsData.Answer, 0, LDNS_MAXDATA_SIZE);
		if ((*pData & 0xc0) == 0)
		{
			pDataEntry = (LDNSEntry*)(pData + strlen(pData) + 1);
		}
		else
		{
			pDataEntry = (LDNSEntry*)(pData + sizeof(unsigned short));
		}

		DnsData.Entry = *pDataEntry;
		if(ntohs(DnsData.Entry.ResponEntry.Type)==LDNS_TYPE_A)
		{
				memcpy(DnsData.Answer, (char*)(pDataEntry + 1), ntohs(pDataEntry->ResponEntry.DataLen));
		}
		else
		{
			memset(temp, 0, LDNS_MAXDATA_SIZE);
			memcpy(temp, (char*)(pDataEntry + 1), ntohs(pDataEntry->ResponEntry.DataLen));
			this->DecodeData(pack, temp, DnsData.Answer, &DataLen);
		}
		

		this->m_Answer.push_back(DnsData);
		pData = (char*)(pDataEntry + 1) + ntohs(pDataEntry->ResponEntry.DataLen);
		
	}

	/*
	//处理Authority
	for (unsigned short i = 0; i < AuthorityCount; i++)
	{
		memset(&DnsData, 0, sizeof(LDNSData));
		DnsData.Question = new char[LDNS_MAXDATA_SIZE];
		if (DnsData.Question == NULL) continue;
		memset(DnsData.Question, 0, LDNS_MAXDATA_SIZE);
		if (!this->DecodeData(pack, pData, DnsData.Question, &DataLen)) { delete[]DnsData.Question; continue; }
		DnsData.Answer = new char[LDNS_MAXDATA_SIZE];
		if (DnsData.Answer == NULL) { delete[]DnsData.Question; continue; }
		memset(DnsData.Answer, 0, LDNS_MAXDATA_SIZE);
		if ((*pData & 0xc0) == 0)
		{
			pDataEntry = (LDNSEntry*)(pData + strlen(pData) + 1);
		}
		else
		{
			pDataEntry = (LDNSEntry*)(pData + sizeof(unsigned short));
		}

		DnsData.Entry = *pDataEntry;
		memset(temp, 0, LDNS_MAXDATA_SIZE);
		memcpy(temp, (char*)(pDataEntry + 1), ntohs(pDataEntry->ResponEntry.DataLen));
		this->DecodeData(pack, temp, DnsData.Answer, &DataLen);
		this->m_Authority.push_back(DnsData);
		pData = (char*)(pDataEntry + 1) + ntohs(pDataEntry->ResponEntry.DataLen);
	}

	//处理Additional
	for (unsigned short i = 0; i < AdditionalCount; i++)
	{
		memset(&DnsData, 0, sizeof(LDNSData));
		DnsData.Question = new char[LDNS_MAXDATA_SIZE];
		if (DnsData.Question == NULL) continue;
		memset(DnsData.Question, 0, LDNS_MAXDATA_SIZE);
		if (!this->DecodeData(pack, pData, DnsData.Question, &DataLen)) { delete[]DnsData.Question; continue; }
		DnsData.Answer = new char[LDNS_MAXDATA_SIZE];
		if (DnsData.Answer == NULL) { delete[]DnsData.Question; continue; }
		memset(DnsData.Answer, 0, LDNS_MAXDATA_SIZE);
		if ((*pData & 0xc0) == 0)
		{
			pDataEntry = (LDNSEntry*)(pData + strlen(pData + 1));
		}
		else
		{
			pDataEntry = (LDNSEntry*)(pData + sizeof(unsigned short));
		}

		DnsData.Entry = *pDataEntry;
		memset(temp, 0, LDNS_MAXDATA_SIZE);
		memcpy(temp, (char*)(pDataEntry + 1), ntohs(pDataEntry->ResponEntry.DataLen));
		this->DecodeData(pack, temp, DnsData.Answer, &DataLen);
		this->m_Additional.push_back(DnsData);
		pData = (char*)(pDataEntry + 1) + ntohs(pDataEntry->ResponEntry.DataLen);
	}
	*/

	delete[] temp;
	return true;
}

unsigned long LDNS::GetIpFromDns(const char * Host, unsigned long TimeOut)
{

	if (this->Query(0x9527, Host, LDNS_TYPE_A,TimeOut))
	{
		for (unsigned i = 0; i < this->m_Answer.size(); i++)
		{
			if (ntohs(this->m_Answer[i].Entry.ResponEntry.Type) == LDNS_TYPE_A)
			{
				return *((unsigned long *)(this->m_Answer[i].Answer));
			}
		}
		
		
	}		
	return 0;	

}

char * LDNS::GetHostFromDns(const char * strIp, unsigned long TimeOut)
{
	if (this->Query(0x9527, strIp, 12,TimeOut))
	{
		for (unsigned i = 0; i < this->m_Answer.size(); i++)
		{
			if (ntohs(this->m_Answer[i].Entry.ResponEntry.Type) == 12)
			{
				return this->m_Answer[i].Answer;
			}
		}
		
	}
	return NULL;

}

bool LDNS::Query(unsigned short SessionId, const char * Params, unsigned short Type, unsigned long TimeOut)
{
	unsigned long DataSize = 0;
	char* QueryPack = this->EncodePack(SessionId,Params,Type,&DataSize);

	if (QueryPack == NULL) return false;

	if (!this->GetLocalDNSList()) return false;


	SOCKET HostSock = socket(PF_INET,SOCK_DGRAM, IPPROTO_UDP);

	if (HostSock == INVALID_SOCKET) return false;

	bool bBroadcast = true;
	int nRet = setsockopt(HostSock, SOL_SOCKET, SO_BROADCAST, (char*)&bBroadcast, sizeof(bool));
	if (SOCKET_ERROR == nRet) return false;

	int nNetTimeout = TimeOut;
	setsockopt(HostSock, SOL_SOCKET, SO_RCVTIMEO, (char*)&nNetTimeout, sizeof(int));
	setsockopt(HostSock, SOL_SOCKET, SO_SNDTIMEO, (char*)&nNetTimeout, sizeof(int));

	/*
	sockaddr_in HostAddr;
	HostAddr.sin_family = AF_INET;
	HostAddr.sin_addr.s_addr = htonl(INADDR_ANY); //任何地址
	HostAddr.sin_port = htons(LDNS_PORT);
	//进行监听端口的绑定
	if (bind(HostSock, (sockaddr*)&HostAddr, sizeof(HostAddr)) != 0)
	{
		closesocket(HostSock);
		return false;
	}
	*/
	sockaddr_in Dest;
	Dest.sin_family = AF_INET;
	Dest.sin_port = htons(LDNS_PORT);
	unsigned long DestIp;
	int Ret = 0;
	unsigned Try = LDNS_TRY_TIMES;
	char Buf[512] = {0};
	sockaddr_in DnsAddr;
	int DnsAddrLen = sizeof(DnsAddr);
	DWORD dwerro = 0;
	for (unsigned i =0 ; i <this->m_DnsVector.size() ; i++)
	{
		if (inet_pton(AF_INET, this->m_DnsVector[i].szIp, &DestIp) < 1) continue;

		Dest.sin_addr.s_addr = DestIp;

		Ret = sendto(HostSock,QueryPack,DataSize,0,(sockaddr*)&Dest,sizeof(sockaddr_in));

		if (Ret = DataSize)
		{
			while (Try>0)
			{
				Ret = recvfrom(HostSock,Buf,sizeof(Buf)-1,0,(sockaddr*)&DnsAddr,&DnsAddrLen);
				if (Ret <= 0) break;
				if (this->DecodePack(Buf, SessionId))
				{
						closesocket(HostSock);
						return true;
				}
		
				Try--;
			}
			
		}

	}

	closesocket(HostSock);
	return false;
}

bool LDNS::GetLocalDNSList()
{
	return this->GetLocalDNSList(this->m_DnsVector);
}

bool LDNS::DecodeData(char * pack, char * pData, char *pBuf, unsigned long * pDataLen)
{
	unsigned long DataOffSet = 0;
	unsigned long DataLen=0;
	unsigned long ApendLen = 0;

	if (pBuf == NULL) return false;
	
	if ((*pData & 0xc0) == 0)  //最高两位不是1代表不是指针
	{
		if ((unsigned short)(*pData) > strlen(pData + 1)) return false;
		DataLen = strlen(pData);
		if (DataLen > LDNS_MAXDATA_SIZE-1) return false;
		if(DataLen>0)
		{
			//还原参数
			char *p = new char[LDNS_MAXDATA_SIZE];
			if (p == NULL)  return false;
			memset(p,0,LDNS_MAXDATA_SIZE);
			memcpy(pBuf, pData + 1, DataLen - 1);
			memcpy(p, pData+1 , DataLen-1);
			unsigned short a = (unsigned short) *pData,  b;
			while (p[a]!=0)
			{
				if ((p[a] & 0xc0) == 0)
				{
					b = (unsigned short)p[a];
					pBuf[a] = 0x2e;
					a += b+1;
				}
				else
				{
					DataOffSet= ntohs(*(unsigned short*)(&p[a])) & 0x3fff;
					pBuf[a + ApendLen] = 0x2e;
					if (pack + DataOffSet == pData)
					{
						ApendLen = DataLen - 1;
						memcpy(&pBuf[a + 1 + ApendLen], pData + 1, DataLen - 1);
						break;
					}
					
					this->DecodeData(pack, pack + DataOffSet,&pBuf[a+1+ApendLen],&ApendLen);
					a += 2;
				}
					
			}
			delete[] p;
		}

	}
	else  //指针形式
	{
		DataOffSet = ntohs(*(unsigned short*)(pData)) & 0x3fff; //得到数据偏移值
		this->DecodeData(pack, pack + DataOffSet,pBuf,&ApendLen);

	}
	*pDataLen = DataLen+ ApendLen-1;

	return true;
}


