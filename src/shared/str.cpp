#include "str.h"

bool str::nicmp(const UTF32_t* str1, const UTF32_t* str2, size_t len)
{
  return false;
}

void str::ncpy(UTF32_t* outUTF32, const UTF8_t* inUTF8, size_t utf32len)
{
  size_t utf32pos = 0;

  size_t utf8pos = 0;

  while(utf32pos < utf32len)
  {
    if(inUTF8[utf8pos] == 0)
    {
      outUTF32[utf8pos] = 0;
      break;
    }
    if((inUTF8[utf8pos] & 0x80) == 0) // ASCII
    {
      outUTF32[utf32pos] = inUTF8[utf8pos];
      utf32pos++;
      utf8pos++;
    }
  }
}

void str::ncpy(UTF8_t* outUTF8, const UTF32_t* inUTF32, size_t utf8len)
{
  size_t utf32pos = 0;

  size_t utf8pos = 0;

  while(utf8pos < utf8len)
  {
    if(inUTF32[utf32pos] == 0)
    {
      outUTF8[utf8pos] = '\x00';
      break;
    }
    if((inUTF32[utf32pos] & ~0x7F) == 0) // ASCII
    {
      outUTF8[utf8pos] = inUTF32[utf32pos] & 0x7F;
      utf32pos++;
      utf8pos++;
    }
  }
}
