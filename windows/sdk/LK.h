
#ifndef __LK_H__
#define __LK_H__
#endif // !__LK_H__


#include "LErroCode.h"


/**************************线程创建接口宏*******************************/

#ifndef _INC_PROCESS
#include<process.h>
#endif


typedef unsigned int(__stdcall* LTHREAD_MAIN) (void*);


//使用C++运行库
#define LThread(a,b)     ((void*) _beginthreadex(NULL,0,(LTHREAD_MAIN)a,(void *)b,0,NULL))
#define LThreadEx(psa,cbStack,pfnStartAddr,pvParam, fdwCreate,pdwThreadId)    ((void*) _beginthreadex((void *)(psa),(unsigned)(cbStack),(LTHREAD_MAIN)(pfnStartAddr),(void *)(pvParam),(unsigned)(fdwCreate),(unsigned*)(pdwThreadId)))


/**********************LK数据类型定义****************/

enum LDataType { _undefined = -1, _null, _boolean, _number, _string, _array, _object };


#define HWORD(x)  (unsigned short )((x >> 16) & 0x0FFFF)
#define LWORD(x)  (unsigned short)(x & 0x0FFFF)

//自定义字的高低位字节获取

#define WORD_L(x) ((unsigned char)((unsigned short)(x) & 0x0FF))
#define WORD_H(x) ((unsigned char)((unsigned short)(x>>8) &0x0FF))
/******************网络相关定义********************/

#define LK_NETWORKE_TIMEOUT  2000  //网络操作超时默认2秒

typedef union l_NET_IP
{
	struct {
		unsigned char	cIP1;
		unsigned char	cIP2;
		unsigned char	cIP3;
		unsigned char	cIP4;
	};//IPv4
	unsigned long dwIP;

	struct {
		unsigned short	wIP1;
		unsigned short	wIP2;
		unsigned short	wIP3;
		unsigned short	wIP4;
		unsigned short	wIP5;
		unsigned short	wIP6;
		unsigned short	wIP7;
		unsigned short	wIP8;
	};//IPv6



}LIP;


typedef struct l_NET_SESSION
{

	unsigned long long     Sessionid;       //会话ID
	unsigned long long   Socket;          //套接字
	unsigned long    dwSvPort;        //服务端端口
	unsigned long     dwScPort;        //客户端端口
	LIP        Sv_ip;           //服务端IP
	LIP        Sc_ip;           //客户端IP
	//BYTE       Username[64];    //用户名
	//BYTE       Password[64];    //秘钥


}LSESSION;



/******************网络传输包格式********************/


//Action定义

#define  LNET_IOPACK_FLAG      0xAAAA  //包头标志
#define  LNET_ACTION_REQ       0x0001  //请求
#define  LNET_ACTION_ANSWER    0x0002  //应答
#define  LNET_ACTION_HEART     0xBBBB  //心跳


#define  NET_ACTION_LOGIN     0x0003  //登录
#define  NET_ACTION_LOAD      0x0004  //下载
#define  NET_ACTION_UPLOAD    0x0005  //上传
#define  NET_ACTION_REPORT    0x0006  //上报




//基本TCP
typedef struct l_NET_IOPACK
{
	unsigned long ulFlag;             //网络包识别标志
	unsigned long ulAction;           //请求操作类型 1代表请求，2代表应答
	unsigned long ulDataSize;         //数据总长度
	unsigned long ulRecved;           //已接收长度，即分片传输数据偏移
	unsigned long ulBufSize;          //buf长度
	unsigned char Buf[1];             //buf起始

}LNETPACK;

#define  NET_IO_UNITSIZE  4*1024   //网络传输粒度

#ifndef __LPOOL_H__
#include "LPool/LPool.h"
#endif
