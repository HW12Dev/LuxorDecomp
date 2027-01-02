#pragma once

typedef unsigned int UTF32_t;
typedef unsigned char UTF8_t;

namespace str {
  void ncpy(UTF32_t* outUTF32, const UTF8_t* inUTF8, size_t utf32len);
  void ncpy(UTF8_t* outUTF8, const UTF32_t* inUTF32, size_t utf8len);
  bool nicmp(const UTF32_t* str1, const UTF32_t* str2, size_t len);
  void UTF32ToUTF8(UTF32_t, UTF8_t*);
}
