#pragma once

#ifndef PLATFORM_API
#ifdef PLATFORM_INTERNAL
#define PLATFORM_API __declspec(dllexport)
#else
#define PLATFORM_API __declspec(dllimport)
#endif
#endif

#include "object.h"

// should be 20 bytes large

// VTABLE: CORE 0x100081F8
class PLATFORM_API Parser : public Allocator<Parser, MEMORY_BANK_MAIN> {
public:
  Parser(char* data);
  ~Parser();

  bool GetFloat(float* out1);
  bool GetFloat2(float* out1, float* out2);

  bool GetInt(int* out1);
  bool GetInt2(int* out1, int* out2);
  bool GetInt3(int* out1, int* out2, int* out3);

  bool GetBoolean();

  char* GetString();

  bool GetEqualsToken();
  bool GetOpenBrace();
  bool GetCloseBrace();

  bool ParamEqualsBoolean(const char* currentToken, const char* targetToken, bool* outBool);
  bool ParamEqualsInt32(const char* currentToken, const char* targetToken, int* outInt);
  bool ParamEqualsFloat32(const char* currentToken, const char* targetToken, float* outFloat);
  bool ParamEqualsFloat32_2(const char* currentToken, const char* targetToken, float* outFloat1, float* outFloat2);
  bool ParamEqualsString(const char* currentToken, const char* targetToken, char* outBuffer, unsigned int outBufferLength);

  char* GetToken(char* delimiter);

  int GetLine();
  char* GetCurrentLine();

  void reset();

  bool ParseLine();

protected:
  char* _preparseLine(char* lineStart);
  char* _preparseLineAllowSpaces(char* lineStart);

  char* dataStart;
  char* unknown;
  char* dataCurrent;
  int currentLine;

  int unknown2;
};
