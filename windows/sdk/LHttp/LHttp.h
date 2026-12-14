#pragma once
#ifndef __LHTTP_H__
#define __LHTTP_H__
#endif // !__LHTTP_H__

#include "../LClient/LClient.h"
#include "LHttpRequest.h"
#include "LHttpRespon.h"
#include <string>
#include <vector>


#define LHTTP_MAX_HEADER_SIZE  256*1024        //定义支持的最大头部长度

class LHttp
{
public:
	LHttp();
	~LHttp();

public:
	
	LHttpRespon* Get(LHttpRequest& Request,LPCTSTR lpTempPath=NULL);

private:


	LHttpRespon Respon;
};

