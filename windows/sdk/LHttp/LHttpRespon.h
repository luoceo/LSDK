#pragma once
#ifndef __LHTTPRESPON_H__
#define __LHTTPRESPON_H__
#endif // !__LHTTPRESPON_H__

#include <string>
#include <vector>


class LHttpRespon
{
public:
	LHttpRespon();
	~LHttpRespon();

public:

	std::string AcceptRanges;       // 表明服务器是否支持指定范围请求及哪种类型的分段请求 Accept-Ranges: bytes
	std::string Age;                // 从原始服务器到代理缓存形成的估算时间（以秒计，非负）Age: 12
	std::string Allow;              // 对某网络资源的有效的请求行为，不允许则返回405 Allow: GET, HEAD
	std::string CacheContorl;       // 告诉所有的缓存机制是否可以缓存及哪种类型 Cache-Control: no-cache
	std::string ContentEncoding;    // web服务器支持的返回内容压缩编码类型。 Content-Encoding: gzip
	std::string ContentLanguage;    // 响应体的语言 Content-Language: en,zh
	unsigned    ContentLength;      // 响应体的长度
	std::string ContentLocation;    // 请求资源可替代的备用的另一地址 Content-Location: /index.htm
	std::string ContentMd5;         // 返回资源的MD5校验值 Content-MD5: Q2hlY2sgSW50ZWdyaXR5IQ==
	std::string ContentRange;       // 在整个返回体中本部分的字节位置 Content-Range: bytes 21010-47021/47022
	std::string ContentType;        // 返回内容的MIME类型 Content-Type: text/html; charset=utf-8
	std::string Date;               // 原始服务器消息发出的时间 Date: Tue, 15 Nov 2010 08:12:31 GMT
	std::string ETag;               // 请求变量的实体标签的当前值 ETag: “737060cd8c284d8af7ad3082f209582d”
	std::string Expires;            // 响应过期的日期和时间 Expires: Thu, 01 Dec 2010 16:00:00 GMT
	std::string LastModified;       // 请求资源的最后修改时间 Last-Modified: Tue, 15 Nov 2010 12:45:26 GMT
	std::string Location;           // 用来重定向接收方到非请求URL的位置来完成请求或标识新的资源 Location: http://www.zcmhi.com/archives/94.html
	std::string Pragma;             // 包括实现特定的指令，它可应用到响应链上的任何接收方 Pragma: no-cache
	std::string ProxyAuthenticate;  // 它指出认证方案和可应用到代理的该URL上的参数 Proxy-Authenticate: Basic
	std::string Refresh;            // 应用于重定向或一个新的资源被创造，在5秒之后重定向（由网景提出，被大部分浏览器支持）Refresh: 5; url=http://www.zcmhi.com/archives/94.html
	std::string RetryAfter;         // 如果实体暂时不可取，通知客户端在指定时间之后再次尝试 Retry-After: 120
	std::string Server;             // web服务器软件名称 Server: Apache/1.3.27 (Unix) (Red-Hat/Linux)
	std::string SetCookie;          // 设置Http Cookie Set-Cookie: UserID=JohnDoe; Max-Age=3600; Version=1
	std::string Trailer;            // 指出头域在分块传输编码的尾部存在 Trailer: Max-Forwards
	std::string TransferEncoding;   // 文件传输编码 Transfer-Encoding:chunked
	std::string Vary;               // 告诉下游代理是使用缓存响应还是从原始服务器请求 Vary: *
	std::string Via;                // 告知代理客户端响应是通过哪里发送的 Via: 1.0 fred, 1.1 nowhere.com (Apache/1.1)
	std::string Warning;            // 警告实体可能存在的问题 Warning: 199 Miscellaneous warning
	std::string WWWAuthenticate;    // 表明客户端请求实体应该使用的授权方案 WWW-Authenticate: Basic
	std::string HttpCode;           // Http返回状态码
	std::string Header;             // 响应头部字符串
	std::string Version;            // HTTP版本
	char *Content;                  // 响应体指针
	unsigned long Length;           // 响应总长度 

public:
	bool Parse(char*Respon, unsigned long Size);        // 解析HTTP响应

private:

	void GetHeaderField(const std::string &Name, char*Buffer);  //从头部获取字段

};