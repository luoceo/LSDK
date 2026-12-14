#include "stdafx.h"
#include "LHttpRequest.h"



LHttpRequest::LHttpRequest()
{
	this->Port = 80;
	this->Accept = "text/html,application/xhtml+xml,application/xml;q=0.9,image/webp,*/*;q=0.8";
	this->AcceptEncoding = "gzip, deflate";
	this->AcceptLanguage = "zh-CN,zh,en;q=0.8";
	this->Connection = "keep-alive";
	this->UserAgent = "Mozilla/5.0 (Windows NT 6.1; WOW64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/55.0.2883.87 UBrowser/6.2.4092.1 Safari/537.36";
	this->ContentLength = 0;
}

LHttpRequest::~LHttpRequest()
{
}


void LHttpRequest::SetAccept(const std::string & str)
{
	this->Accept = str;
}

void LHttpRequest::SetAcceptCharset(const std::string & str)
{
	this->AcceptCharset = str;
}

void LHttpRequest::SetAcceptEncoding(const std::string & str)
{
	this->AcceptEncoding = str;
}

void LHttpRequest::SetAcceptLanguage(const std::string & str)
{
	this->AcceptLanguage = str;
}

void LHttpRequest::SetAcceptRanges(const std::string & str)
{
	this->AcceptRanges = str;
}

void LHttpRequest::SetAuthorization(const std::string & str)
{
	this->Authorization = str;
}

void LHttpRequest::SetCacheControl(const std::string & str)
{
	this->CacheControl = str;
}

void LHttpRequest::SetConnection(const std::string & str)
{
	this->Connection = str;
}

void LHttpRequest::SetCookie(const std::string & str)
{
	this->Cookie = str;
}

void LHttpRequest::SetContentType(const std::string & str)
{
	this->ContentType = str;
}

void LHttpRequest::SetDate(const std::string & str)
{
	this->Date = str;
}

void LHttpRequest::SetExpect(const std::string & str)
{
	this->Expect = str;
}

void LHttpRequest::SetFrom(const std::string & str)
{
	this->From = str;
}

void LHttpRequest::SetHost(const std::string & str, unsigned short port)
{
	this->Host = str;
	this->Port = port;

}

void LHttpRequest::SetIfMatch(const std::string & str)
{
	this->IfMatch = str;
}

void LHttpRequest::SetIfModifiedSince(const std::string & str)
{
	this->IfModifiedSince = str;
}

void LHttpRequest::SetIfNoneMatch(const std::string & str)
{
	this->IfNoneMatch = str;
}

void LHttpRequest::SetUnmodifiedSince(const std::string & str)
{
	this->IfUnmodifiedSince = str;
}

void LHttpRequest::SetMaxForwards(const std::string & str)
{
	this->MaxForwards = str;
}

void LHttpRequest::SetPragma(const std::string & str)
{
	this->Pragma = str;
}

void LHttpRequest::SetProxyAuthorization(const std::string & str)
{
	this->ProxyAuthorization = str;
}

void LHttpRequest::SetRange(const std::string & str)
{
	this->Range = str;
}

void LHttpRequest::SetReferer(const std::string & str)
{
	this->Referer = str;
}

void LHttpRequest::SetTE(const std::string & str)
{
	this->TE = str;
}

void LHttpRequest::SetUpgrade(const std::string & str)
{
	this->Upgrade = str;
}

void LHttpRequest::SetUserAgent(const std::string & str)
{
	this->UserAgent = str;
}

void LHttpRequest::SetVia(const std::string & str)
{
	this->Via = str;
}

void LHttpRequest::SetWarning(const std::string & str)
{
	this->Warning = str;
}

void LHttpRequest::SetUri(const std::string & str)
{
	this->Uri = str;
}

void LHttpRequest::SetUrl(const std::string & str)
{
	size_t a = str.find("://");
	if (a == std::string::npos) a = 0;
	size_t b = str.find("/",a+3);
	if (b == std::string::npos) b = str.length();
	std::string temp = str.substr(a+3,b-a-3);
	size_t c = temp.find(":");
	if (c == std::string::npos)
	{
		this->Host = temp;
	}
	else
	{
		this->Host = temp.substr(0,c);
		std::string strPort = temp.substr(c+1,temp.length()-c-1);
		this->Port = atoi(strPort.c_str());
	}

	//存在uri或参数
	b++;
	if (b < str.length())
	{
		this->Uri = str.substr(b,str.length()-b);
		size_t d = this->Uri.find("?");

		if (d = std::string::npos)
		{
			d++;
			this->Params = this->Uri.substr(d, this->Uri.length() - d);
		}

	}


}

void LHttpRequest::SetTextContent(const std::string & str)
{
	this->Content = str;
	this->ContentLength += str.length();
}

std::string LHttpRequest::GetHttpHeader(unsigned uType)
{
	
	std::string Header;
	switch (uType)
	{
	 case 1:
		 Header = "GET /";
		break;
	 case 2:
		 Header = "HEAD /";
		 break;
	 case 3:
		 Header = "POST /";
		 break;
	 case 4:
		 Header = "PUT /";
		 break;
	 case 5:
		 Header = "DELETE /";
		 break;
	 case 6:
		 Header = "CONNECT /";
		 break;
	 case 7:
		 Header = "OPTIONS /";
		 break;
	 case 8:
		 Header = "TRACE /";
		 break;
	}

	if(!this->Uri.empty()) Header += this->Uri;
	
	Header += " HTTP/1.1";
	Header += "\r\n";
	//
	Header += "Host:";
	Header += this->Host + "\r\n";
	//
	Header += "User-Agent:";
	Header += this->UserAgent + "\r\n";
	//
	Header += "Accept:";
	Header += this->Accept + "\r\n";
	//
	Header += "Accept-Encoding:";
	Header += this->AcceptEncoding + "\r\n";
	//
	Header += "Accept-Language:";
	Header += this->AcceptLanguage + "\r\n";
	//
	char len[64] = { 0 };

	sprintf_s(len, "%u\r\n", this->ContentLength);
	Header += "Content-Length: ";
	Header += len;
	//
	if (!this->AcceptCharset.empty())
	{
		Header += "Accept-Charset:";
		Header += this->AcceptCharset + "\r\n";
	}

	if (!this->AcceptRanges.empty())
	{
		Header += "Accept-Ranges:";
		Header += this->AcceptRanges + "\r\n";
	}

	if (!this->Authorization.empty())
	{
		Header += "Authorization:";
		Header += this->Authorization + "\r\n";
	}

	if (!this->CacheControl.empty())
	{
		Header += "Cache-Control:";
		Header += this->CacheControl + "\r\n";
	}
	
	if (!this->Connection.empty())
	{
		Header += "Connection:";
		Header += this->Connection + "\r\n";
	}

	if (!this->Cookie.empty())
	{
		Header += "Cookie:";
		Header += this->Cookie + "\r\n";
	}

	if (!this->ContentType.empty())
	{
		Header += "Content-Type:";
		Header += this->ContentType + "\r\n";
	}

	if (!this->Date.empty())
	{
		Header += "Date:";
		Header += this->Date + "\r\n";
	}

	if (!this->Expect.empty())
	{
		Header += "Expect:";
		Header += this->Expect + "\r\n";
	}

	if (!this->From.empty())
	{
		Header += "From:";
		Header += this->From + "\r\n";
	}

	if (!this->IfMatch.empty())
	{
		Header += "If-Match:";
		Header += this->IfMatch + "\r\n";
	}

	if (!this->IfModifiedSince.empty())
	{
		Header += "If-Modified-Since:";
		Header += this->IfModifiedSince + "\r\n";
	}

	if (!this->IfNoneMatch.empty())
	{
		Header += "If-None-Match:";
		Header += this->IfNoneMatch + "\r\n";
	}

	if (!this->IfRange.empty())
	{
		Header += "If-Range:";
		Header += this->IfRange + "\r\n";
	}

	if (!this->IfUnmodifiedSince.empty())
	{
		Header += "If-Unmodified-Since:";
		Header += this->IfUnmodifiedSince + "\r\n";
	}

	if (!this->MaxForwards.empty())
	{
		Header += "Max-Forwards:";
		Header += this->MaxForwards + "\r\n";
	}

	if (!this->Pragma.empty())
	{
		Header += "Pragma:";
		Header += this->Pragma + "\r\n";
	}

	if (!this->ProxyAuthorization.empty())
	{
		Header += "Proxy-Authorization: ";
		Header += this->ProxyAuthorization + "\r\n";
	}

	if (!this->Range.empty())
	{
		Header += "Range:";
		Header += this->Range + "\r\n";
	}

	if (!this->Referer.empty())
	{
		Header += "Referer:";
		Header += this->Referer + "\r\n";
	}

	if (!this->TE.empty())
	{
		Header += "TE:";
		Header += this->TE + "\r\n";
	}

	if (!this->Upgrade.empty())
	{
		Header += "Upgrade:";
		Header += this->Upgrade + "\r\n";
	}


	if (!this->Via.empty())
	{
		Header += "Via:";
		Header += this->Via + "\r\n";
	}

	if (!this->Warning.empty())
	{
		Header += "Warning:";
		Header += this->Warning + "\r\n";
	}
	
	Header += "\r\n";
	return Header;
}
