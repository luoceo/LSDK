#ifndef __LPE_H__
#define __LPE_H__
#endif // !__LPE_H__

#pragma once

#ifndef __LK_H__
#include "../LK.h"
#endif

#ifndef _VECTOR_
#include <vector>
#endif

#pragma comment(lib,"Version")

#define LPE_VAR_NAME_LEN  64

#define LPE_VAR_STR_LEN   256

#define LPE_CONFIG_ARR_COUNT 128

#define  RVA(a,b)  ((BYTE*)(a)+(DWORD)b)


#ifdef _WIN64
typedef  ULONGLONG  FUNC_PTR;
#else
typedef  DWORD      FUNC_PTR;
#endif


typedef struct _LPeDwVar {
	const char  v_name[LPE_VAR_NAME_LEN];
	DWORD v_value;
} LPeDwVar;


typedef struct _LPeStrVar{

	const char v_name[LPE_VAR_NAME_LEN];
	const char v_value[LPE_VAR_STR_LEN];
} LPeStrVar;


typedef struct  _LPeProc
{
	DWORD  Ordinal;
	DWORD  Hint;
	ULONG  Var;
	CHAR*  ProcName;

}LPeProc;


typedef struct _LPeModule
{
    CHAR* Name;
	std::vector<LPeProc> ProcVector;

} LPeModule;



typedef struct _LPeResource
{
	DWORD dwFatherIndex;
	BOOL KeyIsString;
	union{
		WORD  wId;
        DWORD dwLang;
		WCHAR szName[MAX_PATH];
	} Key;
	DWORD DataRva;
	DWORD DataSize;
}LPeResource;


typedef struct _LPEVersion{

  std::wstring FileVersion;          //文件版本号x.x.x.x
  std::wstring ProductVersion;       //产品版本号x.x.x.x
  std::wstring CompanyName;          //公司名称
  std::wstring FileDescription;      //文件描述
  std::wstring ProductName;          //产品名称
  std::wstring OriginalFileName;     //文件名称
  std::wstring InternalName;         //原始（内部）文件名称
  std::wstring LegalCopyright;       //版权信息
  std::wstring LegalTrademarks;      //合法商标
  std::wstring PrivateBuild;         //个人用内部版本说明
  std::wstring SpecialBuild;         //特殊内部版本说明 
  std::wstring Comments;             //备注
 

}LPEVersion;

//版本信息相关结构定义

typedef struct
{
    WORD    wLength;             //结构体总长度
	WORD    wValueLength;        //Value字段的长度
	WORD    wType;               //资源类型，0代表二进制，1代表字符串
	WCHAR   szKey;               //标识字符串：VS_VERSION_INFO
	WORD    Padding1;             //用于字符对齐
	VS_FIXEDFILEINFO  Value;     //VS_FIXEDFILEINFO对象,存储简要版本信息
	WORD    Padding2;
	WORD    Children;            //里面最多存放两个对象，要么是 VarFileInfo 要么是 StringFileInfo
} VS_VERSIONINFO,*PVS_VERSIONINFO;

typedef union{
    struct{
          WORD  wLanguage;
	      WORD  wCodePage;
       } ts;
	
	DWORD dwTrans;
}Translate;

typedef struct
{
	WORD      wLength;       //结构长度
	WORD      wValueLength;  //Value值长度
	WORD      wType;         //资源类型
	WCHAR     szKey;       //标识字符串:Translation
    WORD      Padding;
	Translate Value;         // 区域语言值
}Translation;

typedef struct 
{
	WORD   wLength;               
	WORD   wValueLength;   //保留，填0
	WORD   wType; 
	WCHAR  szKey;        //标识字符串：VarFileInfo;
	WORD   Padding;
	Translation Children;
} VarFileInfo;

//

typedef struct{
	WORD   wLength;               
	WORD   wValueLength;
	WORD   wType; 
	WCHAR  szKey;        //标识字符串：Comments、CompanyName、FileDescription、FileVersion等等
	WORD   Padding;          
	WORD   Value;
}StringValue;


typedef struct{
	WORD   wLength;               
	WORD   wValueLength;
	WORD   wType; 
	WCHAR  szKey;        //语言和编码中文字符一般为Unicode “000004b0”
	WORD   Padding;          
	StringValue   Children;
}StringTable;


typedef struct{
	WORD   wLength;               
	WORD   wValueLength;    //保留，填0
	WORD   wType; 
	WCHAR  szKey;        //标识字符串: “StringFileInfo”
	WORD   Padding;          
	StringTable   Children;
}StringFileInfo;


//

typedef BOOL(__stdcall *ModuleMain)(HANDLE hModule, DWORD ul_reason_for_call, LPVOID lpReserved);


class LPe
{
public:
	LPe(void);
	~LPe(void);


public:

   PVOID  MapView(const TCHAR* ImagePath);                                                                   //将PE文件映射到内存(内存映射文件)

   BOOL   IsPe(PVOID ImageBase);                                                                             //验证是否为有效PE文件

   BOOL   IsPe64(PVOID ImageBase);                                                                          //验证PE是否为64位
 
   void GetExportTable(PVOID ImageBase,std::vector<LPeProc>&ProcVector);                                        //获取导出表

   void GetImportTable(PVOID ImageBase,std::vector<LPeModule>&ModuleVector);                                      //获取导入表

   BOOL  LoadModule(PVOID lpBuffer,HANDLE hParam=NULL);                                                     //从内存加载运行PE
    
   void  EnumResource(PVOID ImageBase,std::vector<LPeResource>&ResVector);                                      //枚举PE资源表

   BOOL  UpdatePeResource(LPCTSTR lpFileName,LPCTSTR lpType,LPCTSTR lpName,WORD wLang,LPVOID lpData,DWORD dwSize );   //修改、添加、删除PE文件资源

   BYTE* FindPeResource(LPCTSTR lpFileName,LPCTSTR lpType,LPCTSTR lpName,PDWORD pDwSize);                                      //重

   BOOL ReplaceIcon(LPCTSTR lpPeFile, LPCTSTR lpIconFile);                                        

   void GetVersion(LPCTSTR lpPeFile, LPEVersion* pVersion);                                                       //获取PE文件的版本信息

   BOOL SetVersion(LPCTSTR lpPeFile, LPEVersion* pVersion,DWORD Lang=0);

public://辅助接口

	PIMAGE_DOS_HEADER GetDosHeader(PVOID ImageBase);                                                         //获取DOS头

	PIMAGE_NT_HEADERS GetNtHeader(PVOID ImageBase);                                                        //获取NT头

	DWORD  GetNumOfSection(PVOID ImageBase);                                                                 //获取块数目

	PIMAGE_OPTIONAL_HEADER GetOptionalHeader(PVOID ImageBase);                                               //获取Optional头

	PIMAGE_SECTION_HEADER GetSectionHeader(PVOID ImageBase);                                               //获取Section头

	PIMAGE_EXPORT_DIRECTORY GetExportTableEntry(PVOID ImageBase);                                            //获取导出表Entry

	PIMAGE_IMPORT_DESCRIPTOR  GetImportTableEntry(PVOID ImageBase);                                          //获取导入表Entry

	PIMAGE_RESOURCE_DIRECTORY GetResourceTableEntry(PVOID ImageBase);                                              //获取资源表ENTRY

	HMODULE EnableModule(PVOID ImageBase, SIZE_T*lpdwSzie);                                                        //将PE映射到当前进程的内存空间

	FUNC_PTR  GetForwordAddr(FUNC_PTR Forword);                                                                    //获取转发器的地址  

	BOOL  EnableImportTable(HMODULE hModule, LPCSTR*  pszNoFindDll);                                               //修复模块导入表

	BOOL  EnableRelocateTable(HMODULE hModule);                                                                   //处理模块重定位表

	const char* GetVarDesc(const char*Var);                                                                          //通过变量名在配置中获取描述

	PVOID RvaToAddr(PVOID ImageBase,DWORD Var,ULONG Size);                                                     //对于文件对齐而言将VAR转换为映像中的实际地址

	PVOID DirectoryEntryToData(PVOID ImageBase,USHORT Directory);                                              //获取指定表的数据

	FUNC_PTR GetProcAddrByName(HMODULE hModule,LPCSTR szFuncName);                                             //通过名字获取函数地址
	
    FUNC_PTR GetProcAddrByOrdinal(HMODULE hModule, WORD Ordinal);                                              //通过序号获取模块函数地址

	void   EnumEntryResource(DWORD dwFaterIndex,PIMAGE_RESOURCE_DIRECTORY pResEntry,DWORD OffsetToEntry,std::vector<LPeResource>&ResVector);  //枚结点资源

private:

   void strV2dwV(const std::wstring& strV,DWORD* dwMVersion,DWORD*dwLVersion);

public:

	LPeStrVar* m_pConfig;                                                                                      //配置指针


};


//逻辑：将必要段拷内存-解析导入表加载导入模块-修正导入函数指针-解析延迟导入表-修正延迟导入函数指针-执行入口执行

//原理：模块内部函数间跳转采用相对偏移短跳转，模块间调用采用段间跳转。

//
/*****************************PE系统相关数据结构**********************************


1、DOS头

typedef struct _IMAGE_DOS_HEADER {      // DOS .EXE header  
WORD   e_magic;                     // Magic number                             //EXE标志 "MZ"  
WORD   e_cblp;                      // Bytes on last page of file               //最后部分（页中）的字节数  
WORD   e_cp;                        // Pages in file                            //文件中的全部和部分页数  
WORD   e_crlc;                      // Relocations                              //重定位表中的指针数  
WORD   e_cparhdr;                   // Size of header in paragraphs             //头部尺寸，以段落为单位  
WORD   e_minalloc;                  // Maximum extra paragraphs needed          //所需的最大附加段  
WORD   e_ss;                        // Initial (relative) SS value              //初始的SS值  
WORD   e_sp;                        // Initial SP value                         //初始的SP值      
WORD   e_csum;                      // Checksum                                 //补码校检值  
WORD   e_ip;                        // Initial IP value                         //初始的IP值  
WORD   e_cs;                        // Initial (relative) CS value              //初始的CS值  
WORD   e_lfarlc;                    // File address of relocation table         //重定位表的字节偏移量  
WORD   e_ovno;                      // Overlay number                           //覆盖号  
WORD   e_res[4];                    // Reserved words                           //保留字  
WORD   e_oemid;                     // OEM identifier (for e_oeminfo)           //OEM标识符  
WORD   e_oeminfo;                   // OEM information; e_oemid specific        //OEM信息  
WORD   e_res2[10];                  // Reserved words                           //保留字  
LONG   e_lfanew;                    // File address of new exe header           //PE头相对于文件的偏移地址  
} IMAGE_DOS_HEADER, *PIMAGE_DOS_HEADER; 



2、NT头

typedef struct _IMAGE_NT_HEADERS {  
DWORD Signature;                                               //PE文件标识 0x00004550  “PE\0\0”  
IMAGE_FILE_HEADER FileHeader;                                  //PE文件头  
IMAGE_OPTIONAL_HEADER32 OptionalHeader;                        //PE扩展头  
} IMAGE_NT_HEADERS32, *PIMAGE_NT_HEADERS32;  






3、IMAGE_FILE_HEADER

typedef struct _IMAGE_FILE_HEADER {  
WORD    Machine;                                              //运行平台   
WORD    NumberOfSections;                                     //PE中节的数量  
DWORD   TimeDateStamp;                                        //文件创建日期和时间  
DWORD   PointerToSymbolTable;                                 //指向符号表(用于调试)  
DWORD   NumberOfSymbols;                                      //符号表中的符号数量(用于调试)  
WORD    SizeOfOptionalHeader;                                 //扩展头结构长度  
WORD    Characteristics;                                      //文件属性  
} IMAGE_FILE_HEADER, *PIMAGE_FILE_HEADER;  



//////////////////////////////////

文件的属性EXE文件一般是0100h DLL文件一般是210Eh，多种属性可以用或运算同时拥有
#define IMAGE_FILE_RELOCS_STRIPPED　　 0x0001　    // 重定位信息被移除 
#define IMAGE_FILE_EXECUTABLE_IMAGE   0x0002　     // 文件可执行 
#define IMAGE_FILE_LINE_NUMS_STRIPPED  0x0004　    // 行号被移除 
#define IMAGE_FILE_LOCAL_SYMS_STRIPPED 0x0008　    // 符号被移除 
……..
#define IMAGE_FILE_32BIT_MACHINE  0x0100　         // 32位机器 
#define IMAGE_FILE_DEBUG_STRIPPED 0x0200　         // .dbg文件的调试信息被移除 
………………….
#define IMAGE_FILE_SYSTEM　　　　　　　0x1000　    // 系统文件 
#define IMAGE_FILE_DLL　　　　　　　　　0x2000　   // 文件是一个dll 
#define IMAGE_FILE_UP_SYSTEM_ONLY    0x4000　     // 文件只能运行在单处理器上

////////////////////////////////////////

///////////////////////////////////////
运行平台：Machine

#define IMAGE_FILE_MACHINE_UNKNOWN           0
#define IMAGE_FILE_MACHINE_I386              0x014c  // Intel 386.
#define IMAGE_FILE_MACHINE_R3000             0x0162  // MIPS little-endian, 0x160 big-endian
#define IMAGE_FILE_MACHINE_R4000             0x0166  // MIPS little-endian
#define IMAGE_FILE_MACHINE_R10000            0x0168  // MIPS little-endian
#define IMAGE_FILE_MACHINE_WCEMIPSV2         0x0169  // MIPS little-endian WCE v2
#define IMAGE_FILE_MACHINE_ALPHA             0x0184  // Alpha_AXP
#define IMAGE_FILE_MACHINE_SH3               0x01a2  // SH3 little-endian
#define IMAGE_FILE_MACHINE_SH3DSP            0x01a3
#define IMAGE_FILE_MACHINE_SH3E              0x01a4  // SH3E little-endian
#define IMAGE_FILE_MACHINE_SH4               0x01a6  // SH4 little-endian
#define IMAGE_FILE_MACHINE_SH5               0x01a8  // SH5
#define IMAGE_FILE_MACHINE_ARM               0x01c0  // ARM Little-Endian
………………….
#define IMAGE_FILE_MACHINE_CEE               0xC0EE

///////////////


4、IMAGE_OPTIONAL_HEADER32

typedef struct _IMAGE_OPTIONAL_HEADER {
WORD    Magic;                                      //确定这是什么类型的头。两个最常用的值是0x10b和0x20b.
BYTE    MajorLinkerVersion;                         //连接器的主版本号
BYTE    MinorLinkerVersion;                         //连接器的次版本号
DWORD   SizeOfCode;                                 //代码段的大小，如果有多个代码段则为总和
DWORD   SizeOfInitializedData;                      //初始化数据段大小.如果多个则为总和
DWORD   SizeOfUninitializedData;                    //未初始化数据段大小，.如果多个则为总和.bbs
DWORD   AddressOfEntryPoint;                        //PE文件入口函数地址的RAV：OEP = ImageBase + RAV
DWORD   BaseOfCode;                                 //代码块起始地址的RVA
DWORD   BaseOfData;                                 //数据块的起始地址的RVA
//
// NT additional fields.
//
DWORD   ImageBase;                                  //可执行文件的基址ImageBase
DWORD   SectionAlignment;                           //加载到内存中的节对齐值，每一个节必须保证始于这个值的整数倍
DWORD   FileAlignment;                              //节在文件中的对齐值，文件每个节的起始地址必须是此值的整数倍
WORD    MajorOperatingSystemVersion;                //要求的操作系统的主版本号
WORD    MinorOperatingSystemVersion;                //要求的操作系统的次版本号
WORD    MajorImageVersion;                          //映像的主版本号
WORD    MinorImageVersion;                          //映像的次版本号
WORD    MajorSubsystemVersion;                      //子系统的主版本号
WORD    MinorSubsystemVersion;                      //子系统的次版本号
DWORD   Win32VersionValue;                          //保留值.必须为0
DWORD   SizeOfImage;                                //映像文件的大小
DWORD   SizeOfHeaders;                              //对齐后整个PE头的大小
DWORD   CheckSum;                                   //映像文件的校验和
WORD    Subsystem;                                  //运行此映像的子系统
WORD    DllCharacteristics;                         //映像文件的DLL特征
DWORD   SizeOfStackReserve;                         //堆栈保留字节. 0x100000
DWORD   SizeOfStackCommit;                          //线程开始提交的初始堆栈大小
DWORD   SizeOfHeapReserve;                          //在EXE文件中，为默认进程堆初始保留的内存大小。缺省是1MB。然而在当前版本的Windows中，堆不经过用户干涉就能超出这里指定的大小。
DWORD   SizeOfHeapCommit;                           //在EXE文件中，提交到堆的内存大小。缺省情况下，这里的值是4KB。
DWORD   LoaderFlags;                                //不使用
DWORD   NumberOfRvaAndSizes;                        //0x10
IMAGE_DATA_DIRECTORY DataDirectory[IMAGE_NUMBEROF_DIRECTORY_ENTRIES];
//指向第一个IMAGE_DATA_DIRECTORY
} IMAGE_OPTIONAL_HEADER32, *PIMAGE_OPTIONAL_HEADER32;

// IMAGE_OPTIONAL_HEADER64 没有BaseOfData域，同时
.ImageBase
.SizeOfStackReserve
.SizeOfStackCommit
.SizeOfHeapRerserve
.SizeOfHeapCommit
被扩展为64位

Magic 域是一个幻数值，在 WinNT.h 里定义了一些常量值：

#define IMAGE_NT_OPTIONAL_HDR32_MAGIC      0x10b
#define IMAGE_NT_OPTIONAL_HDR64_MAGIC      0x20b
#define IMAGE_ROM_OPTIONAL_HDR_MAGIC       0x107
1
2
3
值 0x10b 说明这个 image 是 32 位的，PE 文件格式是 PE32
值 0x20b 说明这个 image 是 64 位的，PE 文件格式是 PE32+


//
5、段结构

typedef struct _IMAGE_DATA_DIRECTORY {  
DWORD   VirtualAddress;                             //数据的起始RVA            
DWORD   Size;                                       //数据块的大小  
} IMAGE_DATA_DIRECTORY, *PIMAGE_DATA_DIRECTORY; 


/////////////////////////////////////////////////
#define IMAGE_NUMBEROF_DIRECTORY_ENTRIES    16
// Directory Entries
#define IMAGE_DIRECTORY_ENTRY_EXPORT            0   // Export Directory
#define IMAGE_DIRECTORY_ENTRY_IMPORT             1   // Import Directory
#define IMAGE_DIRECTORY_ENTRY_RESOURCE        2   // Resource Directory
#define IMAGE_DIRECTORY_ENTRY_EXCEPTION       3   // Exception Directory
#define IMAGE_DIRECTORY_ENTRY_SECURITY          4   // Security Directory
#define IMAGE_DIRECTORY_ENTRY_BASERELOC        5   // Base Relocation Table
#define IMAGE_DIRECTORY_ENTRY_DEBUG             6   // Debug Directory
//      IMAGE_DIRECTORY_ENTRY_COPYRIGHT        7   // (X86 usage)
#define IMAGE_DIRECTORY_ENTRY_ARCHITECTURE  7   // Architecture Specific Data
#define IMAGE_DIRECTORY_ENTRY_GLOBALPTR         8   // RVA of GP
#define IMAGE_DIRECTORY_ENTRY_TLS                 9   // TLS Directory
#define IMAGE_DIRECTORY_ENTRY_LOAD_CONFIG    10 // Load Configuration Directory
#define IMAGE_DIRECTORY_ENTRY_BOUND_IMPORT     11 // Bound Import Directory in headers
#define IMAGE_DIRECTORY_ENTRY_IAT              12   // Import Address Table
#define IMAGE_DIRECTORY_ENTRY_DELAY_IMPORT    13   // Delay Load Import Descriptors
#define IMAGE_DIRECTORY_ENTRY_COM_DESCRIPTOR 14   // COM Runtime descriptor




6、节表项数据结构

紧跟在IMAGE_NT_HEADERS后面

结构体大小：40 bytes

#define IMAGE_SIZEOF_SHORT_NAME   8

typedef struct _IMAGE_SECTION_HEADER {  
BYTE    Name[IMAGE_SIZEOF_SHORT_NAME];            //8个字节的节名  
union {                                           //  
DWORD   PhysicalAddress;              //节区大小  
DWORD   VirtualSize;  
} Misc;  
DWORD   VirtualAddress;               //节区RVA地址  
DWORD   SizeOfRawData;                //在文件中对齐后的大小  
DWORD   PointerToRawData;                 //在文件中的偏移  
DWORD   PointerToRelocations;             //在OBJ文件中使用  
DWORD   PointerToLinenumbers;             //行号表的位置（调试用）  
WORD    NumberOfRelocations;              //OBJ文件中使用  
WORD    NumberOfLinenumbers;              //行号表中行号的数量  
DWORD   Characteristics;                  //节的属性  
} IMAGE_SECTION_HEADER, *PIMAGE_SECTION_HEADER;  

/////////////////////////

节属性

#define IMAGE_SCN_CNT_CODE       0x00000020  // Section contains code.
#define IMAGE_SCN_LNK_NRELOC_OVFL   0x01000000  // Section contains extended relocations.
#define IMAGE_SCN_MEM_DISCARDABLE   0x02000000  // Section can be discarded.
#define IMAGE_SCN_MEM_NOT_CACHED    0x04000000  // Section is not cachable.
#define IMAGE_SCN_MEM_NOT_PAGED         0x08000000  // Section is not pageable.
#define IMAGE_SCN_MEM_SHARED             0x10000000  // Section is shareable.
#define IMAGE_SCN_MEM_EXECUTE            0x20000000  // Section is executable.
#define IMAGE_SCN_MEM_READ              0x40000000  // Section is readable.



7、导入表结构

typedef struct _IMAGE_IMPORT_DESCRIPTOR {
union {
DWORD   Characteristics;     // 0 for terminating null import descriptor
DWORD   OriginalFirstThunk; // RVA 指向INT (PIMAGE_THUNK_DATA)
};
DWORD   TimeDateStamp;    
DWORD   ForwarderChain;     // -1 if no forwarders
DWORD   Name;            //dll 名称
DWORD   FirstThunk;         //指向引入函数真实地址单元处的RVA  IAT
} IMAGE_IMPORT_DESCRIPTOR;
typedef IMAGE_IMPORT_DESCRIPTOR UNALIGNED *PIMAGE_IMPORT_DESCRIPTOR;


typedef struct _IMAGE_THUNK_DATA32 {
union {
DWORD ForwarderString;      // PBYTE 
DWORD Function;             // PDWORD
DWORD Ordinal;               //数据
DWORD AddressOfData;        // PIMAGE_IMPORT_BY_NAME
} u1;
} IMAGE_THUNK_DATA32;
typedef IMAGE_THUNK_DATA32 * PIMAGE_THUNK_DATA32;

//当一个函数以序号导入.MAGE_THUNK_DATA结构中的AddressOfData最高位被设成1.用16进制表示为(0x80000000)
//如果一个函数以名称导入.IMAGE_THUNK_DATA结构中的Ordinal域就包含一个RVA.这个RVA指向一个IMAGE_IMPORT_BY_NAME 结构.该结构保存了一个引入函数的相关信息：例如MSVCR90.dll

typedef struct _IMAGE_IMPORT_BY_NAME {
WORD    Hint; //序列号
BYTE    Name[1];//函数名称
} IMAGE_IMPORT_BY_NAME, *PIMAGE_IMPORT_BY_NAME;

//名字前面的两个字节代表的是函数在dll中的序号，方便以后快速索引到

//INT 和IAT数组在一开始的时候，里面存放的地址都是一样的，他们都是指向所调用函数的名字的字符串。
//而在加载到内存的时候，IAT的值会发生变换，它的值存放的是dll中函数实际被调用的地址，在加载到内存后，就只需要保存IAT就可以了，利用它来调用函数

*****************************************************************/
