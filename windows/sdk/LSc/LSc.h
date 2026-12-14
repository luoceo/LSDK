//服务管理器
#pragma once

#ifndef __LSC_H__
#define __LSC_H__
#endif

#ifndef __LENV_H__
#include "../LEnv/LEnv.h"
#endif

class LSc
{
public:
	LSc(void);
	~LSc(void);

public:

	//通过SCMgr创建服务
	BOOL Create(LPCTSTR lpScName,LPCTSTR lpDisplayName,DWORD dwAccess,DWORD dwType,DWORD dwStart,DWORD dwErrorCtr,LPCTSTR lpImagePath,LPCTSTR lpDepend, BOOL bStart=FALSE);

	//通过写注册表创建服务
	void CreateByReg(LPCTSTR lpScName,LPCTSTR lpDisplayName,DWORD dwType,DWORD dwStart,DWORD dwErrorCtr,LPCTSTR lpImagePath,LPCTSTR lpDepend,LPCTSTR lpDescription);

	//删除
	BOOL Delete(LPCTSTR lpScName);

	BOOL Start(LPCTSTR lpScName,DWORD dwArgNum=0,LPCTSTR* lpStrArgVectors=NULL);

	BOOL Stop(LPCTSTR lpScName);

};

