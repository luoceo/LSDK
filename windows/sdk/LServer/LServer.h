
#pragma once

#define __HZC_SERVER_H__
#ifndef _WS2TCPIP_H_
#include <Ws2tcpip.h>
#pragma comment(lib,"ws2_32")
#endif
#ifndef _MSWSOCK_
#include <MSWSock.h>
#pragma comment(lib,"MSWSock")
#endif // !_MSWSOCK_

#ifndef __LK_H__
#include "../LK.h"
#endif




#define  CS_FIRST_ACCEPT   20     //服务器启动时第一次投递的连接等待数


//枚举消息类型：连接、可读、可写、客户端断开、服务器退出
enum IOCPCTR_KEY{IOCPKEY_QUIT=0,IOCPKEY_ACCEPT,IOCPKEY_READ,IOCPKEY_WRITE,IOCPKEY_SHUTDWON};

//struct WSABUF;
//服务端会话结构
typedef struct
{
	OVERLAPPED   o_o;
	DWORD        o_IoKey;
	time_t       o_time;
	LSESSION     o_Session;
	WSABUF       o_wsabuf;
	PVOID        o_userbuf;      //记录用户缓冲区指针，在_onSended()当为NULL时代表响应报，将被过滤掉
	DWORD        o_userdatalen;  //记录用户数据期望总长度
	DWORD        o_translate; // 记录当次操作实际传输的数据量
	char         o_extention[64]; //扩展部分，用于缓存数据包头
}LSRV_SESSION;



//服务器配置结构
typedef struct
{
	time_t StartTime;
	DWORD  dwCpuNum;
	DWORD  dwPort;
	LIP    Ip;
	char   SockVersion[32];

}LSRV_INFO;


class LServer
{
public:
	LServer(void);
	~LServer(void);

public:

	static unsigned int __stdcall  ThreadStartProc(LPVOID lpParam);
	static LServer* Create(unsigned long max_session_num);           //完成会话池和内存池的建立,参数:服务器支持的最大会话数，此参数根据硬件配置决定。

	BOOL Init(WORD wPort,const char*strHost=NULL);                   //服务器初始化

	BOOL Start();                                                    //启动服务

	void  Quit();                                                    //服务器退出

	void CloseSession(LSRV_SESSION* pSession);                       //关闭并释放一个链接

public:

	LSRV_INFO* ServerInfo();                                         //获取服务配置信息
	int CurrentWorkerNum();                                          //当前活着工作线程数




public:
	void PostAccept(DWORD dwNum);                               //投递连接等待

	int PostRecv(LSRV_SESSION* pSession, bool bReuse = false); //投递数据接收，成功返回0，失败返回-1,bReuse=true使用克隆会话进行投递，bReuse=false代表使用原会话进行投递
    
	int PostSend(LSRV_SESSION* pSession,char*buf,int datalen,bool bReuse=false);   //投递数据发送，成功返回0，失败返回-1
                                          
private:

	LPFN_ACCEPTEX  Accept;                                   //AcceptEx函数指针
	LPFN_GETACCEPTEXSOCKADDRS GetClientAddr;                 //GetAcceptExSockAddr函数指针
	unsigned int ServerProc();                               //服务器业务过程函数

private:

	BOOL Attache(SOCKET s, ULONG_PTR CompletionKey);    // 将套接字与完成端口关联

	void CreateWorkThread(LTHREAD_MAIN lpThreadProc);  //创建工作线程

	void ReUseSession(LSRV_SESSION* pSession);         //重用会话

	LSRV_SESSION* cloneSession(LSRV_SESSION* pSession); //克隆一个会话

	void FreeSession(LSRV_SESSION* pSession);  //释放一个会话

private:

	int Recv(LSRV_SESSION*pSession, char*buf = NULL, int buflen = 0);                 //接收数据实现方式,返回剩余还需要接收量，如果发送错误，将返回0

	int Send(LSRV_SESSION*pSession, char* buf, int datalen, int from = 0);            //发送数据实现,失败返回0，成功返回当此发送的长度


private:

	//unsigned long CheckSum(unsigned char*buf,unsigned long size);  //计算校验和

	//void  Encrpyt(unsigned char*buf,unsigned long size);           //对称无密钥加解密


private:
	//响应转接
	void _OnAccepted(LSRV_SESSION* pSession);            //处理连接请求业务

	void _OnRecved(LSRV_SESSION*pSession);               //接收数据响应

	void _OnSended(LSRV_SESSION* pSession);              //发送完成响应

	void _OnDisconnected(LSRV_SESSION* pSession);        //断开连接响应

	void _OnTimeOut();                                   //等待超时响应

	void _OnWorkThreadStart(int tid);                    //工作线程启动响应

	void _OnWorkThreadExit(int tid);                     //工作线程退出响应


protected:

	//以下为继承后用户需要自定义的处理过程
	virtual void OnAccepted(LSRV_SESSION* pSession);                       //在建立一个连接后自定义响应过程

	virtual void OnRecved(LSRV_SESSION* pSession,char*buf,int datasize);   //一份完整数据片接收完成自定义处理过程

	virtual void OnSended(LSRV_SESSION* pSession);                         //数据发送完成的自定义处理过程

	virtual void OnDisconnected(LSRV_SESSION* pSession);                   //连接断开时自定义处理过程

	virtual void OnTimeOut();                                              //当前线程等待超时时的自定义处理过程

	virtual void OnWorkThreadStart(int tid);                               //工作线程启动时的自定义处理过程

	virtual void OnWorkThreadExit(int tid);                                //工作线程退出时自定义处理过程


private: 

	HANDLE m_hIocp;

	LSRV_INFO m_ServerInfo;

	SOCKET m_Listener;

	int  m_WorkThread;                              //工作线程计数

	LPool<LSRV_SESSION>* m_SessionPool;             //会话池
	LPool<LSRV_BUFFER>* m_BufferPool;

};


//线程驱动函数
