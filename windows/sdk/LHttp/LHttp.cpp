#include "stdafx.h"
#include "LHttp.h"




LHttp::LHttp()
{
	this->Respon = LHttpRespon();

}


LHttp::~LHttp()
{
	
}

LHttpRespon* LHttp::Get(LHttpRequest & Request, LPCTSTR lpTempPath)
{
	
	LClient* pClient = LClient::Create(1);
	if (pClient == NULL) return NULL;

	char* buf = new char[LHTTP_MAX_HEADER_SIZE];
	if (buf == NULL){ delete pClient;return NULL;}

	memset(buf,0,LHTTP_MAX_HEADER_SIZE);
	LSESSION* pSession = pClient->OpenSession(Request.Host.c_str(),Request.Port);
	if (pSession == NULL){ delete pClient; delete[] buf; return NULL;}

	std::string Header = Request.GetHttpHeader(LHttpRequest::HTTP_GET);
	int ret = pClient->Write(pSession,(char*)Header.c_str(),Header.length());
	if (ret<=0){ pClient->CloseSession(pSession);  delete pClient; delete[] buf;return NULL;}

	ret=pClient->Read(pSession,buf, LHTTP_MAX_HEADER_SIZE);
	if (ret < 0){ pClient->CloseSession(pSession);  delete pClient; delete[] buf; return NULL;}

	if (this->Respon.Parse(buf, ret))
	{

		if (this->Respon.HttpCode == "302")
		{
			Request.SetUrl(this->Respon.Location);
			this->Get(Request,lpTempPath);
		}
		else
		{
			unsigned long recved = ret - this->Respon.Header.size() - 4;
			if (lpTempPath == NULL)
			{
				//内存缓存区
				if (this->Respon.Length <= (unsigned long)ret) return &(this->Respon);
				char *pContent = new char[this->Respon.ContentLength + 1];
				if (pContent)
				{
					memset(pContent, 0, this->Respon.ContentLength + 1);

					memcpy(pContent, this->Respon.Content, recved);
					ret = pClient->Read(pSession, pContent + recved, this->Respon.ContentLength);
					delete[]buf;
					this->Respon.Content = pContent;
					return &(this->Respon);
				}

			}
			else
			{

				HANDLE hFile = pClient->CreateTemp(lpTempPath);
				if (hFile)
				{
					unsigned long ulWrite = 0;
					WriteFile(hFile, this->Respon.Content, recved, &ulWrite, NULL);
					while (recved<this->Respon.ContentLength)
					{
						ret = pClient->Read(pSession, buf, LHTTP_MAX_HEADER_SIZE);
						if (ret <= 0) break;
						recved += ret;
						WriteFile(hFile, buf, ret, &ulWrite, NULL);
					}
					delete[] buf;
					this->Respon.Content = NULL;
					CloseHandle(hFile);
					return &(this->Respon);
				}

			}
		}

		

	}

	pClient->CloseSession(pSession);  delete pClient; delete[] buf;
	return NULL;
}
