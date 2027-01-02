#pragma once

#include <stdio.h>

#include <cassert>

// TODO: find which version of msvc added override keyword support

#if _MSC_VER >= 1700
#define DEFAULT = default
#define OVERRIDE override
#define FORCEINLINE __forceinline
typedef long long int64;
typedef unsigned int uint32;
typedef unsigned char uint8;

#define STATIC_ASSERT(exp) static_assert((exp))
#else
#define DEFAULT {}
#define OVERRIDE
#define FORCEINLINE inline
typedef __int64 int64;
typedef unsigned __int32 uint32;
typedef unsigned char uint8;

#define STATIC_ASSERT(exp)
#endif

#ifndef ARRAYSIZE
#define ARRAYSIZE(obj) (sizeof(obj) / sizeof(obj[0]))
#endif

//extern char test_int64[(sizeof(int64) == 8) ? 1:-1];

class uiWidget;

void dumpWidgetTree(uiWidget* widget, int depth);

#if DECOMP_ACCURACY_TESTING
#define DEBUGBREAK
#define DECOMP_ASSERT(exp)
#define TEMPLOG if(0) printf
#else
#define DEBUGBREAK __debugbreak();
#define DECOMP_ASSERT(exp) assert(exp)
#define TEMPLOG printf
#endif

extern int debugprintfont;

#define DEBUG_GFX_PRINT(x, y, heightoffset, utf8text)\
{\
  if (debugprintfont == -1) {debugprintfont=g_gfx->createFont("data/fonts/debug.font");}\
  UTF32_t text[0x80];\
  memset(text, 0, sizeof(text));\
  str::ncpy(text, (UTF8_t*)utf8text, sizeof(text) / sizeof(text[0]));\
  g_gfx->print(g_gfx->getMaxDepthNode(), debugprintfont, 0, 0, x, y + (g_gfx->getFontHeight(debugprintfont) * heightoffset), -1, 0xFF, text);\
}