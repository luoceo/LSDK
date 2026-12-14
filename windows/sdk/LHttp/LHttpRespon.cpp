#include "stdafx.h"
#include "LHttpRespon.h"

LHttpRespon::LHttpRespon()
{
	this->Content = NULL;
	this->ContentLength = 0;
	this->Length = 0;
}

LHttpRespon::~LHttpRespon()
{
	if (this->Content) delete[] this->Content;
}

bool LHttpRespon::Parse(char * Respon,unsigned long Size)
{
	unsigned long index = 0;
	char*p = Respon;
	char*pContent = NULL;
	unsigned long HeaderLen = 0;
	char*pField = NULL;
	std::string Temp;

	//获取头部长度
	while (index<Size-1)
	{
		if (memcmp(&p[index],"\r\n\r\n",4)==0)
		{
			HeaderLen = index;
			break;
		}
		index++;
	}
	if (HeaderLen == 0) return false;
	pContent = p + HeaderLen + 4;
	p[index] = 0;
	
	//取第一行进行验证
	index = 0;
	while (index < HeaderLen - 3)
	{
		if (memcmp(&p[index], "\r\n", 2) == 0) break;
		index++;
	}
	if (_memicmp(p, "HTTP/", 5) != 0) return false;
	pField = p + index + 2;

	//解析第一行
	Temp = p;
	index = Temp.find(0x20);
	if (index == std::string::npos) return false;
	this->Version = Temp.substr(0, index);
	Temp = p + index + 1;
	index = Temp.find(0x20);
	if (index == std::string::npos) return false;
	this->HttpCode = Temp.substr(0, index);

	this->Header = p;
	this->Length = Size;
	this->Content = pContent;

	//解析其他头部字段
	*(pContent - 4) = '\r';
	this->GetHeaderField("Accept-Ranges",pField);
	this->GetHeaderField("Age", pField);
	this->GetHeaderField("Allow", pField);
	this->GetHeaderField("Cache-Contorl", pField);
	this->GetHeaderField("Content-Encoding", pField);
	this->GetHeaderField("Content-Language", pField);
	this->GetHeaderField("Content-Location", pField);
	this->GetHeaderField("Content-Md5", pField);
	this->GetHeaderField("Content-Range", pField);
	this->GetHeaderField("Content-Type", pField);
	this->GetHeaderField("Date", pField);
	this->GetHeaderField("ETag", pField);
	this->GetHeaderField("Expires", pField);
	this->GetHeaderField("Last-Modified", pField);
	this->GetHeaderField("Location", pField);
	this->GetHeaderField("Pragma", pField);
	this->GetHeaderField("Proxy-Authenticate", pField);
	this->GetHeaderField("Refresh", pField); 
	this->GetHeaderField("Retry-After", pField);
	this->GetHeaderField("Server", pField);
	this->GetHeaderField("Set-Cookie", pField);
	this->GetHeaderField("Trailer", pField);
	this->GetHeaderField("Transfer-Encoding", pField);
	this->GetHeaderField("Vary", pField);
	this->GetHeaderField("Via", pField);
	this->GetHeaderField("Warning", pField);
	this->GetHeaderField("WWW-Authenticate", pField);
	this->GetHeaderField("Content-Length", pField);

	return true;
}

void LHttpRespon::GetHeaderField(const std::string & Name, char * Buffer)
{
	
	char *a = Buffer;
	char *b = a;
	bool bFind = false;
	while (*b)
	{

		if (_memicmp(Name.c_str(), b, Name.length()) == 0 && _memicmp(b-2, "\r\n", 2)==0)
		{
			b = b + Name.length();
			if (*b == ':') { bFind = true; break; }

		}
		b++;
	}

	if (bFind)
	{
		a = b+1;
		while (*a==0x20)
		{
			a++;
		}
		while (*b)
		{
			if (memcmp(b, "\r\n", 2) == 0) break;
			b++;
		}

		if (b > a)
		{
			*b = 0;
			if (Name == "Accept-Ranges")    { this->AcceptRanges = a; *b = '\r'; return; }
			if (Name == "Age")             { this->Age = a; *b = '\r'; return; }
			if (Name == "Allow")           { this->Allow = a; *b = '\r'; return; }
			if (Name == "Cache-Contorl")    { this->CacheContorl = a; *b = '\r'; return; }
			if (Name == "Content-Encoding") { this->ContentEncoding = a; *b = '\r'; return; }
			if (Name == "Content-Language") { this->ContentLanguage = a; *b = '\r'; return; }
			if (Name == "Content-Location") { this->ContentLocation = a; *b = '\r'; return; }
			if (Name == "Content-Md5")      { this->ContentMd5 = a; *b = '\r'; return; }
			if (Name == "Content-Range")    { this->ContentRange = a; *b = '\r'; return; }
			if (Name == "Content-Type")     { this->ContentType = a; *b = '\r'; return; }
			if (Name == "Date")            { this->Date = a; *b = '\r'; return; }
			if (Name == "ETag")            { this->ETag = a; *b = '\r'; return; }
			if (Name == "Expires")         { this->Expires = a; *b = '\r'; return; }
			if (Name == "Last-Modified")    { this->LastModified = a; *b = '\r'; return; }
			if (Name == "Location")        { this->Location = a; *b = '\r'; return; }
			if (Name == "Pragma")          { this->Pragma = a; *b = '\r'; return; }
			if (Name == "Proxy-Authenticate") { this->ProxyAuthenticate = a; *b = '\r'; return; }
			if (Name == "Refresh")         { this->Refresh = a; *b = '\r'; return; }
			if (Name == "Retry-After")      { this->RetryAfter = a; *b = '\r'; return; }
			if (Name == "Server")          { this->Server = a; *b = '\r'; return; }
			if (Name == "Set-Cookie")       { this->SetCookie = a; *b = '\r'; return; }
			if (Name == "Trailer")         { this->Trailer = a; *b = '\r'; return; }
			if (Name == "Transfer-Encoding") { this->TransferEncoding = a; *b = '\r'; return; }
			if (Name == "Vary")            { this->Vary = a; *b = '\r'; return; }
			if (Name == "Via")             { this->Via = a; *b = '\r'; return; }
			if (Name == "Warning")         { this->Warning = a; *b = '\r'; return; }
			if (Name == "WWW-Authenticate") { this->WWWAuthenticate = a; *b = '\r'; return; }

			if (Name == "Content-Length")   { this->ContentLength = atoi(a); *b = '\r'; return; }


		}

	}


}
