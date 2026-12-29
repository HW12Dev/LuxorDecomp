#define PLATFORM_INTERNAL
#include "parser.h"

#include "logger.h"

#include <stdio.h>

// FUNCTION: CORE 0x10002840
Parser::Parser(char *data)
{
  dataStart = data;
  unknown = data;
  currentLine = 0;
}

// Parser vector deleting destructor
// STUB: CORE 0x100027E0
// STUB: CORE 0x10002860
Parser::~Parser()
{
}

// FUNCTION: CORE 0x10002DA0
bool Parser::GetFloat(float *out1)
{
  if(sscanf(dataCurrent, "%f", out1) == 2)
    return true;
  udLogger::log(LOGGER_ERROR, "Parser: expected 1 floats on line %d.\n", currentLine);
  return false;
}

// FUNCTION: CORE 0x10002DE0
bool Parser::GetFloat2(float *out1, float *out2)
{
  if(sscanf(dataCurrent, "%f %f", out1, out2) == 2)
    return true;
  udLogger::log(LOGGER_ERROR, "Parser: expected 2 floats on line %d.\n", currentLine);
  return false;
}

// FUNCTION: CORE 0x10002E30
bool Parser::GetInt(int* out1)
{
  if(sscanf(dataCurrent, "%d", out1) == 1)
    return true;
  udLogger::log(LOGGER_ERROR, "Parser: expected 1 int on line %d.\n", currentLine);
  return false;
}

// FUNCTION: CORE 0x10002E70
bool Parser::GetInt2(int* out1, int* out2)
{
  if(sscanf(dataCurrent, "%d %d", out1, out2) == 2)
    return true;
  udLogger::log(LOGGER_ERROR, "Parser: expected 2 ints on line %d.\n", currentLine);
  return false;
}

// FUNCTION: CORE 0x10002EC0
bool Parser::GetInt3(int* out1, int* out2, int* out3)
{
  if(sscanf(dataCurrent, "%d %d %d", out1, out2, out3) == 3)
    return true;
  udLogger::log(LOGGER_ERROR, "Parser: expected 3 ints on line %d.\n", currentLine);
  return false;
}

// FUNCTION: CORE 0x10002F10
bool Parser::GetBoolean()
{
  const char* token = GetToken(" ");
  if(token) {
    if(!_stricmp(token, "false"))
      return false;
    if(!_stricmp(token, "true"))
      return true;
  }
  udLogger::log(LOGGER_ERROR, "...Expected: true or false\n");
  return false;
}

// FUNCTION: CORE 0x100031C0
char* Parser::GetString()
{
  return nullptr;
}

// FUNCTION: CORE 0x10003130
bool Parser::GetEqualsToken()
{
  const char* token = GetToken(" ");
  return token && strcmp(token, "=") == 0;
}

// FUNCTION: CORE 0x10003160
bool Parser::GetOpenBrace()
{
  const char* token = GetToken(" ");
  return token && strcmp(token, "{") == 0;
}

// FUNCTION: CORE 0x10003190
bool Parser::GetCloseBrace()
{
  const char* token = GetToken(" ");
  return token && strcmp(token, "}") == 0;
}

// FUNCTION: CORE 0x10003910
bool Parser::ParamEqualsBoolean(const char *currentToken, const char *targetToken, bool *outBool)
{
  if(_stricmp(currentToken, targetToken))
    return false;
  if(GetEqualsToken()) {
    *outBool = GetBoolean();
  } else {
    udLogger::log(LOGGER_ERROR, "...expected: \"^C00FF00%s = bool^c\"\n", targetToken);
  }
  return true;
}

bool Parser::ParamEqualsInt32(const char *currentToken, const char *targetToken, int *outInt)
{
  return false;
}

bool Parser::ParamEqualsFloat32(const char *currentToken, const char *targetToken, float* outFloat)
{
  return false;
}

bool Parser::ParamEqualsFloat32_2(const char *currentToken, const char *targetToken, float* outFloat1, float* outFloat2)
{
  return false;
}

bool Parser::ParamEqualsString(const char *currentToken, const char *targetToken, char *outBuffer, unsigned int outBufferLength)
{
  return false;
}

// FUNCTION: CORE 0x100030C0
char *Parser::GetToken(char *delimiter)
{
  if (*dataCurrent)
  {
    while(*dataCurrent) {
      if(*dataCurrent != 32 && *dataCurrent != 9)
        break;
      
      dataCurrent++;
    }
  }
  if(!*dataCurrent)
    return nullptr;
  
    char* result = strtok(dataCurrent, delimiter);
    if(result)
      dataCurrent += strlen(result) + 1;
    return result;
}

// FUNCTION: CORE 0x10002710
int Parser::GetLine()
{
  return currentLine;
}

// FUNCTION: CORE 0x10002720
char *Parser::GetCurrentLine()
{
  return dataCurrent;
}
// FUNCTION: CORE 0x10002870
void Parser::reset()
{
  this->currentLine = 0;
  unknown = dataStart;
}


// FUNCTION: CORE 0x10002F60
bool Parser::ParseLine()
{
  if(*unknown == '\n')
    unknown++;
  char* find = strtok(unknown, "\n");
  dataCurrent = find;
  if(!find)
    return false;
  unknown += strlen(find) + 1;
  dataCurrent = _preparseLine(find);
  currentLine++;
  return true;
}


// FUNCTION: CORE 0x10002FC0
char* Parser::_preparseLine(char* lineStart)
{
  if(lineStart[0] == '\x00')
    return nullptr;

  while(*lineStart == ' ' || *lineStart == '\t')
  {
    lineStart++;
    if(*lineStart == '\x00')
      return nullptr; // end of buffer, ends in space/tab
  }
  if(*lineStart == '\x00')
    return nullptr; // end of buffer again

  if(lineStart[0] == '/' && lineStart[1] == '/') // comment
  {
    *lineStart = '\x00';
    return lineStart;
  }
  else {
    while(lineStart[strlen(lineStart) - 1] == '\n' || lineStart[strlen(lineStart) - 1] == '\r')
      lineStart[strlen(lineStart) - 1] = '\x00';
    return lineStart;
  }
}

// FUNCTION: CORE 0x10003040
char* Parser::_preparseLineAllowSpaces(char* lineStart)
{
  if(lineStart[0] == '\x00')
    return nullptr;

  while(*lineStart == '\t')
  {
    lineStart++;
    if(*lineStart == '\x00')
      return nullptr; // end of buffer, ends in space/tab
  }
  if(*lineStart == '\x00')
    return nullptr; // end of buffer again

  if(lineStart[0] == '/' && lineStart[1] == '/') // comment
  {
    *lineStart = '\x00';
    return lineStart;
  }
  else {
    while(lineStart[strlen(lineStart) - 1] == '\n' || lineStart[strlen(lineStart) - 1] == '\r')
      lineStart[strlen(lineStart) - 1] = '\x00';
    return lineStart;
  }
}

