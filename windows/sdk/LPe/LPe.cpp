#include "StdAfx.h"
#include "LPe.h"

static LPeStrVar config[128]={
	//DOS头IMAG_DOS_HEADER
	{ "e_magic",    "DOS头标志0x4D5A(MZ)"  },
	{ "e_cblp",     "文件中最后一页的字节数"  },
	{ "e_cp",       "文件中的分页数"  },
	{ "e_crlc",     "重定位表的指针数" },
	{ "e_cparhdr",  "头部长度，以段落为单位" },
	{ "e_minalloc", "所需的最大附加段"},
	{ "e_ss",       "初始的SS值"},
	{ "e_sp",       "初始的SP值" },
	{ "e_csum",     "补码校验值"},
	{ "e_ip",       "初始的IP值"},
	{ "e_cs",       "初始的CS值"},
	{ "e_lfarlc",   "重定位表的字节偏移量"},
	{ "e_ovno",     "覆盖号"},
	{ "e_res",      "保留字节"},
	{ "e_oemid",    "OEM标识符"},
	{ "e_oeminfo",  "OEM信息"},
	{ "e_res2",     "保留字"},
	{ "e_lfanew",   "PE头相对于文件的偏移"},

	//NT头IMAGE_NT_HEADERS

	{ "Signature",          "PE文件签名 0x00004550(PE\0\0)"},
	{ "FileHeader",         "PE文件头" },
	{ "OptionalHeader",     "PE扩展头"},

	//PE文件头IMAGE_FILE_HEADER

	{ "Machine",              "运行平台"},
	{ "NumberOfSections",     "PE中段的数量"},
	{ "TimeDateStamp",        "文件创建时间，从1970年1月1日0:00 以来的总秒数"},
	{ "PointerToSymbolTable", "调试符号表指针" },
	{ "NumberOfSymbols",      "调试符号数目"},
	{ "SizeOfOptionalHeader", "扩展头长度"},
	{ "Characteristics",      "属性"},

	//PE扩展头IMAGE_OPTIONAL_HEADER

	{ "Magic",                           "头类型0x10B(32位),0x20B(64位)，0x107(ROM Image)"},
	{ "MajorLinkerVersion",              "连接器主版本号"},
	{ "MinorLinkerVersion",              "连接器次版本号"},
	{ "SizeOfCode",                      "所有代码段的总和大小"},
	{ "SizeOfInitializedData",           "所有包含已初始化数据的段的总和大小"},
	{ "SizeOfUninitializedData",         "所有包含未初始化数据的段的总和大小"},
	{ "AddressOfEntryPoint",             "执行入口点的RVA"},
	{ "BaseOfCode",                      "加载都内存后代码段的起始RVA"},
	{ "BaseOfData",                      "加载到内存后数据段的起始RVA，64位PE不存在这个域"},
	{ "ImageBase",                       "PE被加载的期望基地址"},
	{ "SectionAlignment",                "内存中段对齐粒度，段起始地址均始于此值的整数倍"},
	{ "FileAlignment",                   "文件中段对齐粒度，段起始地址均始于此值的整数倍"},
	{ "MajorOperatingSystemVersion",     "期望的操作系统主版本号" },
	{ "MinorOperatingSystemVersion",     "期望的操作系统的次版本号"},
	{ "MajorImageVersion",               "PE文件的主版本号，可通过连接器/VERSION选项设置" },
	{ "MinorImageVersion",               "PE文件次版本号"},
	{ "MajorSubsystemVersion",           "PE要求的子操作系统的主版本号"},
	{ "MinorSubsystemVersion",           "PE要求的子操作系统的次版本号" },
	{ "Win32VersionValue",               "不被使用的域，需设为0"},
	{ "SizeOfImage",                     "映像文件大小，表示加载文件时系统必须保留的内存大小"},
	{ "SizeOfHeaders",                   "PE头和段表的总大小，被调整为文件对齐大小的整数倍" },
	{ "CheckSum",                        "映像的校验和，IMAGEHLP.DLL中的CheckSumMappedFile函数可以计算出这个值"},
	{ "Subsystem",                       "可执行文件期望的子系统枚举值，只针对EXE" },
	{ "DllCharacteristics",              "标记DLL的特性，对应于IMAGE_DLLCHARACTERISTICS_xxx定义" },
	{ "SizeOfStackReserve",              "在EXE文件中，为线程保留的堆栈大小。缺省是1MB，但并不是所有的内存一开始都被提交"  },
	{ "SizeOfStackCommit",               "在EXE文件中，为堆栈初始提交的内存数量。缺省情况下，这个域是4KB"  },
	{ "SizeOfHeapReserve",               "在EXE文件中，为默认进程堆初始保留的内存大小。缺省是1MB" },
	{ "SizeOfHeapCommit",                "在EXE文件中，提交到堆的内存大小。缺省情况下，这里的值是4KB" },
	{ "LoaderFlags",                     "不适用的域，必须为0"  },
	{ "NumberOfRvaAndSizes",             "IMAGE_DATA_DIRECTORY结构数组。此域包含了这个数组的元素个数。自从最早的Windows NT发布以来这个域的值一直是16"  },
	{ "DataDirectory",                   "IMAGE_DATA_DIRECTORY结构数组" },

	//段头IMAGE_SECTION_HEADER

	{ "Name",                      "段名" },
	{ "Misc",                      "段大小" },
	{ "VirtualAddress",            "段RVA" },
	{ "SizeOfRawData",             "段占用映像的大小，这个size是以 0x200 为单位的" },
	{ "PointerToRawData",          "段在映像中的物理位置，即是：file 位置，而非 virtual 位置" },
	{ "PointerToRelocations",      "IMAGE_DATA_DIRECTORY结构数组" },
	{ "PointerToLinenumbers",      "IMAGE_DATA_DIRECTORY结构数组"},
	{ "NumberOfRelocations",       "IMAGE_DATA_DIRECTORY结构数组" },
	{ "NumberOfLinenumbers",       "IMAGE_DATA_DIRECTORY结构数组" },

	//导出表IMAGE_EXPORT_DIRECTORY

	//导入表IMAGE_IMPORT_DIRECTORY


	//#define IMAGE_DOS_SIGNATURE                 0x5A4D      // MZ

	{ "IMAGE_DOS_SIGNATURE",       "0x5A4D(MZ)"},

	//#define IMAGE_NT_SIGNATURE                  0x00004550  // PE00

	{ "IMAGE_NT_SIGNATURE",       "0x00004550(PE00)" },

	//Machine运行平台

	{ "IMAGE_FILE_MACHINE_UNKNOWN",       "UNKNOWN"},   //#define IMAGE_FILE_MACHINE_UNKNOWN           0
	{ "IMAGE_FILE_MACHINE_I386",          "i386" },      //#define IMAGE_FILE_MACHINE_I386                   0x014c  // Intel 386.
	{ "IMAGE_FILE_MACHINE_ALPHA",         "Alpha" },     //#define IMAGE_FILE_MACHINE_ALPHA                0x0184  // Alpha_AXP
	{ "IMAGE_FILE_MACHINE_POWERPC",       "IBM PowerPc" },//#define IMAGE_FILE_MACHINE_POWERPC            0x01F0  // IBM PowerPC Little-Endian
	{ "IMAGE_FILE_MACHINE_AMD64",         "AMD64" },      //#define IMAGE_FILE_MACHINE_AMD64                0x8664  // AMD64 (K8)  


	//Image文件类型Characteristics，以 IMAGE_FILE_XXX 开头，定义于WinNT.h

	{ "IMAGE_FILE_RELOCS_STRIPPED",          "重定向信息移除" },  //#define IMAGE_FILE_RELOCS_STRIPPED              0x0001
	{ "IMAGE_FILE_EXECUTABLE_IMAGE",         "文件是可执行文件" },  //#define IMAGE_FILE_EXECUTABLE_IMAGE          0x0002
	{ "IMAGE_FILE_LINE_NUMS_STRIPPED",       "行号被移除"},  //#define IMAGE_FILE_LINE_NUMS_STRIPPED        0x0004
	{ "IMAGE_FILE_LOCAL_SYMS_STRIPPED",      "局部符号信息被移除" },  //#define IMAGE_FILE_LOCAL_SYMS_STRIPPED     0x0008
	{ "IMAGE_FILE_AGGRESIVE_WS_TRIM",        "工作组被修整" },  //#define IMAGE_FILE_AGGRESIVE_WS_TRIM         0x0010
	{ "IMAGE_FILE_LARGE_ADDRESS_AWARE",      "使用大地址空间模式" },  //#define IMAGE_FILE_LARGE_ADDRESS_AWARE  0x0020 
	{ "IMAGE_FILE_BYTES_REVERSED_LO",        "机器字节顺序被转向"},  //#define IMAGE_FILE_BYTES_REVERSED_LO         0x0080 
	{ "IMAGE_FILE_32BIT_MACHINE",            "期望机器为32位机" },  //#define IMAGE_FILE_32BIT_MACHINE                 0x0100
	{ "IMAGE_FILE_DEBUG_STRIPPED",           "调试信息被移除" },  //#define IMAGE_FILE_DEBUG_STRIPPED               0x0200
	{ "IMAGE_FILE_REMOVABLE_RUN_FROM_SWAP",  "程序不能运行于可移动介质中" },  //#define IMAGE_FILE_REMOVABLE_RUN_FROM_SWAP   0x0400
	{ "IMAGE_FILE_NET_RUN_FROM_SWAP",        "程序不能在网上运行" },  //#define IMAGE_FILE_NET_RUN_FROM_SWAP        0x0800 
	{ "IMAGE_FILE_SYSTEM",                   "文件是系统文件，如驱动程序"},  //#define IMAGE_FILE_SYSTEM                            0x1000
	{ "IMAGE_FILE_DLL",                      "文件是动态链接库" },  //#define IMAGE_FILE_DLL                                 0x2000
	{ "IMAGE_FILE_UP_SYSTEM_ONLY",           "文件被设计为不能运行于多处理器系统" },  //#define IMAGE_FILE_UP_SYSTEM_ONLY              0x4000
	{ "IMAGE_FILE_BYTES_REVERSED_HI",        "文件字节顺序如果不为机器所期望，读出前需进行交换"},  //#define IMAGE_FILE_BYTES_REVERSED_HI         0x8000 

	//Magic预定义，在 WinNT.h

	{ "IMAGE_NT_OPTIONAL_HDR32_MAGIC",        "PE32"},//#define IMAGE_NT_OPTIONAL_HDR32_MAGIC      0x10b
	{ "IMAGE_NT_OPTIONAL_HDR64_MAGIC",        "PE32+" },//#define IMAGE_NT_OPTIONAL_HDR64_MAGIC      0x20b
	{ "IMAGE_ROM_OPTIONAL_HDR_MAGIC",         "ROM Image" },//#define IMAGE_ROM_OPTIONAL_HDR_MAGIC       0x107

	//Directory Entries 预定义 table

	{ "IMAGE_DIRECTORY_ENTRY_EXPORT",           "export table" }, //导出表
	{ "IMAGE_DIRECTORY_ENTRY_IMPORT",           "import table" }, //导入表
	{ "IMAGE_DIRECTORY_ENTRY_RESOURCE",         "resource table" },//资源
	{ "IMAGE_DIRECTORY_ENTRY_EXCEPTION",        "exception table" },//异常
	{ "IMAGE_DIRECTORY_ENTRY_SECURITY",         "certificate table"},//安全
	{ "IMAGE_DIRECTORY_ENTRY_BASERELOC",        "base relocation table" },//重定位
	{ "IMAGE_DIRECTORY_ENTRY_DEBUG",            "debug" },//调试信息
	{ "IMAGE_DIRECTORY_ENTRY_COPYRIGHT",        "x86 usage" },//版权信息
	{ "IMAGE_DIRECTORY_ENTRY_ARCHITECTURE",     "architecute" },//版权信息
	{ "IMAGE_DIRECTORY_ENTRY_GLOBALPTR",        "global pointer" },//
	{ "IMAGE_DIRECTORY_ENTRY_TLS",              "TLS table"},//线程局部存储区表
	{ "IMAGE_DIRECTORY_ENTRY_LOAD_CONFIG",      "load configuration table"},//
	{ "IMAGE_DIRECTORY_ENTRY_BOUND_IMPORT",     "bound import" },//
	{ "IMAGE_DIRECTORY_ENTRY_IAT",              "import address table" },//导入函数地址表
	{ "IMAGE_DIRECTORY_ENTRY_DELAY_IMPORT",     "delay import descriptor" },//延迟导入表
	{ "IMAGE_DIRECTORY_ENTRY_COM_DESCRIPTOR",   "CLR runtime header" },//

	//Section 段

	{ ".text",     "CLR runtime header" },
	{ ".rdata",    "CLR runtime header" },
	{ ".data",     "CLR runtime header" },
	{ ".pdata",    "CLR runtime header"},
	{ ".tls",      "CLR runtime header" },
	{ ".gfids",    "CLR runtime header" },
	{ ".rsrc",     "CLR runtime header"  },
	{ ".reloc",    "CLR runtime header"  },


	//段描述符 Section Characteristics 

	{ "IMAGE_SCN_CNT_CODE",                 "Section contains code" },
	{ "IMAGE_SCN_CNT_INITIALIZED_DATA",     "Section contains initialized data" },
	{ "IMAGE_SCN_CNT_UNINITIALIZED_DATA",   "Section contains uninitialized data"},
	{ "IMAGE_SCN_LNK_NRELOC_OVFL",          "Section contains extended relocations" },
	{ "IMAGE_SCN_MEM_DISCARDABLE",          "Section can be discarded" },
	{ "IMAGE_SCN_MEM_NOT_CACHED",           "Section is not cachable" },
	{ "IMAGE_SCN_MEM_NOT_PAGED",            "Section is not pageable" },
	{ "IMAGE_SCN_MEM_SHARED",               "Section is shareable"},
	{ "IMAGE_SCN_MEM_EXECUTE",              "Section is executable" },
	{ "IMAGE_SCN_MEM_READ",                 "Section is readable" },
	{ "IMAGE_SCN_MEM_WRITE",                "Section is writeable"  }


};

//


static const char* szResName[0x11] = { 0, "鼠标指针", "位图", "图标", "菜单", "对话框", "字符串列表",
	"字体目录", "字体", "快捷键", "非格式化资源", "消息列表", "鼠标指针组","zz", "图标组","xx", "版本信息"};



LPe::LPe(void)
{
	this->m_pConfig=config;

}


LPe::~LPe(void)
{
}

//32/64
PVOID LPe::MapView( const TCHAR* ImagePath )
{
	//1、创建文件内核对象
	HANDLE hPe=CreateFile(ImagePath,GENERIC_READ|GENERIC_EXECUTE,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
	if (INVALID_HANDLE_VALUE == hPe) return NULL;

	//获取文件大小、
	LARGE_INTEGER ImageSize={0};
	BOOL  re=GetFileSizeEx(hPe,&ImageSize);
	if (re&&ImageSize.QuadPart == false) return NULL;

	//2、创建映射内核对象
	HANDLE hPeM=CreateFileMapping(hPe,NULL,PAGE_EXECUTE_READ,0,0,NULL);//使用当前文件大小创建
	if(NULL==hPeM){CloseHandle(hPe);return NULL;}

	//3、建立映射视图
	PVOID peAddr=MapViewOfFile(hPeM,FILE_MAP_COPY,0,0,0);//将文件从头到尾整体映射
	if(peAddr==NULL){CloseHandle(hPe);CloseHandle(hPeM);return NULL;}
	return peAddr;

}

//32/64
BOOL LPe::IsPe( PVOID ImageBase )
{
	
	if(ImageBase==NULL)  return FALSE;
	if(PIMAGE_DOS_HEADER(ImageBase)->e_magic!=IMAGE_DOS_SIGNATURE) return FALSE;
	return TRUE;

}

//32/64

//32/64
BOOL LPe::IsPe64( PVOID ImageBase )
{
	PIMAGE_OPTIONAL_HEADER pOptionalHeader=this->GetOptionalHeader(ImageBase);
	if(pOptionalHeader==NULL) return FALSE;
	if(pOptionalHeader->Magic==0x020b)	return TRUE;
	return FALSE;

}


//32/64
void LPe::GetExportTable( PVOID ImageBase,std::vector<LPeProc>&ProcVector )
{
	PIMAGE_EXPORT_DIRECTORY pExportEntry=this->GetExportTableEntry(ImageBase);
	if(pExportEntry==NULL)  return;
	DWORD dwProcNum=pExportEntry->NumberOfFunctions;
	DWORD dwNameNum=pExportEntry->NumberOfNames;
	DWORD OrdinalBase=pExportEntry->Base;
	PVOID ProcAddrVarArr=this->RvaToAddr(ImageBase,pExportEntry->AddressOfFunctions,0);
	PVOID NameVarArr=this->RvaToAddr(ImageBase,pExportEntry->AddressOfNames,0);
	WORD* OrdinalArr=(WORD*)this->RvaToAddr(ImageBase,pExportEntry->AddressOfNameOrdinals,0);
	ProcVector.clear();
	LPeProc proc={0};
	for(DWORD i=0;i<dwProcNum;i++)
	{
		ZeroMemory(&proc,sizeof(LPeProc));
		proc.Var=((PULONG)ProcAddrVarArr)[i];
		proc.Ordinal=i+OrdinalBase;
		proc.Hint=i;
		proc.ProcName=NULL;
		if(i<dwNameNum)
		{
		    for(DWORD j=0;j<dwNameNum;j++)
			{
			   if(OrdinalArr[j]==i)
			   {
				   proc.ProcName=(CHAR*)this->RvaToAddr(ImageBase,((PULONG)NameVarArr)[j],0);
			   }
			}
			
		}
		ProcVector.push_back(proc);
	}
}


//32/64
void LPe::GetImportTable( PVOID ImageBase,std::vector<LPeModule>&ModuleVector )
{
	PIMAGE_IMPORT_DESCRIPTOR pImportDesc=this->GetImportTableEntry(ImageBase);
	if(pImportDesc==NULL)   return ;
	LPeModule module;
	LPeProc proc={0};
	PIMAGE_THUNK_DATA pFirstThunk=NULL;
	PIMAGE_THUNK_DATA pOriginalThunk=NULL;
	for(DWORD i=0;i<ModuleVector.size();i++)
	{
		ModuleVector[i].ProcVector.clear();
	}
	ModuleVector.clear();

    while(pImportDesc->Characteristics&&pImportDesc->Name&&pImportDesc->FirstThunk)
	{
	    module.Name=NULL;
		module.ProcVector.clear();
		pOriginalThunk=(PIMAGE_THUNK_DATA)this->RvaToAddr(ImageBase,pImportDesc->OriginalFirstThunk,0);
		if(pOriginalThunk)
		{
		  while(pOriginalThunk->u1.Ordinal)
		  {
		      ZeroMemory(&proc,sizeof(LPeProc));
			  if(IMAGE_SNAP_BY_ORDINAL(pOriginalThunk->u1.Ordinal))
			  {
			      proc.Ordinal=IMAGE_ORDINAL(pOriginalThunk->u1.Ordinal);
				  proc.ProcName=NULL;
			  }else{
				  
				  proc.ProcName=(CHAR*)((PIMAGE_IMPORT_BY_NAME)this->RvaToAddr(ImageBase,pOriginalThunk->u1.AddressOfData,0))->Name;
				  proc.Hint=((PIMAGE_IMPORT_BY_NAME)this->RvaToAddr(ImageBase,pOriginalThunk->u1.AddressOfData,0))->Hint;
				  proc.Ordinal=0;
				  proc.Var=0;

			  }
			  module.ProcVector.push_back(proc);

			  pOriginalThunk+=1;
		  }
		  module.Name=(CHAR*)RvaToAddr(ImageBase,pImportDesc->Name,0);
		  ModuleVector.push_back(module);
		}
		pImportDesc+=1;
	}

}



//32/64
BOOL LPe::LoadModule( PVOID lpBuffer,HANDLE hParam/*=NULL*/ )
{
	HANDLE hParams=NULL;
	SIZE_T dwMapSize=0;
	HMODULE hModule=this->EnableModule(lpBuffer,&dwMapSize);
	if(hModule==NULL)  return FALSE;
	PIMAGE_NT_HEADERS pNtHeader=this->GetNtHeader(hModule);
	if(pNtHeader==NULL)
	{
		VirtualFree( hModule, dwMapSize, MEM_RELEASE );
	    return FALSE ;
	}
	BOOL Re=TRUE;
	ModuleMain  DLLMian=NULL;
	if(pNtHeader->FileHeader.Characteristics&IMAGE_FILE_DLL)//为DLL才加载运行
	{

		LPCSTR pszDllName=NULL;
		if(this->EnableImportTable(hModule,&pszDllName))
		{
			//处理重定位
			if(this->EnableRelocateTable(hModule))
			{
				DLLMian=(ModuleMain)RVA(hModule,pNtHeader->OptionalHeader.AddressOfEntryPoint);
				hParams=(HANDLE) hModule;
				if(hParam) hParams=hParam;
				Re=DLLMian(hParams,DLL_PROCESS_ATTACH,0);
			}
		}

	}else{

		VirtualFree( hModule, dwMapSize, MEM_RELEASE );
		return FALSE ;
	}

	if(!Re)
	{
	     DLLMian(hModule,DLL_PROCESS_DETACH,0);
		 VirtualFree( hModule, dwMapSize, MEM_RELEASE );
	}
	return TRUE;
}


//32/64
void LPe::EnumResource( PVOID ImageBase,std::vector<LPeResource>&ResVector )
{
	PIMAGE_RESOURCE_DIRECTORY pResEntry=this->GetResourceTableEntry(ImageBase);
	if(pResEntry==NULL) return;
	ResVector.clear();
	this->EnumEntryResource(0,pResEntry,0,ResVector);
}


BOOL LPe::UpdatePeResource( LPCTSTR lpFileName,LPCTSTR lpType,LPCTSTR lpName,WORD wLang,LPVOID lpData,DWORD dwSize )
{
	if(lpData==NULL && dwSize>0) return FALSE;

	BOOL bDelete=FALSE;
	if(dwSize==0) bDelete=TRUE;
	HANDLE hPe=::BeginUpdateResource(lpFileName,bDelete);

	if(hPe==NULL) return FALSE;

	if(!::UpdateResource(hPe,lpType,lpName,wLang,lpData,dwSize)) return FALSE;

	if(!::EndUpdateResource(hPe,FALSE)) return FALSE;

	return TRUE;
}



BYTE* LPe::FindPeResource(LPCTSTR lpFileName,LPCTSTR lpType,LPCTSTR lpName,PDWORD pDwSize)
{

	PVOID ImageBase=this->MapView(lpFileName);
	if(ImageBase==NULL) return NULL;

	PIMAGE_RESOURCE_DIRECTORY pResEntry=this->GetResourceTableEntry(ImageBase);
	PIMAGE_RESOURCE_DIRECTORY pResEntry1=NULL;
	PIMAGE_RESOURCE_DIRECTORY pResEntry2=NULL;
	*pDwSize=0;
	if(pResEntry==NULL) return NULL;

	DWORD NumOfResuoce=pResEntry->NumberOfIdEntries+pResEntry->NumberOfNamedEntries;
	DWORD NumOfResuoce1=0;
	DWORD NumOfResuoce2=0;

	PIMAGE_RESOURCE_DIRECTORY_ENTRY  pEntry=(PIMAGE_RESOURCE_DIRECTORY_ENTRY)(pResEntry+1);
	PIMAGE_RESOURCE_DIRECTORY_ENTRY  pEntry1=NULL;
	PIMAGE_RESOURCE_DIRECTORY_ENTRY  pEntry2=NULL;
	PIMAGE_RESOURCE_DIR_STRING_U     pDir=NULL;
	PIMAGE_RESOURCE_DATA_ENTRY       pDataEntry=NULL;
	LPeResource Res={0};

	for(DWORD i=0;i<NumOfResuoce;i++)
	{

		if((!pEntry[i].NameIsString) && (pEntry[i].Id==(WORD)lpType))
		{
			if(pEntry[i].DataIsDirectory)
			{
				pResEntry1=(PIMAGE_RESOURCE_DIRECTORY)RVA(pResEntry,pEntry[i].OffsetToDirectory);
				NumOfResuoce1=pResEntry1->NumberOfIdEntries+pResEntry1->NumberOfNamedEntries;
				pEntry1=(PIMAGE_RESOURCE_DIRECTORY_ENTRY)(pResEntry1+1);
				for(DWORD j=0;j<NumOfResuoce1;j++)
				{
				
					if(pEntry1[j].NameIsString)
					{
					   pDir=(PIMAGE_RESOURCE_DIR_STRING_U)RVA(pResEntry,pEntry1[j].NameOffset);

					   if(_memicmp(lpName,pDir->NameString,pDir->Length*sizeof(WCHAR))==0)
					   {

						   if(pEntry1[j].DataIsDirectory)
						   {
						   
							   pResEntry2=(PIMAGE_RESOURCE_DIRECTORY)RVA(pResEntry,pEntry1[j].OffsetToDirectory);
							   NumOfResuoce2=pResEntry2->NumberOfIdEntries+pResEntry2->NumberOfNamedEntries;
							   pEntry2=(PIMAGE_RESOURCE_DIRECTORY_ENTRY)(pResEntry2+1);

							   for(DWORD k=0;k<NumOfResuoce2;k++)
							   {
								   if(!pEntry2[k].DataIsDirectory)
								   {
								   
									   pDataEntry=(PIMAGE_RESOURCE_DATA_ENTRY)RVA(pResEntry,pEntry2[k].OffsetToData);
									   *pDwSize=pDataEntry->Size;
									   return (BYTE*)this->RvaToAddr(ImageBase,pDataEntry->OffsetToData,pDataEntry->Size);

								   }

							   }
							  
						   }

					  }

				  }

			   }
		     

		   }

	  }

	}
	return NULL;

}



BOOL LPe::ReplaceIcon(LPCTSTR lpPeFile, LPCTSTR lpIconFile)
{
	HANDLE    hICO;
	//打开硬盘上的图标文件
	if (!(hICO = ::CreateFile(lpIconFile, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL)))
	{
		return FALSE;
	}
	LONG    lOffset;    //资源在文件中的偏移量
	DWORD    dwSize;        //加载后资源的大小
	DWORD    dwReadByte;    //读取文件时实际读取大小，API强制要求。其实没用……
	LPVOID    lpRes;        //指向更新RT_ICON的资源
	LPVOID    lpGIco;        //指向更新RT_GROUP_ICON的资源
	CONST BYTE byGSize = 0x18;    //RT_GROUP_ICON资源的大小，为常数。
	//分配RT_GROUP_ICON资源的内存。
	if (!(lpGIco = new BYTE[byGSize]))  {::CloseHandle(hICO); return FALSE;}
	memset(lpGIco, 0, byGSize);//清零RT_GROUP_ICON资源内存
	::ReadFile(hICO, lpGIco, 0x06, &dwReadByte, NULL);//从文件中读取RT_GROUP_ICON资源头
	::ReadFile(hICO, (LPVOID)((BYTE*)lpGIco + 0x08), 0x0C, &dwReadByte, NULL);//从文件中读取RT_GROUP_ICON资源
	//获取ICO资源的大小。
	memcpy((void*)&dwSize, (void*)((BYTE*)lpGIco + 0x10), sizeof(DWORD));
	//获取ICO资源的偏移量。
	::ReadFile(hICO, (void*)&lOffset, sizeof(LONG), &dwReadByte, NULL);
	//分配ICO资源的内存。
	if (!(lpRes = new BYTE[dwSize])) {delete[] lpGIco; ::CloseHandle(hICO); return FALSE;}
	//偏移文件指针
	::SetFilePointer(hICO, lOffset, NULL, FILE_BEGIN);
	//读取图标资源到内存。
	::ReadFile(hICO, lpRes, dwSize, &dwReadByte, NULL);
	::CloseHandle(hICO);
	//打开要更改图标的可执行文件。
	HANDLE    hApp;
	if (NULL == (hApp = ::BeginUpdateResource(lpPeFile, NULL)))
	{
		delete[] lpGIco;
		delete[] lpRes;
		return FALSE;
	}
	//标记更新资源
	BOOL bRet=::UpdateResource(hApp, RT_GROUP_ICON, MAKEINTRESOURCE(1), 0, lpGIco, byGSize);
	bRet=::UpdateResource(hApp, RT_ICON, MAKEINTRESOURCE(1), 0, lpRes, dwSize);
	DWORD erro = GetLastError();

	//写入新资源
	if (!::EndUpdateResource(hApp, FALSE))
	{
		delete[] lpGIco;
		delete[] lpRes;
		return FALSE;
	}
	delete[] lpGIco;
	delete[] lpRes;
	return TRUE;
}


void LPe::GetVersion( LPCTSTR lpPeFile, LPEVersion* pVersion )
{
	//1、判断是否存在版本信息
	DWORD dwHandle=0;
	DWORD dwSize=0;
	dwSize=GetFileVersionInfoSize(lpPeFile,&dwHandle);
	if(dwSize==0) return;

	//2、获取原版本信息
	LPBYTE lpBuffer= new BYTE[dwSize];
	if(lpBuffer==NULL) return;
	memset(lpBuffer,0,dwSize);
	if(!GetFileVersionInfo(lpPeFile,dwHandle,dwSize,lpBuffer)) return;

	//替换版本信息实现
	PVS_VERSIONINFO pVsInfo = (PVS_VERSIONINFO)lpBuffer;
	Translate* trans;
	UINT uTemp;
	DWORD dwVer[4]={0};
	if(VerQueryValue(lpBuffer,TEXT("\\VarFileInfo\\Translation"),(LPVOID*)&trans,&uTemp))
	{
		LPVOID lpStringBuf=NULL;
		DWORD dwStringLen=0;
		TCHAR szTemp[MAX_PATH]={0};
		wchar_t szVersion[MAX_PATH]={0};
		LPVOID lpFixedBuf=NULL;
		DWORD dwFixedLen=0;

		if(VerQueryValue(lpBuffer,TEXT("\\"),&lpFixedBuf,(PUINT)&dwFixedLen))
		{
			//数字版本号
			VS_FIXEDFILEINFO* pFixedInfo = (VS_FIXEDFILEINFO*)lpFixedBuf;  

			DWORD dwFMs=0;
			DWORD dwFLs=0;
			DWORD dwPMs=0;
			DWORD dwPLs=0;
			dwFMs = pFixedInfo->dwFileVersionMS;
			dwFLs = pFixedInfo->dwFileVersionLS;
			dwPMs = pFixedInfo->dwProductVersionMS;
			dwPLs = pFixedInfo->dwProductVersionLS;
			dwVer[0] = HIWORD(dwFMs);  
			dwVer[1] = LOWORD(dwFMs); 
			dwVer[2] = HIWORD(dwFLs);  
			dwVer[3] = LOWORD(dwFLs);

			//
			swprintf_s( szVersion, MAX_PATH - 1, L"%d. %d. %d. %d", dwVer[0], dwVer[1], dwVer[2], dwVer[3] );  
			pVersion->FileVersion = szVersion;

			//
			memset( szVersion, 0, MAX_PATH*sizeof(wchar_t));
			dwVer[0] = HIWORD(dwPMs);  
			dwVer[1] = LOWORD(dwPMs); 
			dwVer[2] = HIWORD(dwPLs);  
			dwVer[3] = LOWORD(dwPLs);
			swprintf_s( szVersion, MAX_PATH - 1, _T("%d. %d. %d. %d"), dwVer[0], dwVer[1], dwVer[2], dwVer[3] );  
			pVersion->ProductVersion = szVersion;



			char* buf = NULL;

			//公司名称
			memset(szTemp, 0, MAX_PATH * sizeof(TCHAR));
			_stprintf_s(szTemp, MAX_PATH - 1, _T("\\StringFileInfo\\%04x%04x\\CompanyName"), trans->ts.wLanguage, trans->ts.wCodePage);
			if (VerQueryValue(lpBuffer, szTemp, &lpStringBuf, (PUINT)&dwStringLen))
			{
				buf = new char[(dwStringLen+1)*sizeof(wchar_t)];
				if (buf)
				{
					memset(buf,0, (dwStringLen + 1)*sizeof(wchar_t));
					memcpy(buf, lpStringBuf, dwStringLen*sizeof(wchar_t));
					pVersion->CompanyName = (wchar_t*)buf;
					delete[] buf;
				}
				
			}

			//描述
			memset(szTemp, 0, MAX_PATH * sizeof(TCHAR));
			_stprintf_s(szTemp, MAX_PATH - 1, _T("\\StringFileInfo\\%04x%04x\\FileDescription"), trans->ts.wLanguage, trans->ts.wCodePage);
			if (VerQueryValue(lpBuffer, szTemp, &lpStringBuf, (PUINT)&dwStringLen))
			{
				buf = new char[(dwStringLen + 1) * sizeof(wchar_t)];
				if (buf)
				{
					memset(buf, 0, (dwStringLen + 1) * sizeof(wchar_t));
					memcpy(buf, lpStringBuf, dwStringLen * sizeof(wchar_t));
					pVersion->FileDescription = (wchar_t*)buf;
					delete[] buf;
				}

			}

			//版权
			memset(szTemp, 0, MAX_PATH * sizeof(TCHAR));
			_stprintf_s(szTemp, MAX_PATH - 1, _T("\\StringFileInfo\\%04x%04x\\LegalCopyright"), trans->ts.wLanguage, trans->ts.wCodePage);
			if (VerQueryValue(lpBuffer, szTemp, &lpStringBuf, (PUINT)&dwStringLen))
			{
				buf = new char[(dwStringLen + 1) * sizeof(wchar_t)];
				if (buf)
				{
					memset(buf, 0, (dwStringLen + 1) * sizeof(wchar_t));
					memcpy(buf, lpStringBuf, dwStringLen * sizeof(wchar_t));
					pVersion->LegalCopyright = (wchar_t*)buf;
					delete[] buf;
				}

			}

			//原始文件名
			memset(szTemp, 0, MAX_PATH * sizeof(TCHAR));
			_stprintf_s(szTemp, MAX_PATH - 1, _T("\\StringFileInfo\\%04x%04x\\InternalName"), trans->ts.wLanguage, trans->ts.wCodePage);
			if (VerQueryValue(lpBuffer, szTemp, &lpStringBuf, (PUINT)&dwStringLen))
			{
				buf = new char[(dwStringLen + 1) * sizeof(wchar_t)];
				if (buf)
				{
					memset(buf, 0, (dwStringLen + 1) * sizeof(wchar_t));
					memcpy(buf, lpStringBuf, dwStringLen * sizeof(wchar_t));
					pVersion->InternalName = (wchar_t*)buf;
					delete[] buf;
				}

			}

			//合法商标
			memset(szTemp, 0, MAX_PATH * sizeof(TCHAR));
			_stprintf_s(szTemp, MAX_PATH - 1, _T("\\StringFileInfo\\%04x%04x\\LegalTrademarks"), trans->ts.wLanguage, trans->ts.wCodePage);
			if (VerQueryValue(lpBuffer, szTemp, &lpStringBuf, (PUINT)&dwStringLen))
			{
				buf = new char[(dwStringLen + 1) * sizeof(wchar_t)];
				if (buf)
				{
					memset(buf, 0, (dwStringLen + 1) * sizeof(wchar_t));
					memcpy(buf, lpStringBuf, dwStringLen * sizeof(wchar_t));
					pVersion->LegalTrademarks = (wchar_t*)buf;
					delete[] buf;
				}

			}

			//文件名称
			memset(szTemp, 0, MAX_PATH * sizeof(TCHAR));
			_stprintf_s(szTemp, MAX_PATH - 1, _T("\\StringFileInfo\\%04x%04x\\OriginalFileName"), trans->ts.wLanguage, trans->ts.wCodePage);
			if (VerQueryValue(lpBuffer, szTemp, &lpStringBuf, (PUINT)&dwStringLen))
			{
				buf = new char[(dwStringLen + 1) * sizeof(wchar_t)];
				if (buf)
				{
					memset(buf, 0, (dwStringLen + 1) * sizeof(wchar_t));
					memcpy(buf, lpStringBuf, dwStringLen * sizeof(wchar_t));
					pVersion->OriginalFileName = (wchar_t*)buf;
					delete[] buf;
				}

			}

			//个人内部版本说明
			memset(szTemp, 0, MAX_PATH * sizeof(TCHAR));
			_stprintf_s(szTemp, MAX_PATH - 1, _T("\\StringFileInfo\\%04x%04x\\PrivateBuild"), trans->ts.wLanguage, trans->ts.wCodePage);
			if (VerQueryValue(lpBuffer, szTemp, &lpStringBuf, (PUINT)&dwStringLen))
			{
				buf = new char[(dwStringLen + 1) * sizeof(wchar_t)];
				if (buf)
				{
					memset(buf, 0, (dwStringLen + 1) * sizeof(wchar_t));
					memcpy(buf, lpStringBuf, dwStringLen * sizeof(wchar_t));
					pVersion->PrivateBuild = (wchar_t*)buf;
					delete[] buf;
				}

			}

			//产品名称
			memset(szTemp, 0, MAX_PATH * sizeof(TCHAR));
			_stprintf_s(szTemp, MAX_PATH - 1, _T("\\StringFileInfo\\%04x%04x\\ProductName"), trans->ts.wLanguage, trans->ts.wCodePage);
			if (VerQueryValue(lpBuffer, szTemp, &lpStringBuf, (PUINT)&dwStringLen))
			{
				buf = new char[(dwStringLen + 1) * sizeof(wchar_t)];
				if (buf)
				{
					memset(buf, 0, (dwStringLen + 1) * sizeof(wchar_t));
					memcpy(buf, lpStringBuf, dwStringLen * sizeof(wchar_t));
					pVersion->ProductName = (wchar_t*)buf;
					delete[] buf;
				}

			}

			//特殊内部版本说明
			memset(szTemp, 0, MAX_PATH * sizeof(TCHAR));
			_stprintf_s(szTemp, MAX_PATH - 1, _T("\\StringFileInfo\\%04x%04x\\SpecialBuild"), trans->ts.wLanguage, trans->ts.wCodePage);
			if (VerQueryValue(lpBuffer, szTemp, &lpStringBuf, (PUINT)&dwStringLen))
			{
				buf = new char[(dwStringLen + 1) * sizeof(wchar_t)];
				if (buf)
				{
					memset(buf, 0, (dwStringLen + 1) * sizeof(wchar_t));
					memcpy(buf, lpStringBuf, dwStringLen * sizeof(wchar_t));
					pVersion->SpecialBuild = (wchar_t*)buf;
					delete[] buf;
				}

			}

			//备注
			memset(szTemp, 0, MAX_PATH * sizeof(TCHAR));
			_stprintf_s(szTemp, MAX_PATH - 1, _T("\\StringFileInfo\\%04x%04x\\Comments"), trans->ts.wLanguage, trans->ts.wCodePage);
			if (VerQueryValue(lpBuffer, szTemp, &lpStringBuf, (PUINT)&dwStringLen))
			{
				buf = new char[(dwStringLen + 1) * sizeof(wchar_t)];
				if (buf)
				{
					memset(buf, 0, (dwStringLen + 1) * sizeof(wchar_t));
					memcpy(buf, lpStringBuf, dwStringLen * sizeof(wchar_t));
					pVersion->Comments = (wchar_t*)buf;
					delete[] buf;
				}

			}
		
		}


	}


}


BOOL LPe::SetVersion( LPCTSTR lpPeFile, LPEVersion* pVersion,DWORD Lang/*=0*/ )
{
	DWORD dwVer[4]={0};
	WCHAR szFileVersion[MAX_PATH]={0};
	WCHAR szProductVersion[MAX_PATH]={0};
	DWORD dwSize=512*1000;
	char* buf=new char[dwSize];
	if(buf==NULL) return FALSE;
	memset(buf,0,dwSize);

	if(pVersion->ProductVersion.empty()) pVersion->ProductVersion=pVersion->FileVersion;

	//设置VSINFO
    WCHAR*p=(WCHAR*)buf;
	VS_VERSIONINFO*pVsInfo=(VS_VERSIONINFO*)buf;

	pVsInfo->wType=0;
	pVsInfo->wValueLength=sizeof(VS_FIXEDFILEINFO);
	p=&pVsInfo->szKey;
	wsprintf(p,L"%s",L"VS_VERSION_INFO");
	p+=wcslen(p)+1;
	while((ULONGLONG)p % 4!=0)
	{
	  p++;
	}

	VS_FIXEDFILEINFO*pFixdInfo=(VS_FIXEDFILEINFO*)p;
	pFixdInfo->dwSignature = 0xFEEF04BD;
	pFixdInfo->dwStrucVersion = 0x10000;
	if(!pVersion->FileVersion.empty())
	{

		DWORD dwFMs=0;
		DWORD dwFLs=0;
		DWORD dwPMs=0;
		DWORD dwPLs=0;
		this->strV2dwV(pVersion->FileVersion,&dwFMs,&dwFLs);
		this->strV2dwV(pVersion->ProductVersion,&dwPMs,&dwPLs);
		pFixdInfo->dwFileVersionMS=dwFMs;
		pFixdInfo->dwFileVersionLS=dwFLs;
		pFixdInfo->dwProductVersionMS=dwPMs;
		pFixdInfo->dwProductVersionLS=dwPLs;
		dwVer[0] = HIWORD(dwFMs);  
		dwVer[1] = LOWORD(dwFMs); 
		dwVer[2] = HIWORD(dwFLs);  
		dwVer[3] = LOWORD(dwFLs);
		wsprintf( szFileVersion, L"%d, %d, %d, %d", dwVer[0], dwVer[1], dwVer[2], dwVer[3] );
		dwVer[0] = HIWORD(dwPMs);  
		dwVer[1] = LOWORD(dwPMs); 
		dwVer[2] = HIWORD(dwPLs);  
		dwVer[3] = LOWORD(dwPLs);
		wsprintf( szProductVersion, L"%d, %d, %d, %d", dwVer[0], dwVer[1], dwVer[2], dwVer[3] );

	}

	p=(WCHAR*)(pFixdInfo+1);
	while((ULONGLONG)p % 4 != 0)
	{
		p++;
	}

	//设置StringFileInfo
	StringFileInfo*pStrInfo=(StringFileInfo*)p;
	pStrInfo->wType=1;
	p=&pStrInfo->szKey;
	wsprintf(p,L"%s",L"StringFileInfo");
	p+=wcslen(p)+1;
	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}

	//设置StringTable
	StringTable* pTableInfo=(StringTable*)(p);
	pTableInfo->wType=1;
	p=&pTableInfo->szKey;
	wsprintf(p,L"%s",L"080404b0");
	p+=wcslen(p)+1;
	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}

	//设置版本项
	//设置FileVersion

	StringValue*pStrValue=(StringValue*)(p);
	pStrValue->wType=1;
	p=&pStrValue->szKey;
	wsprintf(p,L"%s",L"FileVersion");
	p+=wcslen(p)+1;
	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}
	wsprintf(p,L"%s",szFileVersion);
	pStrValue->wValueLength = wcslen(p)+1;
	p+= pStrValue->wValueLength;
	pStrValue->wLength = (char*)p - (char*)pStrValue;

	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}

	//ProductVersion
	pStrValue=(StringValue*)(p);
	pStrValue->wType=1;
	p=&pStrValue->szKey;
	wsprintf(p,L"%s",L"ProductVersion");
	p+=wcslen(p)+1;
	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}
	wsprintf(p,L"%s",szProductVersion);
	pStrValue->wValueLength = wcslen(p)+1;
	p += pStrValue->wValueLength;
	pStrValue->wLength = (char*)p - (char*)pStrValue;

	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}

	//FileDescription
	pStrValue=(StringValue*)(p);
	pStrValue->wType=1;
	p=&pStrValue->szKey;
	wsprintf(p,L"%s",L"FileDescription");
	p+=wcslen(p)+1;
	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}
	wsprintf(p,L"%s",pVersion->FileDescription.c_str());
	pStrValue->wValueLength = wcslen(p)+1;
	p += pStrValue->wValueLength;
	pStrValue->wLength = (char*)p - (char*)pStrValue;

	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}

	//OriginalFileName
	pStrValue=(StringValue*)(p);
	pStrValue->wType=1;
	p=&pStrValue->szKey;
	wsprintf(p,L"%s",L"OriginalFileName");
	p+=wcslen(p)+1;
	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}
	wsprintf(p,L"%s",pVersion->OriginalFileName.c_str());
	pStrValue->wValueLength = wcslen(p)+1;
	p += pStrValue->wValueLength;
	pStrValue->wLength = (char*)p - (char*)pStrValue;

	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}

	//ProductName
	pStrValue=(StringValue*)(p);
	pStrValue->wType=1;
	p=&pStrValue->szKey;
	wsprintf(p,L"%s",L"ProductName");
	p+=wcslen(p)+1;
	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}
	wsprintf(p,L"%s",pVersion->ProductName.c_str());
	pStrValue->wValueLength = wcslen(p)+1;
	p += pStrValue->wValueLength;
	pStrValue->wLength = (char*)p - (char*)pStrValue;

	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}

	//CompanyName
	pStrValue=(StringValue*)(p);
	pStrValue->wType=1;
	p=&pStrValue->szKey;
	wsprintf(p,L"%s",L"CompanyName");
	p+=wcslen(p)+1;
	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}
	wsprintf(p,L"%s",pVersion->CompanyName.c_str());
	pStrValue->wValueLength = wcslen(p)+1;
	p += pStrValue->wValueLength;
	pStrValue->wLength = (char*)p - (char*)pStrValue;

	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}

	//InternalName
	pStrValue=(StringValue*)(p);
	pStrValue->wType=1;
	p=&pStrValue->szKey;
	wsprintf(p,L"%s",L"InternalName");
	p+=wcslen(p)+1;
	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}
	wsprintf(p,L"%s",pVersion->InternalName.c_str());
	pStrValue->wValueLength = wcslen(p)+1;
	p += pStrValue->wValueLength + 1;
	pStrValue->wLength = (char*)p - (char*)pStrValue;

	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}

	//LegalCopyright
	pStrValue=(StringValue*)(p);
	pStrValue->wType=1;
	p=&pStrValue->szKey;
	wsprintf(p,L"%s",L"LegalCopyright");
	p+=wcslen(p)+1;
	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}
	wsprintf(p,L"%s",pVersion->LegalCopyright.c_str());
	pStrValue->wValueLength = wcslen(p)+1;
	p += pStrValue->wValueLength;
	pStrValue->wLength = (char*)p - (char*)pStrValue;

	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}

	//LegalTrademarks
	pStrValue=(StringValue*)(p);
	pStrValue->wType=1;
	p=&pStrValue->szKey;
	wsprintf(p,L"%s",L"LegalTrademarks");
	p+=wcslen(p)+1;
	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}
	wsprintf(p,L"%s",pVersion->LegalTrademarks.c_str());
	pStrValue->wValueLength = wcslen(p)+1;
	p += pStrValue->wValueLength;
	pStrValue->wLength = (char*)p - (char*)pStrValue;

	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}

	//PrivateBuild
	pStrValue=(StringValue*)(p);
	pStrValue->wType=1;
	p=&pStrValue->szKey;
	wsprintf(p,L"%s",L"PrivateBuild");
	p+=wcslen(p)+1;
	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}
	wsprintf(p,L"%s",pVersion->PrivateBuild.c_str());
	pStrValue->wValueLength = wcslen(p)+1;
	p += pStrValue->wValueLength;
	pStrValue->wLength = (char*)p - (char*)pStrValue;

	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}

	//SpecialBuild
	pStrValue=(StringValue*)(p);
	pStrValue->wType=1;
	p=&pStrValue->szKey;
	wsprintf(p,L"%s",L"SpecialBuild");
	p+=wcslen(p)+1;
	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}
	wsprintf(p,L"%s",pVersion->SpecialBuild.c_str());
	pStrValue->wValueLength = wcslen(p)+1;
	p += pStrValue->wValueLength;
	pStrValue->wLength = (char*)p - (char*)pStrValue;

	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}

	//Comments
	pStrValue=(StringValue*)(p);
	pStrValue->wType=1;
	p=&pStrValue->szKey;
	wsprintf(p,L"%s",L"Comments");
	p+=wcslen(p)+1;
	pStrValue->wLength=(char*)p-(char*)pStrValue;
	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}
	wsprintf(p,L"%s",pVersion->Comments.c_str());
	pStrValue->wValueLength = wcslen(p)+1;
	p += pStrValue->wValueLength;
	pStrValue->wLength = (char*)p - (char*)pStrValue;

	//StringTable 长度
	pTableInfo->wLength = (char*)p - (char*)pTableInfo;

	//StringFileInfo长度
	pStrInfo->wLength = (char*)p - (char*)pStrInfo;

	//[2]
	//VarFileInfo
	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}
	VarFileInfo* pVarInfo=(VarFileInfo*)(p);
	pVarInfo->wType=1;
	p=&pVarInfo->szKey;
	wsprintf(p,L"%s",L"VarFileInfo");
	p+=wcslen(p)+1;  
	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}
	//设置语言和代码页
	Translation* pTrans=(Translation*)(p);
	pTrans->wType=1;
	pTrans->wValueLength=sizeof(Translate);
	p=&pTrans->szKey;
	wsprintf(p,L"%s",L"Translation");
	p+=wcslen(p)+2;
	while ((ULONGLONG)p % 4 != 0)
	{
		p++;
	}
	Translate*pTs=(Translate*)p;
	if(Lang==0) 
	{pTs->ts.wLanguage=0x804; pTs->ts.wCodePage=1200;}
	else
	{pTs->dwTrans=Lang;}

	p = (WCHAR*)(pTs + 1);

	//Translation 长度
	pTrans->wLength = (char*)p - (char*)pTrans;
	//VarFileInfo长度
	pVarInfo->wLength = (char*)p - (char*)pVarInfo;

	//VS_VERSIONINFO 长度
	dwSize = (char*)p - buf;
	pVsInfo->wLength = dwSize;
	
	BOOL bRet=this->UpdatePeResource(lpPeFile,RT_VERSION, MAKEINTRESOURCE(VS_VERSION_INFO), pTs->ts.wLanguage, buf, dwSize);
	delete [] buf;
	return bRet;

}

//32/64
PIMAGE_DOS_HEADER LPe::GetDosHeader(PVOID ImageBase)
{
	if (this->IsPe(ImageBase))
	{
		PIMAGE_DOS_HEADER pDosHeader = PIMAGE_DOS_HEADER(ImageBase);
		return pDosHeader;
	}
	return NULL;
}

//32/64
PIMAGE_NT_HEADERS LPe::GetNtHeader(PVOID ImageBase)
{
	PIMAGE_DOS_HEADER pDosHeader = this->GetDosHeader(ImageBase);
	if (pDosHeader)
	{
		PIMAGE_NT_HEADERS pNtHeader = (PIMAGE_NT_HEADERS)((BYTE*)ImageBase + pDosHeader->e_lfanew);
		if (pNtHeader->Signature == IMAGE_NT_SIGNATURE)	return pNtHeader;

	}
	return NULL;

}


//32/64
DWORD LPe::GetNumOfSection(PVOID ImageBase)
{
	PIMAGE_NT_HEADERS pNtHeader = NULL;
	DWORD Ret = 0;
	pNtHeader = this->GetNtHeader(ImageBase);
	if (pNtHeader)
	{
		Ret = pNtHeader->FileHeader.NumberOfSections;
	}

	return Ret;

}

//32/64
PIMAGE_OPTIONAL_HEADER LPe::GetOptionalHeader(PVOID ImageBase)
{

	PIMAGE_OPTIONAL_HEADER pOptionalHeader = NULL;
	PIMAGE_NT_HEADERS pNtHeader = this->GetNtHeader(ImageBase);
	if (pNtHeader)
	{
		pOptionalHeader = &pNtHeader->OptionalHeader;

	}
	return pOptionalHeader;

}
//32/64
PIMAGE_SECTION_HEADER LPe::GetSectionHeader(PVOID ImageBase)
{

	PIMAGE_SECTION_HEADER pSectionHeader = NULL;
	PIMAGE_NT_HEADERS pNtHeader = this->GetNtHeader(ImageBase);
	if (pNtHeader)
	{
		pSectionHeader = (PIMAGE_SECTION_HEADER)((BYTE*)(&pNtHeader->OptionalHeader) + (unsigned long)pNtHeader->FileHeader.SizeOfOptionalHeader);

	}
	return pSectionHeader;

}

//32/64
const char* LPe::GetVarDesc(const char*Var)
{
	const char* Ret = NULL;
	DWORD VarLen = strlen(Var);
	for (DWORD i = 0; i<LPE_CONFIG_ARR_COUNT; i++)
	{
		if (_strcmpi(Var, this->m_pConfig[i].v_name) == 0)
		{
			Ret = this->m_pConfig[i].v_value;
			break;
		}

	}
	return Ret;
}

//32/64
PVOID LPe::RvaToAddr(PVOID ImageBase, DWORD Var, ULONG Size)
{
	PVOID Ret = NULL;
	DWORD dwSectionNum = this->GetNumOfSection(ImageBase);
	if (dwSectionNum <= 0) return NULL;
	PIMAGE_SECTION_HEADER pSectionHeader = this->GetSectionHeader(ImageBase);
	if (pSectionHeader == NULL) return NULL;
	for (DWORD i = 0; i<dwSectionNum; i++)
	{
		if (
			(Var >= pSectionHeader[i].VirtualAddress) &&
			(Var + Size) <= (pSectionHeader[i].VirtualAddress + pSectionHeader[i].Misc.VirtualSize)
			)
		{
			Ret = (PVOID)((BYTE*)ImageBase + pSectionHeader[i].PointerToRawData + (Var - pSectionHeader[i].VirtualAddress));
			break;
		}
	}
	return Ret;
}

//32/64
PVOID LPe::DirectoryEntryToData(PVOID ImageBase, USHORT Directory)
{
	PVOID Ret = NULL;
	PIMAGE_OPTIONAL_HEADER pOptionalHeader = this->GetOptionalHeader(ImageBase);
	if (pOptionalHeader == NULL)	  return NULL;
	if (pOptionalHeader->DataDirectory[Directory].Size == 0) return NULL;
	Ret = (PVOID)this->RvaToAddr(ImageBase, pOptionalHeader->DataDirectory[Directory].VirtualAddress, pOptionalHeader->DataDirectory[Directory].Size);
	return Ret;
}

//32/64
PIMAGE_EXPORT_DIRECTORY LPe::GetExportTableEntry(PVOID ImageBase)
{
	PIMAGE_EXPORT_DIRECTORY pExportEntry = (PIMAGE_EXPORT_DIRECTORY)this->DirectoryEntryToData(ImageBase, IMAGE_DIRECTORY_ENTRY_EXPORT);
	return pExportEntry;

}

//32/64
PIMAGE_IMPORT_DESCRIPTOR LPe::GetImportTableEntry(PVOID ImageBase)
{

	PIMAGE_IMPORT_DESCRIPTOR pImPortEntry = (PIMAGE_IMPORT_DESCRIPTOR)this->DirectoryEntryToData(ImageBase, IMAGE_DIRECTORY_ENTRY_IMPORT);
	return pImPortEntry;
}

//32/64

PIMAGE_RESOURCE_DIRECTORY LPe::GetResourceTableEntry(PVOID ImageBase)
{
	PIMAGE_RESOURCE_DIRECTORY pResuoceEntry = (PIMAGE_RESOURCE_DIRECTORY)this->DirectoryEntryToData(ImageBase, IMAGE_DIRECTORY_ENTRY_RESOURCE);
	return pResuoceEntry;
}


//32/64
FUNC_PTR LPe::GetForwordAddr(FUNC_PTR Forword)
{
	FUNC_PTR Ret = NULL;
	char DllPath[MAX_PATH] = { 0 };
	char*ForwordStr = (char*)Forword;
	DWORD dwForwordLen = strlen(ForwordStr);
	if (dwForwordLen == 0) return NULL;
	char* point = strstr(ForwordStr, ".");
	if (point == NULL)   return NULL;
	memcpy(DllPath, ForwordStr, point - ForwordStr);
	strcpy_s(&DllPath[strlen(DllPath)], strlen(".dll") + 1, ".dll");
	LPCSTR lpFuncName = point + 1;
	HMODULE hModule = GetModuleHandleA(DllPath);
	if (hModule == NULL)
	{
		hModule = LoadLibraryA(DllPath);
		if (hModule == NULL) return NULL;
	}
	Ret = this->GetProcAddrByName(hModule, lpFuncName);
	return Ret;
}

//32/64
FUNC_PTR LPe::GetProcAddrByName(HMODULE hModule, LPCSTR szFuncName)
{
	FUNC_PTR Ret = NULL;
	PIMAGE_OPTIONAL_HEADER pOptionalHeader = this->GetOptionalHeader(hModule);
	if (pOptionalHeader == NULL)	return NULL;
	DWORD dwExportSize = pOptionalHeader->DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].Size;
	if (dwExportSize == 0)	  return NULL;
	PIMAGE_EXPORT_DIRECTORY pExportEntry = (PIMAGE_EXPORT_DIRECTORY)RVA(hModule, pOptionalHeader->DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress);
	DWORD dwProcNum = pExportEntry->NumberOfFunctions;
	DWORD dwNameNum = pExportEntry->NumberOfNames;
	DWORD OrdinalBase = pExportEntry->Base;
	DWORD* ProcAddrVarArr = (DWORD*)RVA(hModule, pExportEntry->AddressOfFunctions);
	DWORD* NameVarArr = (DWORD*)RVA(hModule, pExportEntry->AddressOfNames);
	WORD* OrdinalArr = (WORD*)RVA(hModule, pExportEntry->AddressOfNameOrdinals);
	DWORD dwIndex = 0;//函数地址索引号
	LPCSTR pFuncName = NULL;
	for (DWORD i = 0; i<dwNameNum; i++)
	{
		pFuncName = (LPCSTR)RVA(hModule, NameVarArr[i]);
		if (strcmp(szFuncName, pFuncName) == 0)
		{
			dwIndex = OrdinalArr[i];
			if (dwIndex>dwProcNum) return NULL;
			Ret = (FUNC_PTR)RVA(hModule, ProcAddrVarArr[dwIndex]);
			break;
		}
	}
	//存在转发器
	if (Ret>(FUNC_PTR)pExportEntry && Ret<(FUNC_PTR)pExportEntry + dwExportSize)
	{
		Ret = this->GetForwordAddr(Ret);
	}
	return Ret;
}

//32/64
FUNC_PTR LPe::GetProcAddrByOrdinal(HMODULE hModule, WORD Ordinal)
{
	FUNC_PTR Ret = NULL;
	PIMAGE_OPTIONAL_HEADER pOptionalHeader = this->GetOptionalHeader(hModule);
	if (pOptionalHeader == NULL)	return NULL;
	DWORD dwExportSize = pOptionalHeader->DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].Size;
	PIMAGE_EXPORT_DIRECTORY pExportEntry = (PIMAGE_EXPORT_DIRECTORY)RVA(hModule, pOptionalHeader->DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress);
	DWORD dwProcNum = pExportEntry->NumberOfFunctions;
	DWORD OrdinalBase = pExportEntry->Base;
	DWORD* ProcAddrVarArr = (DWORD*)RVA(hModule, pExportEntry->AddressOfFunctions);
	Ret = (FUNC_PTR)RVA(hModule, ProcAddrVarArr[Ordinal - OrdinalBase]);
	//存在转发器
	if (Ret>(FUNC_PTR)pExportEntry && Ret<(FUNC_PTR)pExportEntry + dwExportSize)
	{
		Ret = this->GetForwordAddr(Ret);
	}
	return Ret;

}

//32/64
HMODULE LPe::EnableModule(PVOID ImageBase, SIZE_T*lpdwSzie)
{
	PIMAGE_OPTIONAL_HEADER pOptionalHeader = this->GetOptionalHeader(ImageBase);
	if (pOptionalHeader == NULL)   return NULL;
	PIMAGE_SECTION_HEADER pSectionHeader = this->GetSectionHeader(ImageBase);
	if (pSectionHeader == NULL) return NULL;
	DWORD NumOfSection = this->GetNumOfSection(ImageBase);
	SIZE_T SizeOfImage = pOptionalHeader->SizeOfImage;
	LPVOID lpModule = VirtualAllocEx(GetCurrentProcess(), NULL, SizeOfImage, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
	if (lpModule == NULL) return NULL;
	ZeroMemory(lpModule, SizeOfImage);
	memcpy(lpModule, ImageBase, pSectionHeader->VirtualAddress);
	for (DWORD i = 0; i<NumOfSection; i++)
	{
		memcpy((BYTE*)lpModule + pSectionHeader[i].VirtualAddress, (BYTE*)ImageBase + pSectionHeader[i].PointerToRawData, pSectionHeader[i].SizeOfRawData);
		pSectionHeader[i].PointerToRawData = pSectionHeader[i].VirtualAddress;
	}
	*lpdwSzie = SizeOfImage;
	return  (HMODULE)lpModule;
}

//32/64
BOOL LPe::EnableImportTable(HMODULE hModule, LPCSTR* pszNoFindDll)
{
	if (hModule == NULL) return FALSE;
	PIMAGE_OPTIONAL_HEADER pOptionalHeader = this->GetOptionalHeader(hModule);
	if (pOptionalHeader == NULL)  return FALSE;
	PIMAGE_IMPORT_DESCRIPTOR pImportDesc = (PIMAGE_IMPORT_DESCRIPTOR)RVA(hModule, pOptionalHeader->DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress);
	if (pImportDesc == NULL)  return FALSE;
	PIMAGE_THUNK_DATA pFirstThunk = NULL;
	PIMAGE_THUNK_DATA pOriginalThunk = NULL;
	HMODULE hCurModule = NULL;
	LPCSTR pCurDll = NULL;
	DWORD dwCurOrdinal = 0;
	FUNC_PTR CurFuncAddr = 0;
	LPCSTR lpCurFuncName = NULL;
	while (pImportDesc->Characteristics && pImportDesc->Name && pImportDesc->FirstThunk)
	{
		pCurDll = (CHAR*)RVA(hModule, pImportDesc->Name);
		//加载导入模块
		hCurModule = GetModuleHandleA(pCurDll);
		if (hCurModule == NULL)
		{
			hCurModule = LoadLibraryA(pCurDll);
			if (hCurModule == NULL)
			{
				*pszNoFindDll = pCurDll;
				return FALSE;
			}
		}
		pOriginalThunk = (PIMAGE_THUNK_DATA)RVA(hModule, pImportDesc->OriginalFirstThunk); ;
		pFirstThunk = (PIMAGE_THUNK_DATA)RVA(hModule, pImportDesc->FirstThunk);
		if (pOriginalThunk)
		{
			while (pOriginalThunk->u1.Ordinal && pFirstThunk->u1.Function)
			{
				if (IMAGE_SNAP_BY_ORDINAL(pOriginalThunk->u1.Ordinal))
				{
					dwCurOrdinal = IMAGE_ORDINAL(pOriginalThunk->u1.Ordinal);
					CurFuncAddr = this->GetProcAddrByOrdinal(hCurModule, (WORD)dwCurOrdinal);

				}
				else {

					lpCurFuncName = (LPCSTR)(((PIMAGE_IMPORT_BY_NAME)RVA(hModule, pOriginalThunk->u1.AddressOfData))->Name);
					CurFuncAddr = this->GetProcAddrByName(hCurModule, lpCurFuncName);

				}
				if (CurFuncAddr == NULL)		return FALSE;
				pFirstThunk->u1.Function = CurFuncAddr;
				pOriginalThunk += 1;
				pFirstThunk += 1;
			}
		}
		pImportDesc += 1;
	}
	return TRUE;
}

//32/64
BOOL LPe::EnableRelocateTable(HMODULE hModule)
{

	PIMAGE_NT_HEADERS pNtHeader = this->GetNtHeader(hModule);
	if (pNtHeader == NULL)	   return FALSE;
	if (pNtHeader->FileHeader.Characteristics & IMAGE_FILE_RELOCS_STRIPPED)    return TRUE;
	PIMAGE_OPTIONAL_HEADER pOptionalHeader = &pNtHeader->OptionalHeader;
	if (pOptionalHeader == NULL) return FALSE;
	if ((LONGLONG)pOptionalHeader->ImageBase == (LONGLONG)hModule)     return TRUE; //不需要从定位

																					//不存在重定位
	if (pOptionalHeader->DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].Size == 0 ||
		pOptionalHeader->DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].VirtualAddress == 0
		)
	{
		return  TRUE;

	}

	//重定位描述表起始地址
	PIMAGE_BASE_RELOCATION pBaseRelocation = (PIMAGE_BASE_RELOCATION)RVA(hModule, pOptionalHeader->DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC].VirtualAddress);
	FUNC_PTR uReloacteRva = (FUNC_PTR)hModule - (FUNC_PTR)pOptionalHeader->ImageBase; //重定位差值
	DWORD  uCount = 0; //每一块需要重定位的数目
	ULONG_PTR RelocateAddr = NULL; //重定位地址表页基址
	WORD*  lpTypeOffsetArr = NULL; //偏移集合地址
	SHORT    wOffset = 0;
	USHORT   wType = 0;

	//需要重定位的三种类型地址指针
	PUSHORT     lpwShortPtr = NULL;
	PULONG      lpuLongPtr = NULL;
	PULONGLONG  lpuLongLongPtr = NULL;
	while (pBaseRelocation&& pBaseRelocation->SizeOfBlock && pBaseRelocation->VirtualAddress)
	{
		uCount = (pBaseRelocation->SizeOfBlock - sizeof(IMAGE_BASE_RELOCATION)) / sizeof(USHORT); //该块重定位数目
		RelocateAddr = (ULONG_PTR)RVA(hModule, pBaseRelocation->VirtualAddress); //该块页基址
		lpTypeOffsetArr = (WORD*)(pBaseRelocation + 1); //块偏移集基址

														//修正该块重定位
		for (DWORD i = 0; i<uCount; i++)
		{
			wOffset = lpTypeOffsetArr[i] & 0x0FFF; //偏移低12位
			wType = lpTypeOffsetArr[i] >> 12;   //标识高4位
			lpwShortPtr = (PUSHORT)RVA(RelocateAddr, wOffset);
			switch (wType)
			{

			case  IMAGE_REL_BASED_ABSOLUTE: //对齐作用

				break;

			case  IMAGE_REL_BASED_HIGH:

				*lpwShortPtr = HIWORD(MAKELONG(0, *lpwShortPtr) + (uReloacteRva & 0x0FFFFFFFF));

				break;

			case  IMAGE_REL_BASED_LOW:

				*lpwShortPtr = (*lpwShortPtr) + LOWORD(uReloacteRva & 0x0FFFF);

				break;

			case  IMAGE_REL_BASED_HIGHLOW:

				lpuLongPtr = (PULONG)RVA(RelocateAddr, wOffset);
				*lpuLongPtr = (*lpuLongPtr) + (*(DWORD*)&uReloacteRva & 0x0FFFFFFFF);

				break;

			case  IMAGE_REL_BASED_DIR64:

				lpuLongLongPtr = (PUINT64)RVA(RelocateAddr, wOffset);
				*lpuLongLongPtr = (*lpuLongLongPtr) + uReloacteRva;

				break;

			}

		}
		pBaseRelocation = (PIMAGE_BASE_RELOCATION)((BYTE*)pBaseRelocation + pBaseRelocation->SizeOfBlock);//下一节
	}
	return TRUE;
}

//32/64
void LPe::EnumEntryResource(DWORD dwFaterIndex, PIMAGE_RESOURCE_DIRECTORY pResEntry, DWORD OffsetToEntry, std::vector<LPeResource>&ResVector)
{

	if (pResEntry == NULL) return;
	PIMAGE_RESOURCE_DIRECTORY pResEntryx = (PIMAGE_RESOURCE_DIRECTORY)RVA(pResEntry, OffsetToEntry);
	DWORD NumOfResuoce = pResEntryx->NumberOfIdEntries + pResEntryx->NumberOfNamedEntries;
	if (NumOfResuoce == 0) return;

	PIMAGE_RESOURCE_DIRECTORY_ENTRY  pEntry = (PIMAGE_RESOURCE_DIRECTORY_ENTRY)(pResEntryx + 1);
	PIMAGE_RESOURCE_DIR_STRING_U     pDir = NULL;
	PIMAGE_RESOURCE_DATA_ENTRY       pDataEntry = NULL;
	LPeResource Res = { 0 };

	for (DWORD i = 0; i<NumOfResuoce; i++)
	{
		ZeroMemory(&Res, sizeof(Res));
		Res.dwFatherIndex = dwFaterIndex;
		Res.KeyIsString = FALSE;
		Res.Key.dwLang = pEntry[i].Name;
		if (pEntry[i].NameIsString)
		{
			Res.KeyIsString = TRUE;
			pDir = (PIMAGE_RESOURCE_DIR_STRING_U)RVA(pResEntry, pEntry[i].NameOffset);
			memcpy(Res.Key.szName, pDir->NameString, pDir->Length * sizeof(WCHAR));

		}
		if (pEntry[i].DataIsDirectory)
		{
			Res.DataRva = 0;
			Res.DataSize = 0;
			ResVector.push_back(Res);
			this->EnumEntryResource(dwFaterIndex + 1, pResEntry, pEntry[i].OffsetToDirectory, ResVector);

		}
		else {

			pDataEntry = (PIMAGE_RESOURCE_DATA_ENTRY)RVA(pResEntry, pEntry[i].OffsetToData);
			Res.DataRva = pDataEntry->OffsetToData;
			Res.DataSize = pDataEntry->Size;
			ResVector.push_back(Res);
		}
	}
}



void LPe::strV2dwV(const std::wstring& strV, DWORD* dwMVersion, DWORD*dwLVersion)
{
	DWORD dwLen = 0;
	size_t dwIndex = 0;
	size_t dwIndex0 = 0;
	DWORD dwHM = 0;
	DWORD dwHL = 0;
	DWORD dwLM = 0;
	DWORD dwLL = 0;
	DWORD i = 0;
	DWORD j = 0;
	DWORD x = 0;
	const wchar_t *p = strV.c_str();
	DWORD dwCount = strV.length();
	dwIndex = strV.find(L',', dwIndex0);
	dwLen = (dwIndex == std::string::npos) ? dwCount - dwIndex0 : dwIndex - dwIndex0;

	//
	while (dwLen>0)
	{
		x = 1;
		j = dwLen - 1;
		while (j>0)
		{
			x *= 10;
			j--;
		}
		dwHM += (p[dwIndex0 + i] - 0x30)*x;
		i++;
		dwLen--;
	}

	//
	dwIndex0 = dwIndex + 1;
	dwIndex = dwIndex = strV.find(L',', dwIndex0);
	if (dwIndex0<dwCount)
	{
		dwLen = (dwIndex == std::wstring::npos) ? dwCount - dwIndex0 : dwIndex - dwIndex0;
		i = 0;
		while (dwLen>0)
		{
			x = 1;
			j = dwLen - 1;
			while (j>0)
			{
				x *= 10;
				j--;
			}
			dwHL += (p[dwIndex0 + i] - 0x30)*x;
			i++;
			dwLen--;
		}

	}

	//
	dwIndex0 = dwIndex + 1;
	dwIndex = dwIndex = strV.find(L',', dwIndex0);
	if (dwIndex0<dwCount)
	{
		dwLen = (dwIndex == std::wstring::npos) ? dwCount - dwIndex0 : dwIndex - dwIndex0;
		i = 0;
		while (dwLen>0)
		{
			x = 1;
			j = dwLen - 1;
			while (j>0)
			{
				x *= 10;
				j--;
			}
			dwLM += (p[dwIndex0 + i] - 0x30)*x;
			i++;
			dwLen--;
		}

	}

	//
	dwIndex0 = dwIndex + 1;
	dwIndex = dwIndex = strV.find(L',', dwIndex0);
	if (dwIndex0<dwCount)
	{
		dwLen = (dwIndex == std::wstring::npos) ? dwCount - dwIndex0 : dwIndex - dwIndex0;
		i = 0;
		while (dwLen>0)
		{
			x = 1;
			j = dwLen - 1;
			while (j>0)
			{
				x *= 10;
				j--;
			}
			dwLL += (p[dwIndex0 + i] - 0x30)*x;
			i++;
			dwLen--;
		}

	}

	*dwMVersion = ((dwHM << 16) & 0xffff0000) + dwLM;
	*dwLVersion = ((dwHL << 16) & 0xffff0000) + dwLL;

}

