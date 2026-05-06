#include "uigamelevel.h"

#include "gfxsubsystem.h"
#include "logger.h"
#include "file.h"

#include <cassert>

// FUNCTION: LUXOR 0x0040FB60
uiGameLevel::uiGameLevel()
{

}

void uiGameLevel::_render(int a2, int a3)
{
  uiVisualWidget::_render(a2, a3);
}

void uiGameLevel::_update(int a2, int a3)
{
  uiVisualWidget::_update(a2, a3);
}

bool uiGameLevel::_inputEvent(e_uiEvent, int, int, int, bool, bool) {return false;}

void uiGameLevel::_activate() 
{
  TEMPLOG("uiGameLevel::_activate\n");
  uiVisualWidget::_activate();
}

// nullsub
void uiGameLevel::_deactivate() {}

// FUNCTION: LUXOR 0x0040FF40
void uiGameLevel::_parseParams(Parser* parser, char *token)
{
  if(stricmp(token, "glsprite") == 0)
  {
    if(parser->GetEqualsToken())
    {
      
      int x;
      int y;
      char* depth;
      char* spritename;
      
      if(sscanf(parser->GetToken(" "), "%d", &x) == 1)
      {
        if(sscanf(parser->GetToken(" "), "%d", &y) == 1)
        {
          depth = parser->GetToken(" ");
          spritename = parser->GetToken(" ");
        }
      }

    }
  } else if (stricmp(token, "path") == 0)
  {
    if(parser->GetEqualsToken())
    {
      char* splinepath = parser->GetToken(" ");
      _addWorkingPath(splinepath);
    } else
    {
      udLogger::log(LOGGER_ERROR, "...expected: \"^C00FF00path = splinepath^c\"\n");
    }
  } else if (stricmp(token, "node") == 0)
  {
    int node1;
    int node2;

    char* tok;

    if(parser->GetEqualsToken()
      && (tok = parser->GetToken(" "), sscanf(tok, "%d", &node1) == 1)
      && (tok = parser->GetToken(" "), sscanf(tok, "%d", &node2) == 1))
      {
        // TODO: uiGameLevel::_parseParams node stuff
      }
  } else if (stricmp(token, "finalizeGraph") == 0)
  {
    _finalizeGraph();
  } else if (parser->ParamEqualsString(token, "mapname", mapname, sizeof(mapname)))
  {

  } else
  {
    uiVisualWidget::_parseParams(parser, token);
  }
}

// FUNCTION: LUXOR 0x004104C0
void uiGameLevel::_addWorkingPath(const char *splinepath)
{
  _W_Path_s* path = MEMORYMGR_NEW(MEMORY_BANK_UI, _W_Path_s, "uigamelevel.cpp", 469)();

  if(!path)
    return;

  path->vertexcount = 0;
  path->next = nullptr;
  path->vertices = nullptr;
  path->indices = nullptr;
  if(lastpath)
  {
    lastpath->next = path;
  } else
  {
    firstpath = path;
  }
  lastpath = path;

  _MjzFileType_s* file = File::open(splinepath, "rb");

  if(!file)
  {
    udLogger::log(LOGGER_INFO, "^CFF0000_addWorkingPath:^c File Not Found: \"^CFFFF00%s^c\"\n", splinepath);
    return;
  }

  size_t bufferlen = File::getLength(file) + 1;

  char* buffer = MEMORYMGR_NEW_ARR(MEMORY_BANK_MAIN, char, bufferlen, "uigamelevel.cpp", 504);

  if(!buffer)
  {
    udLogger::log(LOGGER_ERROR, "^CFF0000_addWorkingPath:^c ^CFF0000Memory Allocation Error^c %s\n", splinepath);
    return;
  }
  
  memset(buffer, 0, bufferlen);

  if(File::read(buffer, bufferlen-1, 1, file) != 1)
  {
    udLogger::log(LOGGER_ERROR, "^CFF0000_addWorkingPath:^c ^CFF0000File I/O Error:^c %s\n", splinepath);
    g_MemoryPtr->free(MEMORY_BANK_MAIN, buffer);
    return;
  }

  buffer[bufferlen - 1] = '\x00';
  File::close(file);

  Parser* parser = MEMORYMGR_NEW(MEMORY_BANK_MAIN, Parser, "uigamelevel.cpp", 521)(buffer);

  int readVertices;

  if(parser)
  {
    while(parser->ParseLine())
      _parsePathFile(path, parser, &readVertices);
    parser->destroy(true);
  }

  g_MemoryPtr->free(MEMORY_BANK_MAIN, buffer);

}

// FUNCTION: LUXOR 0x004108A0
void uiGameLevel::_finalizeGraph()
{
  // TODO: uiGameLevel::_finalizeGraph implementation
}

// FUNCTION: LUXOR 0x004106B0
void uiGameLevel::_parsePathFile(_W_Path_s *path, Parser *parser, int *readVertices)
{
  char* token = parser->GetToken(" ");

  if(!token)
    return;

  if(token[0] == '#')
  {
    token = parser->GetToken(" ");
    if(!token)
      return;
    
    if(stricmp(token, "Vertices:") == 0)
    {
      parser->GetInt(&path->vertexcount);
      if(path->vertexcount > 0)
      {
        path->vertices = MEMORYMGR_NEW_ARR(MEMORY_BANK_MAIN, fv2, path->vertexcount, "uigamelevel.cpp", 565);
        if(!path->vertices)
        {
          udLogger::log(LOGGER_ERROR, "^CFF0000_parsePathFile:^c ^CFF0000Memory Allocation Error^c\n");
          return;
        }
        *readVertices = 0;
      }
    }

  } else if (stricmp(token, "v") == 0)
  {
    if(*readVertices < path->vertexcount)
    {
      parser->GetFloat2(&path->vertices[*readVertices].x, &path->vertices[*readVertices].y);
      path->vertices[*readVertices].y = -path->vertices[*readVertices].y; // invert y
      ++*readVertices;
    } else
    {
      udLogger::log(LOGGER_ERROR, "^CFF0000_parsePathFile:^c ^CFF0000Array out of bounds^c\n");
    }
  } else if (stricmp(token, "f") == 0)
  {
    path->indices = MEMORYMGR_NEW_ARR(MEMORY_BANK_MAIN, int, path->vertexcount, "uigamelevel.cpp", 591);
    if(!path->indices)
    {
      udLogger::log(LOGGER_ERROR, "^CFF0000_parsePathFile:^c ^CFF0000Memory Allocation Error^c\n");
      return;
    }

    token = parser->GetToken(" ");
    for(int i = path->vertexcount - 1; i >= 0; i--)
    {
      if(sscanf(token, "%d", &path->indices[i]) != 1)
      {
        udLogger::log(LOGGER_ERROR, "^CFF0000_parsePathFile:^c ^CFF0000Parse Error in faces^c\n");
        return;
      }
      path->indices[i]--;
      token = parser->GetToken(" ");

      if(!token)
        return;
    }
  }
}

void uiGameLevel::buildCollisionDatabase() {}
