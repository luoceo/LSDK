#include "StdAfx.h"
#include <time.h>

#include<iostream>
#include "LServer.h"
using namespace std;
unsigned int __stdcall LServer:: ThreadStartProc( LPVOID lpParam )
{

	LServer* pServer=(LServer*)lpParam;
	return pServer->ServerProc();

}

//

LServer::LServer(void)
{
	this->m_BufferPool=NULL;
	this->m_SessionPool=NULL;
	this->m_hIocp=INVALID_HANDLE_VALUE;
	this->m_WorkThread=0;
	this->m_Listener=INVALID_SOCKET;
}


LServer::~LServer(void)
{
	if(this->m_SessionPool)
	{
	   delete this->m_SessionPool;
	}

	if(this->m_BufferPool)
	{
	   delete this->m_BufferPool;
	}
	
	if(this->m_Listener!=INVALID_SOCKET)
	{
	  closesocket(m_Listener);
	}

	if(this->m_hIocp!=INVALID_HANDLE_VALUE)
	{
	   CloseHandle(this->m_hIocp);
	}

}


LServer* LServer::Create( unsigned long max_session_num )
{

	LServer*pServer=new LServer();
	if(pServer==NULL)  return NULL;
	DWORD dwSessionPoolSize=max_session_num*sizeof(LPoolUnit<LSRV_SESSION>);
	DWORD dwBufferPoolSize=max_session_num*sizeof(LPoolUnit<LSRV_BUFFER>);
	LPool<LSRV_SESSION>* pSessionPool=LPool<LSRV_SESSION>::Create(dwSessionPoolSize);
	if(pSessionPool==NULL){delete pServer;return NULL;}
	LPool<LSRV_BUFFER>*pBufferPool=LPool<LSRV_BUFFER>::Create(dwBufferPoolSize);
	if(pBufferPool==NULL){delete pSessionPool;delete pServer;return NULL;}
	pServer->m_SessionPool=pSessionPool;
	pServer->m_BufferPool=pBufferPool;
	return pServer;

}


BOOL LServer::Init( WORD wPort,const char*strHost/*=NULL*/ )
{
	//初始化Winsock库
	WSADATA wsaData;
	WORD version=MAKEWORD(2,2);
	int Er=WSAStartup(version,&wsaData);
	if(Er!=0) return FALSE;

	sprintf_s(this->m_ServerInfo.SockVersion,"%d.%d",WORD_L(wsaData.wHighVersion),WORD_H(wsaData.wHighVersion));//高位字节为次版本，低位字节为主版本号
	//CPUNUM
	_SYSTEM_INFO sysinfo;
	GetSystemInfo(&sysinfo);
	this->m_ServerInfo.dwCpuNum=sysinfo.dwNumberOfProcessors;
	if(this->m_ServerInfo.dwCpuNum==0) return FALSE;
	this->m_ServerInfo.dwPort=wPort;
	if (strHost == NULL)
	{
		this->m_ServerInfo.Ip.dwIP = htonl(INADDR_ANY);
	}
	else
	{
		if (inet_pton(AF_INET, strHost, &(this->m_ServerInfo.Ip.dwIP)) < 1) return FALSE;
		
	}

	return TRUE;

}

BOOL LServer::Start()
{

	//1、创建完成端口

	this->m_hIocp=CreateIoCompletionPort(INVALID_HANDLE_VALUE,NULL,0,0);
	if(m_hIocp==INVALID_HANDLE_VALUE) return FALSE;

	//2、创建监听套接字

	this->m_Listener=WSASocket(AF_INET, SOCK_STREAM, IPPROTO_TCP, NULL, 0, WSA_FLAG_OVERLAPPED);

	if (this->m_Listener == SOCKET_ERROR) {CloseHandle(this->m_hIocp);return FALSE;}
	if(!this->Attache(this->m_Listener,this->m_Listener))
	{
		closesocket(this->m_Listener);
		CloseHandle(this->m_hIocp);
		return FALSE;

	}

	//3、将监听套接字与端口和IP绑定并置于监听状态

	sockaddr_in hostAddr;  
	hostAddr.sin_family = AF_INET;  
	hostAddr.sin_port = htons((WORD)this->m_ServerInfo.dwPort);//转换成网络字节序  
	hostAddr.sin_addr.s_addr = this->m_ServerInfo.Ip.dwIP;
	int Er = bind(this->m_Listener, (struct sockaddr*)&hostAddr, sizeof(sockaddr));  
	if (Er != 0)  
	{  
		closesocket(this->m_Listener);
		CloseHandle(this->m_hIocp);
		return FALSE;  
	}  

	Er =listen(this->m_Listener, SOMAXCONN);  
	if (Er != 0)  
	{    
		closesocket(this->m_Listener);
		CloseHandle(this->m_hIocp);
		return FALSE; 
	}  


	//4、加载msw库函数

	//动态载入acceptex和GetAcceptExAddrs函数

	GUID GuidAcceptEx = WSAID_ACCEPTEX;        // GUID，这个是识别AcceptEx函数必须的  
	GUID GuidGetAcceptExAddr=WSAID_GETACCEPTEXSOCKADDRS;
	DWORD dwBytes = 0;    

	int erro=WSAIoctl(  
		m_Listener,   
		SIO_GET_EXTENSION_FUNCTION_POINTER,   
		&GuidAcceptEx,   
		sizeof(GuidAcceptEx),   
		&this->Accept,   
		sizeof(this->Accept),   
		&dwBytes,   
		NULL,   
		NULL);  

	erro=WSAIoctl(  
		m_Listener,   
		SIO_GET_EXTENSION_FUNCTION_POINTER,   
		&GuidGetAcceptExAddr,   
		sizeof(GuidGetAcceptExAddr),   
		&this->GetClientAddr,   
		sizeof(this->GetClientAddr),   
		&dwBytes,   
		NULL,   
		NULL); 


	if(erro==SOCKET_ERROR)
	{

		closesocket(this->m_Listener);
		CloseHandle(this->m_hIocp);
		return FALSE;
	}

	//5、启动工作线程
	CreateWorkThread(LServer::ThreadStartProc);
	//投递连接等待
	this->PostAccept(CS_FIRST_ACCEPT);
	this->m_ServerInfo.StartTime=time(NULL);

	return TRUE;


}

void LServer::Quit()
{

	while (this->m_WorkThread != 0)
	{
		PostQueuedCompletionStatus(this->m_hIocp, 0, IOCPKEY_QUIT, NULL);
		Sleep(100);
	}

	LSRV_SESSION* pSession = NULL;
	for (unsigned i = 0; i < this->m_SessionPool->Size(); i++)
	{
		pSession = (*(this->m_SessionPool))[i];
		shutdown(pSession->o_Session.Socket, SD_BOTH);
		closesocket(pSession->o_Session.Socket);
	}


}

void LServer::CloseSession(LSRV_SESSION* pSession)
{
	if (pSession) closesocket(pSession->o_Session.Socket);
	this->FreeSession(pSession);

}

LSRV_INFO* LServer::ServerInfo()
{
	return &this->m_ServerInfo;
}

int LServer::CurrentWorkerNum()
{
	return this->m_WorkThread;
}

void LServer::PostAccept(DWORD dwNum)
{

	SOCKET sClient = INVALID_SOCKET;
	DWORD dwBytes = 0;

	LSRV_SESSION*  pSession = NULL;

	for (DWORD i = 0; i < dwNum; i++)
	{
		if (sClient == INVALID_SOCKET)
		{
			sClient = WSASocket(AF_INET, SOCK_STREAM, IPPROTO_TCP, NULL, 0, WSA_FLAG_OVERLAPPED);
			if (sClient == INVALID_SOCKET)
			{
				continue;
			}
		}

		pSession = this->m_SessionPool->NewUnit();
		if (pSession == NULL) continue;
		pSession->o_wsabuf.len = 64;
		pSession->o_wsabuf.buf = pSession->o_extention;
		
		//
		pSession->o_Session.Socket = sClient;
		pSession->o_time = 0;
		pSession->o_Session.Sessionid = 0;
		pSession->o_IoKey = IOCPKEY_ACCEPT;
		pSession->o_userbuf = NULL;
		pSession->o_userdatalen = 0;
		pSession->o_translate = 0;
		//发起连接等待

		this->Accept(this->m_Listener, sClient, pSession->o_wsabuf.buf, 0, sizeof(SOCKADDR_IN) + 16, sizeof(SOCKADDR_IN) + 16, &dwBytes, (OVERLAPPED*)pSession);

		sClient = INVALID_SOCKET;


	}

}

int LServer::PostRecv(LSRV_SESSION* pSession, bool bReuse)
{
	LSRV_SESSION*cSession = pSession;
	if (!bReuse)
	{
		cSession = this->cloneSession(pSession);
	}
	else
	{
		this->ReUseSession(cSession);
	}
	if (cSession == NULL) return -1;
	cSession->o_IoKey = IOCPKEY_READ;
	DWORD dwBytes = 0;
	DWORD dwFlags = 0;
	DWORD ret=::WSARecv(cSession->o_Session.Socket, &pSession->o_wsabuf, 1, &dwBytes, &dwFlags, (LPWSAOVERLAPPED)cSession, NULL);
	DWORD erro = GetLastError();
	if (ret!=ERROR_SUCCESS&&erro != WSA_IO_PENDING) return -1;
	return 0;

}

int LServer::PostSend(LSRV_SESSION* pSession, char*buf, int datalen,bool bReuse)
{
	if (datalen == 0) return -1;
	char*temp = new char[datalen];
	if (temp == NULL) return -1;
	LSRV_SESSION*cSession = pSession;
	if (!bReuse)
	{
		cSession= this->cloneSession(pSession);
	}
	else
	{
		this->ReUseSession(cSession);
	}
	
	if (cSession == NULL)
	{
		delete[] temp;
		return -1;
	}
	memset(temp,0,datalen);
	memcpy(temp,buf,datalen);
	int ret = this->Send(cSession,temp,datalen);
	if (ret == 0) return -1;
	return 0;

}

BOOL LServer::Attache( SOCKET s,ULONG_PTR CompletionKey )
{
	if(this->m_hIocp==NULL) return FALSE;
	HANDLE iocp=CreateIoCompletionPort((HANDLE)s,this->m_hIocp,CompletionKey,0);
	return (this->m_hIocp==iocp);
}

void LServer::CreateWorkThread( LTHREAD_MAIN lpThreadProc )
{

	int th_num=this->m_ServerInfo.dwCpuNum *2;
	DWORD tid=-1;
	HANDLE hthread=NULL;
	for(int i=0;i<th_num;i++)
	{
		hthread=LThreadEx(NULL,0,lpThreadProc,this,NULL,&tid);
		if(hthread!=NULL)
		{
			this->m_WorkThread+=1;

		}
	}


}

void LServer::ReUseSession( LSRV_SESSION* pSession )
{
	memset(pSession->o_wsabuf.buf, 0, pSession->o_wsabuf.len);
	memset(&pSession->o_o,0,sizeof(OVERLAPPED));
	pSession->o_translate = 0;
	pSession->o_userbuf = NULL;
	pSession->o_userdatalen = 0;
}

LSRV_SESSION* LServer::cloneSession(LSRV_SESSION* pSession)
{
	LSRV_SESSION* cSession = this->m_SessionPool->NewUnit();
	if (cSession == NULL) return NULL;
	*cSession = *pSession;
	memset(&cSession->o_o,0,sizeof(OVERLAPPED));
	cSession->o_wsabuf.len = NET_IO_BUFSIZE;
	cSession->o_wsabuf.buf = (char*)(this->m_BufferPool->NewUnit());
	if (cSession->o_wsabuf.buf == NULL)
	{
		this->m_SessionPool->ReSetUnit(cSession);
		return NULL;
	}
	return cSession;
	

}

void LServer::FreeSession(LSRV_SESSION* pSession)
{
	if (pSession == NULL) return;
	if (pSession->o_wsabuf.buf != NULL)
	{
		this->m_BufferPool->ReSetUnit(pSession->o_wsabuf.buf);
	}

	this->m_SessionPool->ReSetUnit(pSession);

}

int LServer::Recv(LSRV_SESSION*pSession, char*buf, int buflen)
{
	LNETPACK* pack = (LNETPACK*)(pSession->o_wsabuf.buf);
	if (pack->ulFlag!=LNET_IOPACK_FLAG) return 0; //验证包头
	if (pack->ulDataSize > (unsigned long)buflen && buf!=NULL)  return  0; //验证缓冲区是否足够
	int hl = sizeof(LNETPACK) - sizeof(unsigned long);
	if (pack->ulDataSize < pack->ulBufSize) return 0;
	unsigned long from = pack->ulRecved;
	unsigned long userdatalen = pack->ulDataSize;
	unsigned long translate = pack->ulBufSize;
	char* temp = buf;
	if (temp == NULL)
	{
		temp = new char[userdatalen+1];
		if (temp == NULL) return 0;
		memset(temp, 0, userdatalen+1);
		from = 0;
	}
	memcpy(temp + from, pack->Buf, translate);
	pSession->o_userbuf = temp;
	pSession->o_userdatalen = userdatalen;
	pSession->o_translate = translate + from;
	return userdatalen-pSession->o_translate; 

}

int LServer::Send(LSRV_SESSION*pSession, char* buf, int datalen, int from)
{
	if (from >= datalen) return 0;
	if (buf == NULL) return 0;
	this->ReUseSession(pSession);
	pSession->o_IoKey = IOCPKEY_WRITE;
	int hl = sizeof(LNETPACK) - sizeof(unsigned long);
	int len = datalen - from;
	if ((len+hl) > NET_IO_BUFSIZE) len = NET_IO_BUFSIZE-hl;
	LNETPACK *pack = (LNETPACK*)pSession->o_wsabuf.buf;
	pack->ulFlag = LNET_IOPACK_FLAG;
	pack->ulAction = LNET_ACTION_REQ;
	pack->ulDataSize = datalen;
	pack->ulBufSize = len;
	pack->ulRecved = from;
	//
	memcpy(pack->Buf, buf + from, len);
	pSession->o_wsabuf.len = len + hl;
	pSession->o_translate = from + len;
	pSession->o_userbuf = buf;
	pSession->o_userdatalen = datalen;
	
	DWORD dwBytes = 0;
	DWORD ret = ::WSASend(pSession->o_Session.Socket, &pSession->o_wsabuf, 1, &dwBytes, 0, (LPWSAOVERLAPPED)pSession, NULL);
	DWORD erro = GetLastError();
	if (ret!=ERROR_SUCCESS && erro != WSA_IO_PENDING) return 0;
	return len;

}


/**
unsigned long LServer::CheckSum(unsigned char*buf, unsigned long size)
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

void  LServer::Encrpyt(unsigned char*buf, unsigned long size)
{
	unsigned char* T = buf;
	for (unsigned i = 0; i < size; i++)
	{

		T[i] = (T[i] > 0 && T[i] < 255) ? (T[i] ^ 255) : T[i];

	}

}
*/

void LServer::_OnAccepted(LSRV_SESSION* pSession)
{
	int s_len, c_len;
	DWORD dwBytes = 0;
	DWORD dwFlages = 0;
	sockaddr_in*  s_paddr = NULL;
	sockaddr_in*  c_paddr = NULL;
	//获取客户端地址信息到与套接字关联的overlappedplus结构中
	this->GetClientAddr(pSession->o_wsabuf.buf, 0, sizeof(SOCKADDR_IN) + 16, sizeof(SOCKADDR_IN) + 16, (LPSOCKADDR*)(&s_paddr), &s_len, (LPSOCKADDR*)(&c_paddr), &c_len);
	SOCKET sClient = pSession->o_Session.Socket;
	pSession->o_Session.Sc_ip.dwIP = c_paddr->sin_addr.s_addr;
	pSession->o_Session.dwScPort = ntohs(c_paddr->sin_port);
	pSession->o_time = time(NULL);
	pSession->o_Session.Sessionid = pSession->o_time;
	//
	this->Attache(sClient, sClient);
	this->OnAccepted(pSession);
	this->PostRecv(pSession,true);//建立连接后便立即准备好接收数据
	this->PostAccept(1);
	
}

void LServer::_OnRecved(LSRV_SESSION*pSession)
{
	int ret = 0;
	if (pSession->o_userbuf == NULL)
	{
		ret = this->Recv(pSession);
	}
	else if(pSession->o_translate<pSession->o_userdatalen)
	{
		ret = this->Recv(pSession,(char*)pSession->o_userbuf,pSession->o_userdatalen);
	}
	
	if (ret == 0)
	{
		this->OnRecved(pSession,(char*)pSession->o_userbuf,pSession->o_translate);
		return;
	}
	//数据未接收完继续接收
	memset(pSession->o_wsabuf.buf,0,pSession->o_wsabuf.len);
	memset(&pSession->o_o, 0, sizeof(OVERLAPPED));
	DWORD dwBytes = 0;
	DWORD dwFlags = 0;
	ret = ::WSARecv(pSession->o_Session.Socket, &pSession->o_wsabuf, 1, &dwBytes, &dwFlags, (LPWSAOVERLAPPED)pSession, NULL);
	DWORD erro = GetLastError();
	if (ret != ERROR_SUCCESS && erro != WSA_IO_PENDING)
	{
		this->OnRecved(pSession, (char*)pSession->o_userbuf, pSession->o_translate);
		return;
	}


}

void LServer::_OnSended(LSRV_SESSION* pSession)
{
	char* buf = (char*)pSession->o_userbuf;
	if (buf == NULL) return;
	int  datalen = pSession->o_userdatalen;
	int  from = pSession->o_translate;
	if (from >= datalen)
	{
		this->OnSended(pSession);
		return;
	}
	
	int ret= this->Send(pSession,buf,datalen,from);
	if (ret==0)
	{
		pSession->o_userbuf = buf;
		pSession->o_userdatalen = datalen;
		pSession->o_translate = from;
		this->OnSended(pSession);
	}

}

void LServer::_OnDisconnected(LSRV_SESSION* pSession)
{
	
	this->OnDisconnected(pSession);
	closesocket(pSession->o_Session.Socket);
	this->m_BufferPool->ReSetUnit(pSession->o_wsabuf.buf);
	this->m_SessionPool->ReSetUnit(pSession);

}

void LServer::_OnTimeOut()
{
	this->OnTimeOut();

}

void LServer::_OnWorkThreadStart(int tid)
{
	this->OnWorkThreadStart(tid);
}

void LServer::_OnWorkThreadExit(int tid)
{
	this->OnWorkThreadExit(tid);

}


unsigned int LServer::ServerProc()
{

	DWORD tid=GetCurrentThreadId();
	//线程启动响应
	this->_OnWorkThreadStart(tid);
	
	DWORD dwNumBytes;
	ULONG_PTR CompletionKey;
	LSRV_SESSION* pSession=NULL;
	BOOL bOk=TRUE;

	//

	DWORD dwBytes=0;
	DWORD dwFlags=0;
	DWORD erro;

	do 
	{
		bOk=GetQueuedCompletionStatus(this->m_hIocp,&dwNumBytes,&CompletionKey,(LPOVERLAPPED*)(&pSession),INFINITE);

		erro=GetLastError();
		if(bOk&&pSession)
		{
			
			switch(pSession->o_IoKey)
			{
			case IOCPKEY_ACCEPT://连接完成：获取客户端地址信息，并投放异步读取请求

				this->_OnAccepted(pSession);
				break;

			case IOCPKEY_READ://读取完成

				this->_OnRecved(pSession);
				break;

			case IOCPKEY_WRITE://发送完成

				this->_OnSended(pSession);
				break;

			case IOCPKEY_SHUTDWON://客户端断开



				break;


			}


		}else{

			if(pSession)
			{
				this->_OnDisconnected(pSession);

			}else{
				if(erro==WAIT_TIMEOUT)
				{
					this->_OnTimeOut();

				}else{

					this->m_WorkThread-=1;
					tid = GetCurrentThreadId();
					this->_OnWorkThreadExit(tid);

					return 0;

				}
			}

		}




	} while (1);


	return 0;


}

void LServer::OnAccepted(LSRV_SESSION* pSession)
{
	DWORD tid = GetCurrentThreadId();
	char strip[32] = { 0 };
	sprintf_s(strip, "%u.%u.%u.%u", pSession->o_Session.Sc_ip.cIP1, pSession->o_Session.Sc_ip.cIP2, pSession->o_Session.Sc_ip.cIP3, pSession->o_Session.Sc_ip.cIP4);
	cout << "TID: " << tid << "--Client：" << strip << "  Port：" << pSession->o_Session.dwScPort << endl;


}

void LServer::OnRecved(LSRV_SESSION* pSession, char*buf, int datasize)
{
	//为了提高服务器的并发处理量，以及对buf使用的不确定性，在这里进行相应处理后需要自己手动释放buf(delete[] buf)，不然会造成内存泄漏
	DWORD tid = GetCurrentThreadId();
	char strip[32] = { 0 };
	sprintf_s(strip, "%u.%u.%u.%u", pSession->o_Session.Sc_ip.cIP1, pSession->o_Session.Sc_ip.cIP2, pSession->o_Session.Sc_ip.cIP3, pSession->o_Session.Sc_ip.cIP4);
	cout << "TID:" << tid << "-接收到客户端" << strip << "消息长度：" << datasize << endl;
	char temp[64] = { 0 };
	sprintf_s(temp, 64, "%s", "收到消息");
	this->PostRecv(pSession,true);
	this->PostSend(pSession,temp,(int)strlen(temp));
	delete[] buf;

}

 void LServer::OnSended(LSRV_SESSION* pSession)
{
	 DWORD tid = GetCurrentThreadId();
	 cout << "TID:" << tid << "-发送消息完成，" << "消息长度：" << pSession->o_userdatalen << endl;
	 this->FreeSession(pSession);
}

 void LServer::OnDisconnected(LSRV_SESSION* pSession)
 {
 
	 DWORD tid = GetCurrentThreadId();
	 char strip[32] = { 0 };
	 sprintf_s(strip, "%u.%u.%u.%u", pSession->o_Session.Sc_ip.cIP1, pSession->o_Session.Sc_ip.cIP2, pSession->o_Session.Sc_ip.cIP3, pSession->o_Session.Sc_ip.cIP4);
	 cout << "客户端:" << strip << " 端口：" << pSession->o_Session.dwScPort << "断开连接" << endl;
 
 }

 void LServer::OnTimeOut()
 {
 
	 cout << "wait timeout.." << endl;
 }

 void LServer::OnWorkThreadStart(int tid)
 {
	 cout << "工作线程TID: " << tid << "  启动..." << endl;
 }

 void LServer::OnWorkThreadExit(int tid)
 {
 
	 cout << "工作线程TID: " << tid << "  退出" << endl;
 
 }