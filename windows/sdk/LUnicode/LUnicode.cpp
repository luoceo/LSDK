#include "pch.h"
#include "LUnicode.h"


LUnicode::LUnicode()
{

	this->_temp = NULL;
}


LUnicode::~LUnicode()
{
	if (this->_temp != NULL)
	{
		delete[] this->_temp;
		this->_temp = NULL;
	}

}


//½âÂë
wchar_t* LUnicode::Decode(const char* str)
{
	int len = strlen(str);
	this->_temp = new char[len+1];
	if (this->_temp == NULL) return NULL;
	memset(this->_temp,0,len+1);
	char*p = (char*)str;
	char*px = this->_temp;
	char*pb = NULL;
	char*pe = NULL;
	while (*p!=0)
	{
		if ((*p=='\\')&&(*(p+1) == 'u'|| *(p+1) == 'U'))
		{
			pb = p + 2;
			pe = p + 2;
			while (*pe!=0)
			{
				if (*pe<'0' || *pe>'f') break;
				if ((*pe == '\\') && (*(pe + 1) == 'u' || *(pe + 1) == 'U')) break;
				pe++;

			}
			int n = pe - pb;
			unsigned short v = 0;
			if (n != 4)
			{
				memcpy(px, pb, n);
				px += n;
				
			}
			else
			{
				for (int i = 0; i < 4; i++)
				{
					if (pb[i] >= 'a')
					{
						v += ((pb[i] - 'a' + 10) << (3 - i) * 4);
					}
					else if(pb[i]>='A')
					{
						v += ((pb[i] - 'A' + 10) << (3 - i) * 4);
					}
					else
					{
						v += ((pb[i] - '0') << (3 - i) * 4);
					}
				}

				memcpy(px,&v,2);
				px += 2;
				
			}

			p =pb+n;

		}
		else
		{
			*px = *p;
			p++;
			px++;
		}

	}

	return (wchar_t*)this->_temp;

}

//±àÂë
char* LUnicode::Encode(const wchar_t* str)
{
	if (this->_temp)
	{
		delete[]this->_temp;
		this->_temp = NULL;
	}
	int len = wcslen(str) * sizeof(wchar_t);
	this->_temp = new char[len+2];
	if (this->_temp == NULL) return NULL;
	memset(this->_temp,0,len+2);
	unsigned short v = 0;
	unsigned char x = 0;
	char temp[4] = {0};
	wchar_t* p = (wchar_t*) str;
	char*px = this->_temp;
	while (*p!=0)
	{
		memcpy(px, "\\u", 2);
		px += 2;
		v = *p;
		for (int i = 0; i < 4; i++)
		{
			x = (v >> (3-i)*4)&0x0f;
			if (x > 9)
			{
				temp[i] = 'a' + x - 10;
			}
			else
			{
				temp[i] = '0' + x;
			}
		}
		
		memcpy(px,temp,4);
		px += 4;
		p += 1;

	}

	return this->_temp;
}

