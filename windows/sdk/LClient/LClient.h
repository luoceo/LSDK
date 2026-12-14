
//
#ifndef __LCLIENT_H__
#define __LCLIENT_H__
#endif // !__LCLIENT_H__

#ifndef __LK_H__
#include "../LK.h"
#endif


class LClient
{
public:
	 LClient();
	~LClient();

public:

    static LClient* Create(unsigned long un_max_session);

	LSESSION*  OpenSession(const char* host,unsigned short wPort,unsigned long ulTimeOut=LK_NETWORKE_TIMEOUT);             //打开一个TCP网络会话，成功返回会话指针，失败返回NULL

	unsigned long Read(LSESSION* pSession,char**pBuf);       //从一个打开的TCP网络会话读取数据，返回实际读取的长度，发生错误是返回SOCKET_ERROR(-1)

	unsigned long Write(LSESSION* pSession,char*pBuf, unsigned long dwWriteSize);     //从一个打开的TCP网络会话发送数据，

	///unsigned long LoadFile(LSESSION* pSession,const TCHAR* FilePath,char*pBuf,DWORD* pdwBufSize); //从一个打开的TCP网络会话下载文件到内存， 成功返回下载的长度，失败返回0

	//unsigned long LoadFile(LSESSION* pSession,const TCHAR* FilePath,const TCHAR* pTempFilePath);      //从一个打开的TCP网络会话下载文件到本地文件，如果未指定文件全路径，将默认为可执行文件所在目录,成功返回下载的长度，失败返回0

	void CloseSession(LSESSION* pSession);                               //关闭一个网络会话，

	HANDLE CreateTemp(const TCHAR* pTempFilePath);

private:


	//unsigned long CheckSum(unsigned char*buf, unsigned long size);  //计算校验和

	//void  Encrpyt(unsigned char*buf, unsigned long size);           //对称无密钥加解密

public:

	LPool<LSESSION>* m_SessionPool;


};



