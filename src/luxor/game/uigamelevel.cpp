#include "uigamelevel.h"

#include "gfxsubsystem.h"
#include "logger.h"
#include "file.h"

#include <cassert>

// FUNCTION: LUXOR 0x0040FB60
uiGameLevel::uiGameLevel()
{

  gl_sprite_start = nullptr;
  gl_sprite_end = nullptr;
  path_count = 0;

  debug_spline_path_below_depth = uiWidget::s_getDepthValue("Debug_SplinePathBelow");
  debug_spline_path_above_depth = uiWidget::s_getDepthValue("Debug_SplinePathAbove");
  debug_spline_path_text_depth = uiWidget::s_getDepthValue("Debug_SplinePathText");
  debug_font = g_gfx->createFont("data/fonts/debug.font");
  warning_psys_depth = uiWidget::s_getDepthValue("GameLeveLWarningPsys");
  warning_psys = g_gfx->createParticleSystem("data/psys/warning.psys");
  map_name[0] = '\x00';
}

// FUNCTION: LUXOR 0x004102E0
void uiGameLevel::_activate()
{
  uiVisualWidget::_activate();
  for(_SpriteEntry_s* entry = gl_sprite_start; entry; entry = entry->next)
  {
    if(entry->sprite == -1)
    {
      entry->sprite = g_gfx->createSprite(entry->sprite_name);
    }
  }
}

// FUNCTION: LUXOR 0x00410330
void uiGameLevel::_render(int x, int y)
{
  uiVisualWidget::_render(x, y);
  
  for(_SpriteEntry_s* entry = gl_sprite_start; entry; entry = entry->next)
  {
    if(entry->sprite != -1)
      g_gfx->blt(
        entry->depth,
        entry->sprite,
        x + this->x_pos + entry->x_pos,
        y + this->y_pos + entry->y_pos,
        0,
        0,
        this->vw_unknown4_1
      );
  }
}

// STUB: LUXOR 0x004113A0
void uiGameLevel::_update(int a2, int a3)
{
  uiVisualWidget::_update(a2, a3);
}

// FUNCTION: LUXOR 0x004103F0
bool uiGameLevel::_inputEvent(e_uiEvent a1, int a2, int a3, int a4, bool a5, bool a6)
{
  return uiVisualWidget::_inputEvent(a1, a2, a3, a4, a5, a6);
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
          _addGLSprite(depth, spritename, x, y);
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
  } else if (parser->ParamEqualsString(token, "mapname", map_name, sizeof(map_name)))
  {

  } else
  {
    uiVisualWidget::_parseParams(parser, token);
  }
}

void uiGameLevel::_addGLSprite(const char* depth, const char* sprite_name, int x, int y)
{
  _SpriteEntry_s* new_entry = MEMORYMGR_NEW(MEMORY_BANK_UI, _SpriteEntry_s, "uigamelevel.cpp", 430);
  if(!new_entry)
    return;

  new_entry->depth = uiWidget::s_getDepthValue(depth);
  strncpy(new_entry->sprite_name, sprite_name, sizeof(new_entry->sprite_name));
  new_entry->sprite_name[sizeof(new_entry->sprite_name)-1] = '\x00';

  new_entry->next = nullptr;
  new_entry->sprite = -1;
  new_entry->x_pos = x;
  new_entry->y_pos = y;

  if(gl_sprite_end)
    gl_sprite_end->next = new_entry;
  else
    gl_sprite_start = new_entry;
  gl_sprite_end = new_entry;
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
  if(last_path)
  {
    last_path->next = path;
  } else
  {
    first_path = path;
  }
  last_path = path;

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
    OBJECT_DESTROY(parser, true);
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
