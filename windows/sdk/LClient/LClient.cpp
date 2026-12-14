#include "StdAfx.h"
#ifndef _WS2TCPIP_H_
#include<WS2tcpip.h>
#pragma comment(lib,"Ws2_32.lib")
#endif

#include "../LDNS/LDNS.h"
#include "LClient.h"
#include <time.h>







 LClient::LClient()
{
	 WSADATA wsaData;
	 WORD version = MAKEWORD(2, 2);
	 WSAStartup(version, &wsaData);
	 this->m_SessionPool=NULL;
}

 LClient::~LClient()
{
   WSACleanup();
	if(this->m_SessionPool)
	{
		delete this->m_SessionPool;
	}

	this->m_SessionPool=NULL;
}

 LClient* LClient::Create( unsigned long un_max_session )
 {

	 LClient* pClient=new LClient();

	 if(pClient==NULL) return NULL;

	 pClient->m_SessionPool=LPool<LSESSION>::Create((un_max_session+1)*sizeof(LPoolUnit<LSESSION>));

	 if(pClient->m_SessionPool==NULL)
	 {
		 delete pClient;

		 return NULL;
	 }


	 return pClient;

 }


 LSESSION* LClient::OpenSession(const char* host, unsigned short wPort, unsigned long ulTimeOut)
 {

	 DWORD addr_ip;
	 unsigned long time_out = ulTimeOut;
	 if(inet_pton(AF_INET,host,&addr_ip)<1)
	 {
		 addr_ip = LDNS().GetIpFromDns(host);
		 if (addr_ip == 0) return NULL;
	 }

	 SOCKET client=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);

	 setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, (char *)&time_out, sizeof(time_out));
	 setsockopt(client, SOL_SOCKET, SO_SNDTIMEO, (char *)&time_out, sizeof(time_out));

	 if(client==INVALID_SOCKET) return NULL;

	 sockaddr_in ServerAddr;
	 ServerAddr.sin_addr.s_addr=addr_ip;
	 ServerAddr.sin_family=AF_INET;
	 ServerAddr.sin_port=htons(wPort);

	 if(connect(client,(sockaddr*)&ServerAddr,sizeof(ServerAddr)))
	 {
		 closesocket(client);
		 return NULL;
	 }
	 LSESSION* pSession=this->m_SessionPool->NewUnit();
	 if(pSession)
	 {
		
		 pSession->Socket=client;
		 pSession->dwSvPort=wPort;
		 pSession->Sv_ip.dwIP=addr_ip;
		 pSession->Sessionid=time(NULL);

		 return pSession;

	 }
	 shutdown(client,SD_BOTH);
	 closesocket(client);
	 return  NULL;

 }


 unsigned long LClient::Read( LSESSION* pSession,char**pBuf )
 {

	 int r = 0, r1 = 0;
	 unsigned long Ret = 0;
	 if (pBuf == NULL) return 0;
	 if (pSession == NULL) return 0;
	 int hl = sizeof(LNETPACK)-sizeof(unsigned long);
	 char *temp = new char[NET_IO_BUFSIZE];
	 if (temp == NULL) return 0;
	 memset(temp,0,NET_IO_BUFSIZE);
	 r = recv(pSession->Socket, temp, NET_IO_BUFSIZE, 0);
	 if (r <= hl) return 0;
	 LNETPACK*pack = (LNETPACK*)temp;
	 if (pack->ulFlag != LNET_IOPACK_FLAG)
	 {
		 delete[] temp;
		 return 0; //验证客户机身份
	 }

	 char* out = new char[pack->ulDataSize+1];
	 if (out == NULL) return 0;
	 memset(out,0,pack->ulDataSize+1);
	 memcpy(out+pack->ulRecved,pack->Buf,r-hl);
	 while ((pack->ulRecved+r-hl)<pack->ulDataSize)
	 {
		 if (pack->ulFlag!=LNET_IOPACK_FLAG) break; //验证客户机身份
		 if (r != NET_IO_BUFSIZE) break;
		 memset(temp, 0, NET_IO_BUFSIZE);
		 r = recv(pSession->Socket, temp, NET_IO_BUFSIZE, 0);
		 if (r <= hl) break;
		 pack= (LNETPACK*)temp;
		 memcpy(out + pack->ulRecved, pack->Buf, r-hl);
	 }
	 Ret = pack->ulRecved + r-hl;
	 delete[]temp;
	 *pBuf = out;
	 return Ret;

 }

 unsigned long LClient::Write( LSESSION* pSession,char*pBuf, unsigned long dwWriteSize )
 {

	 unsigned long Ret=0;
	 int r = 0;
	 if(pBuf==NULL)  return 0;
	 if(pSession==NULL)  return 0;
	 char* buf = new char[NET_IO_BUFSIZE];
	 if (buf == NULL) return 0;
	 memset(buf,0,NET_IO_BUFSIZE);
	 LNETPACK* pack = (LNETPACK*)buf;
	 pack->ulFlag = LNET_IOPACK_FLAG;
	 pack->ulAction = LNET_ACTION_REQ;
	 pack->ulDataSize = dwWriteSize;
	 pack->ulBufSize = 0;
	 pack->ulRecved = 0;
	 int hl = sizeof(LNETPACK) - sizeof(unsigned long);
	 int x = NET_IO_BUFSIZE - hl;
	 int left = dwWriteSize;
	 while (pack->ulRecved<dwWriteSize)
	 {
		 x = NET_IO_BUFSIZE - hl;
		 left = dwWriteSize - pack->ulRecved;
		 if (left < x) x = left;
		 memset(pack->Buf, 0, NET_IO_BUFSIZE - hl);
		 memcpy(pack->Buf,pBuf+pack->ulRecved,x);
		 pack->ulBufSize = x;
		 r= send(pSession->Socket, buf, x+hl, 0);
		 if (r <= hl)  break; 
		 pack->ulRecved += r-hl;
	 }
	 Ret = pack->ulRecved;
	 delete[] buf;
	 return Ret;

 }

 /**
 unsigned long LClient::CheckSum(unsigned char*buf, unsigned long size)
 {
	 unsigned long Ret = 0;
	 unsigned long i;
	 int x = sizeof(unsigned long);
	 for (i = 0; i + x <= size; i += x)
	 {
		 Ret += *(unsigned long *)(buf + i);
	 }
	 if (Ret == 0) Ret = 0x30303030ul;
	 return Ret;

 }

 void  LClient::Encrpyt(unsigned char*buf, unsigned long size)
 {
	 unsigned char* T = buf;
	 for (unsigned i = 0; i < size; i++)
	 {

		 T[i] = (T[i] > 0 && T[i] < 255) ? (T[i] ^ 255) : T[i];

	 }

 }
 */
 /**
 unsigned long LClient::LoadFile( LSESSION* pSession,const TCHAR* FilePath,char*pBuf,DWORD*pdwBufSize )
 {

	 int Ret=0;
	 char*pReqest=NULL;
	 DWORD dwDataSize=0;
	 DWORD dwWriteSize=0;
	 DWORD dwReadSize=0;
	 DWORD ResponHeaderSize=0;
	 LNETPACK* pRequestPack=NULL;
	 char* pRespon=NULL;
	 LNETPACK* pResponHeader=NULL;
	 

	 do 
	 {
		 if (FilePath == NULL || pBuf == NULL) { Ret = 0; break; }
		 dwDataSize=lstrlen(FilePath)*sizeof(TCHAR);
		 if(dwDataSize==0) { Ret = 0; break; }
		 dwWriteSize=sizeof(LNETPACK)+dwDataSize;
		 pReqest=new char[dwWriteSize+2];
		 if(pReqest==NULL) { Ret = 0; break; }
		 memset(pReqest,0,dwWriteSize+2);

		 pRequestPack=(LNETPACK*)pReqest;
		 pRequestPack->dwFlag=NET_IOPACK_FLAG;
		 pRequestPack->dwAction=NET_ACTION_LOAD;
		 pRequestPack->dwRecved=0;
		 pRequestPack->dwBufSize=dwDataSize;
		 memcpy(pRequestPack->Buf,FilePath,dwDataSize);
		 Ret=Write( pSession,pReqest,dwWriteSize);
		 if (Ret == 0) break;

		 //开始等待接收数据
		 ResponHeaderSize=sizeof(LNETPACK);
		 pRespon=new char[ResponHeaderSize+1];
		 if(pRespon==NULL) { Ret = 0; break; }
		 memset(pRespon,0,ResponHeaderSize+1);
		 Ret=Read(pSession,pRespon,ResponHeaderSize);
		 if(Ret==0)  break; 
		 pResponHeader=(LNETPACK*)pRespon;
		 dwReadSize=pResponHeader->dwBufSize;
		 if (dwReadSize > *pdwBufSize) { *pdwBufSize = dwReadSize; Ret = 0; break; }
		 Ret=this->Read(pSession,pBuf,dwReadSize);

	 } while (0);

	 if (pReqest) { delete[]pReqest; pReqest = NULL; }
	 if(pRespon) { delete[]pRespon; pRespon = NULL; }
	 return Ret;

 }

 unsigned long LClient::LoadFile( LSESSION* pSession,const TCHAR* FilePath,const TCHAR* pTempFilePath )
 {

	 unsigned long Ret=0;
	 char* pReqest=NULL;
	 DWORD dwDataSize=0;
	 DWORD dwWriteSize=0;
	 DWORD dwReadSize=0;
	 DWORD dwRecved=0;
	 DWORD dwFileSize=0;
	 DWORD ResponHeaderSize=0;
	 LNETPACK* pRequestPack=NULL;
	 char* pRespon=NULL;
	 LNETPACK* pResponHeader=NULL;
	 char* pTempBuf=NULL;
	 HANDLE hFile=NULL;
	 DWORD dwFileWriteSize=0;

	 do 
	 {
		 if (FilePath == NULL || pTempFilePath == NULL) { Ret = 0; break; }
		 hFile=this->CreateTemp(pTempFilePath);
		 if (hFile == NULL) { Ret = 0; break; }
		 SetFilePointer(hFile, 0, 0, FILE_END);
		 dwFileSize=GetFileSize(hFile,NULL);
		 if(dwFileSize==INVALID_FILE_SIZE) { Ret = 0; break; }
		 //开始网络操作
		 dwDataSize=lstrlen(FilePath)*sizeof(TCHAR);
		 if(dwDataSize==0) { Ret = 0; break; }
		 dwWriteSize=sizeof(LNETPACK)+dwDataSize;
		 pReqest=new char[dwWriteSize+2];
		 if(pReqest==NULL) { Ret = 0; break; }
		 memset(pReqest,0,dwWriteSize+2);
		 pRequestPack=(LNETPACK*)pReqest;
		 pRequestPack->dwFlag=NET_IOPACK_FLAG;
		 pRequestPack->dwAction=NET_ACTION_LOAD;
		 pRequestPack->dwRecved=dwFileSize;
		 pRequestPack->dwBufSize=dwDataSize;
		 memcpy(pRequestPack->Buf,FilePath,dwDataSize);
		 Ret=Write(pSession,pReqest,dwWriteSize);
		 if (Ret == 0) break;
		 //开始等待接收数据

		 ResponHeaderSize=sizeof(LNETPACK);
		 pRespon=new char[ResponHeaderSize+1];
		 if(pRespon==NULL) { Ret = 0; break; }
		 memset(pRespon,0,ResponHeaderSize+1);
		 Ret=Read(pSession,pRespon,ResponHeaderSize);
		 if (Ret == 0) break;
		 pResponHeader=(LNETPACK*)pRespon;
		 dwReadSize=1024*1024;
		 pTempBuf=new char[dwReadSize+2];
		 if(pTempBuf==NULL) { Ret = 0; break; }
		 memset(pTempBuf,0,dwReadSize);

		 Ret = 0;
		 while(Ret<pResponHeader->dwBufSize)
		 {
			 dwRecved =this->Read(pSession,pTempBuf,dwReadSize);
			 if (dwRecved == 0) break;
			 WriteFile(hFile,pTempBuf,Ret,&dwFileWriteSize,NULL);
			 Ret+=dwRecved;

		 }

	 } while (0);

	 if(hFile) { CloseHandle(hFile); hFile=NULL; }

	 if(pReqest){ delete[]pReqest; pReqest=NULL; }
	 
	 if(pRespon) {delete[]pRespon;  pRespon=NULL; }

	 if(pTempBuf) { delete[]pTempBuf; pTempBuf=NULL; }
	 return Ret;

 }
 */
 HANDLE LClient::CreateTemp( const TCHAR* pTempFilePath )
 {

	 DWORD dwTempPathLen=0;
	 DWORD dwFirstAddr=0;
	 DWORD dwLastAddr=0;
	 TCHAR Sign[]=TEXT(":\\");
	 TCHAR TempFileName[MAX_PATH]={0};
	 TCHAR TempDir[MAX_PATH]={0};
	 TCHAR ExeDir[MAX_PATH]={0};
	 TCHAR ExePath[MAX_PATH]={0};
	 TCHAR MemFilePath[MAX_PATH]={0};

	 DWORD TempFileNameLen=0;
	 DWORD TempDirLen=0;
	 DWORD ExeDirLen=0;
	 DWORD i=0;

	 HANDLE hFile=NULL;

	 dwTempPathLen=lstrlen(pTempFilePath);
	 if(dwTempPathLen==0)
	 {
		 return NULL;
	 }

	 dwLastAddr=_tcschr(pTempFilePath,Sign[1])-pTempFilePath;
	 _tcsncpy_s(TempFileName, MAX_PATH,&pTempFilePath[dwLastAddr+1],dwTempPathLen-dwLastAddr-1); //获取文件名

	 if(_tcslen(TempFileName)==0)
	 {
		return NULL;

	 }

	 _tcsncpy_s(TempDir, MAX_PATH,pTempFilePath,dwLastAddr+1);
	 dwFirstAddr=_tcschr(pTempFilePath,Sign[0])-pTempFilePath;
	 if(dwFirstAddr>0)
	 {//绝对路径

		 if(_tcslen(TempDir)==0)
		 {
			return NULL;

		 }

	 }else{//相对路径

		 if(GetModuleFileName(NULL,ExePath,MAX_PATH)<=0)
		 {
			 return NULL;
		 }

		 dwLastAddr=0;
		 dwLastAddr=_tcsrchr(ExePath,Sign[1])-ExePath;
		 if(dwLastAddr==0)
		 {
			 return NULL;

		 }

		 _tcsncpy_s(ExeDir, MAX_PATH,ExePath,dwLastAddr+1);
	 }

	 TempFileNameLen=_tcslen(TempFileName);
	 TempDirLen=_tcslen(TempDir);
	 ExeDirLen=_tcslen(ExeDir);
	 if(ExeDirLen+TempDirLen+TempFileNameLen>=MAX_PATH)
	 {
		 //路径超出长度限制
		 return NULL;
	 }

	 //

	 _tcsncpy_s(MemFilePath,MAX_PATH,ExeDir,ExeDirLen);
	 i=0;
	 while(TempDir[i]!=0)
	 {

		 if(TempDir[i]==Sign[1])
		 {

			 _tcsncpy_s(MemFilePath+ExeDirLen,MAX_PATH-ExeDirLen,TempDir,i);
			 CreateDirectory(MemFilePath,NULL);

		 }

		 i++;
	 }
	 _tcsncpy_s(MemFilePath+ExeDirLen, MAX_PATH - ExeDirLen,TempDir,TempDirLen);
	 _tcsncpy_s(MemFilePath+ExeDirLen+TempDirLen, MAX_PATH - ExeDirLen-TempDirLen,TempFileName,TempFileNameLen);
	 //

	 hFile=CreateFile(MemFilePath,GENERIC_READ|GENERIC_WRITE,FILE_SHARE_READ,NULL,CREATE_ALWAYS,0,NULL);

	 if(hFile==INVALID_HANDLE_VALUE)
	 {
		 return NULL;
	 }

	 return hFile;

 }

 void LClient::CloseSession( LSESSION* pSession)
 {
	 if(pSession==NULL) return;
	 shutdown(pSession->Socket,SD_BOTH);
	 closesocket(pSession->Socket);
	 this->m_SessionPool->ReSetUnit(pSession);
 }
