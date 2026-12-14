#pragma once
#ifndef __LHTTPREQUEST_H__
#define __LHTTPREQUEST_H__
#endif // !__LHTTPREQUEST_H__

#include <string>
#include <vector>


class  LHttpRequest
{
public:
	LHttpRequest();
	~LHttpRequest();

public:
     static const unsigned HTTP_GET = 1;
	 static const unsigned HTTP_HEAD = 2;
	 static const unsigned HTTP_POST = 3;
	 static const unsigned HTTP_PUT = 4;
	 static const unsigned HTTP_DELETE = 5;
	 static const unsigned HTTP_CONNECT = 6;
	 static const unsigned HTTP_OPTIONS = 7;
	 static const unsigned HTTP_TRACE = 8;

public:
	std::string Accept;            // 指定客户端能够接收的内容类型, Accept: text/plain, text/html
	std::string AcceptCharset;     // 浏览器可以接受的字符编码集。 Accept-Charset: iso-8859-5
	std::string AcceptEncoding;    // 指定浏览器可以支持的web服务器返回内容压缩编码类型。Accept-Encoding: compress, gzip
	std::string AcceptLanguage;    // 浏览器可接受的语言 Accept-Language: en,zh
	std::string AcceptRanges;       // 可以请求网页实体的一个或者多个子范围字段 Accept-Ranges: bytes
	std::string Authorization;     // HTTP授权的授权证书 Authorization: Basic QWxhZGRpbjpvcGVuIHNlc2FtZQ==
	std::string CacheControl;      // 指定请求和响应遵循的缓存机制 Cache-Control: no-cache
	std::string Connection;        // 表示是否需要持久连接。（HTTP 1.1默认进行持久连接）Connection: close
	std::string Cookie;            // HTTP请求发送时，会把保存在该请求域名下的所有cookie值一起发送给web服务器。
	unsigned    ContentLength;     // 请求的内容长度
	std::string ContentType;       // 请求的与实体对应的MIME信息 Content-Type: application/x-www-form-urlencoded
	std::string Date;              // 请求发送的日期和时间 Date: Tue, 15 Nov 2010 08:12:31 GMT
	std::string Expect;            // 请求的特定的服务器行为 Expect: 100-continue
	std::string From;              // 发出请求的用户的Email From: user@email.com
	std::string Host;              // 指定请求的服务器的域名和端口号 Host: www.zcmhi.com
	std::string IfMatch;           // 只有请求内容与实体相匹配才有效 If-Match: “737060cd8c284d8af7ad3082f209582d”
	std::string IfModifiedSince;   // 如果请求的部分在指定时间之后被修改则请求成功，未被修改则返回304代码 If-Modified-Since: Sat, 29 Oct 2010 19:43:31 GMT
	std::string IfNoneMatch;       // 如果内容未改变返回304代码，参数为服务器先前发送的Etag，与服务器回应的Etag比较判断是否改变 If-None-Match: “737060cd8c284d8af7ad3082f209582d”
	std::string IfRange;           // 如果实体未改变，服务器发送客户端丢失的部分，否则发送整个实体。参数也为Etag If-Range: “737060cd8c284d8af7ad3082f209582d”
	std::string IfUnmodifiedSince; // 只在实体在指定时间之后未被修改才请求成功 If-Unmodified-Since: Sat, 29 Oct 2010 19:43:31 GMT
	std::string MaxForwards;       // 限制信息通过代理和网关传送的时间 Max-Forwards: 10
	std::string Pragma;            // 用来包含实现特定的指令 Pragma: no-cache
	std::string ProxyAuthorization;// 连接到代理的授权证书 Proxy-Authorization: Basic QWxhZGRpbjpvcGVuIHNlc2FtZQ==
	std::string Range;             // 只请求实体的一部分，指定范围 Range: bytes=500-999
	std::string Referer;           // 先前网页的地址，当前请求网页紧随其后,即来路 Referer: http://www.zcmhi.com/archives/71.html
	std::string TE;                // 客户端愿意接受的传输编码，并通知服务器接受接受尾加头信息 TE: trailers,deflate;q=0.5
	std::string Upgrade;           // 向服务器指定某种传输协议以便服务器进行转换（如果支持） Upgrade: HTTP/2.0, SHTTP/1.3, IRC/6.9, RTA/x11
	std::string UserAgent;         // User-Agent的内容包含发出请求的用户信息 User-Agent: Mozilla/5.0 (Linux; X11)
	std::string Via;               // 通知中间网关或代理服务器地址，通信协议 Via: 1.0 fred, 1.1 nowhere.com (Apache/1.1)
	std::string Warning;           // 关于消息实体的警告信息 Warn: 199 Miscellaneous warning
	std::string Uri;               // 标志资源的路径
	std::string Params;            // uri中的参数串
	std::string Content;           // 内容
	unsigned short Port;
public:

	void SetAccept(const std::string& str);
	void SetAcceptCharset(const std::string& str);
	void SetAcceptEncoding(const std::string& str);
	void SetAcceptLanguage(const std::string& str);
	void SetAcceptRanges(const std::string& str);
	void SetAuthorization(const std::string& str);
	void SetCacheControl(const std::string& str);
	void SetConnection(const std::string& str);
	void SetCookie(const std::string& str);
	void SetContentType(const std::string& str);
	void SetDate(const std::string& str);
	void SetExpect(const std::string& str);
	void SetFrom(const std::string& str);
	void SetHost(const std::string& str,unsigned short port=80);
	void SetIfMatch(const std::string& str);
	void SetIfModifiedSince(const std::string& str);
	void SetIfNoneMatch(const std::string& str);
	void SetUnmodifiedSince(const std::string& str);
	void SetMaxForwards(const std::string& str);
	void SetPragma(const std::string& str);
	void SetProxyAuthorization(const std::string& str);
	void SetRange(const std::string& str);
	void SetReferer(const std::string& str);
	void SetTE(const std::string& str);
	void SetUpgrade(const std::string& str);
	void SetUserAgent(const std::string& str);
	void SetVia(const std::string& str);
	void SetWarning(const std::string& str);
	void SetUri(const std::string& str);
	void SetUrl(const std::string& str);
	void SetTextContent(const std::string& str);

	std::string GetHttpHeader(unsigned uType);
};


