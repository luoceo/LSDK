#pragma once
#ifndef __LUNICODE_H__
#define __LUNICODE_H__
#endif // !__LUNICODE_H__

#ifndef __LK_H__
#include "../LK.h"
#endif

class LUnicode
{
public:
	LUnicode();
	~LUnicode();



public:

	//½âÂë
	wchar_t* Decode(const char* str); 

	//±àÂë
	char* Encode(const wchar_t* str);




private:

	char*_temp;



};

