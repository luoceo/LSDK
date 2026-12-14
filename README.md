# LSDK
各系统平台API针对性封装
sdk/
LAPP //提供针对windows应用安装卸载相关操作接口
LClient //客户端网络开发接口封装
LDNS   //DNS协议封装，并提供ip到域名，域名到IP的获取接口
LEnv    //提供windows下注册表操作相关接口
LHook //提供PE、inline、remoteline 等方式hook
LHttp  //提供对http协议的封装实现
LJson  //提供json格式的解析实现
LPe     //提供PE文件读写接口
LPool  //提供一个内存池实现
LProcess //提供windows下进程操作相关接口
LSc         //提供后台服务操作接口封装
LServer   //提供一个服务端网络编程封装
LSystem  //提供windows系统和网络配置相关信息获取接口
LUnicode  // unicode 编码转换
Md5       //MD5生成实现
Zip        //zip压缩和解压
LK.h      //各模块公共依赖定义文件
LErroCode.h  //各模块通用错误码定义

LKTest/   
....
//并提供针对所有模块测试用例