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

  node_sets = nullptr;
  path_count = 0;

  first_working_path = nullptr;
  last_working_path = nullptr;

  game_engine = nullptr;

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
  if(last_working_path)
  {
    last_working_path->next = path;
  } else
  {
    first_working_path = path;
  }
  last_working_path = path;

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

// FUNCTION: LUXOR 0x0040FEC0
void uiGameLevel::_freeWorkingPaths() 
{
  _W_Path_s* path = first_working_path;
  while (path)
  {
    if (path->vertices)
      g_MemoryPtr->free(MEMORY_BANK_MAIN, path->vertices);
    if (path->indices)
      g_MemoryPtr->free(MEMORY_BANK_MAIN, path->indices);
    _W_Path_s* next = path->next;
    g_MemoryPtr->free(MEMORY_BANK_UI, path);
    path = next;
  }

  last_working_path = nullptr;
  first_working_path = nullptr;
}

// FUNCTION: LUXOR 0x004108A0
void uiGameLevel::_finalizeGraph()
{
  path_count = 0;
  _W_Path_s* path = nullptr;
  for(path = first_working_path; path; path = path->next)
    path_count++;
  
  if (path_count == 0)
  {
    udLogger::log(LOGGER_ERROR, "^CFF0000_finalizeGraph:^c ^CFF0000No paths defined^c\f");
    return;
  }

  node_sets = MEMORYMGR_NEW_ARR(MEMORY_BANK_UI, _NodeSet_s, path_count, "uigamelevel.cpp", 643);
  if(!node_sets)
  {
    udLogger::log(LOGGER_ERROR, "^CFF0000_finalizeGraph:^c ^CFF0000Memory Allocation Error^c\f");
    return;
  }
  
  path = first_working_path;
  for(int set = 0; set < path_count; set++)
  {
    node_sets[set].node_data = MEMORYMGR_NEW_ARR(MEMORY_BANK_UI, _NodeInfo_s, path->vertexcount, "uigamelevel.cpp", 654);
    if(!node_sets[set].node_data)
      break;

    int i;
    for(i = 0; i < path->vertexcount; i++)
    {
      node_sets[set].node_data[i].spline.position = path->vertices[path->indices[i]];
      node_sets[set].node_data[i].flags = e_NodeInfo_Flags_None;
    }


    node_sets[set].num_nodes = path->vertexcount;
    node_sets[set].warning_psys = -1;
    node_sets[set].total_distance = 0.f;

    for(i = 0; i < path->vertexcount; i++)
    {
      if(i + 1 < path->vertexcount)
      {
        node_sets[set].node_data[i].distance_to_next = fv2::distance(node_sets[set].node_data[i].spline.position, node_sets[set].node_data[i + 1].spline.position);
        node_sets[set].total_distance += node_sets[set].node_data[i].distance_to_next;
      }
    }

    // TODO: more here

    path = path->next;
    if(!path)
      break;
  }

  _freeWorkingPaths();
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
        path->vertices = MEMORYMGR_NEW_ARR(MEMORY_BANK_MAIN, fv2_t, path->vertexcount, "uigamelevel.cpp", 565);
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


int uiGameLevel::getStartNode(int node_set)
{
  return 0;
}

int uiGameLevel::getTermNode(int node_set)
{
  return node_sets[node_set].num_nodes - 1;
}

// FUNCTION: LUXOR 0x004110D0
float uiGameLevel::getNextNodeDistance(int node_set, int node)
{
  if(node < 0)
    return 100.f;
  if(node + 1 >= node_sets[node_set].num_nodes)
    return 100.f;
  return node_sets[node_set].node_data[node].distance_to_next;
}

void uiGameLevel::setViseTrigger(int node_set, float vise_spawn_distance)
{
  node_sets[node_set].vise_spawn_distance = vise_spawn_distance * node_sets[node_set].total_distance;
}

void uiGameLevel::setMidTrigger(int node_set, float mid_start_distance, float mid_end_distance)
{
  node_sets[node_set].mid_start_distance = mid_start_distance * node_sets[node_set].total_distance;
  node_sets[node_set].min_end_distance = mid_end_distance * node_sets[node_set].total_distance;
}

// FUNCTION: LUXOR 0x00410B50
void uiGameLevel::fixDValue(int& node_set, int& node_idx, float& distance)
{
  if(getNextNodeDistance(node_set, node_idx) <= distance)
  {
    do
    {
      distance -= getNextNodeDistance(node_set, node_idx);
      node_idx++;
    }
    while(getNextNodeDistance(node_set, node_idx) <= distance);
  }
  if(distance < 0.f)
  {
    do
    {
      node_idx--;
      distance += getNextNodeDistance(node_set, node_idx);
    } while (distance < 0.f);
    
  }
}

float uiGameLevel::getCurrentDistance(int node_set, int node_idx, float distance) const
{
  for(int i = 0; i < node_idx; i++)
  {
    distance = distance + node_sets[node_set].node_data[i].distance_to_next;
  }
  return distance;
}

// FUNCTION: LUXOR 0x00410BF0
void uiGameLevel::evalPath(fv2_t& out_position, fv2_t& out_dir, int node_set, int node_idx, float distance)
{
  int next_node_idx = 0;
  
  int cur_node_idx = node_idx;
  fixDValue(node_set, node_idx, distance);
  if(node_idx < 0 || node_idx >= node_sets[node_set].num_nodes - 1)
    distance = 0.f;

  int term_node = node_sets[node_set].num_nodes - 1;
  if(node_idx + 1 >= 0)
  {
    next_node_idx = node_sets[node_set].num_nodes - 1;
    if (node_idx + 1 <= term_node)
      next_node_idx = node_idx + 1;
  }

  bool at_end;

  if(node_idx >= 0)
  {
    at_end = node_idx == term_node;
    if (node_idx <= term_node)
      goto jump_label;
    cur_node_idx = node_sets[node_set].num_nodes - 1;
  }
  else
  {
    cur_node_idx = 0;
  }
  at_end = cur_node_idx == term_node;

jump_label:
  if(at_end)
  {
    out_position = node_sets[node_set].node_data[cur_node_idx].spline.position;
  }
  else
  {
    const fv2_t& next_pos = node_sets[node_set].node_data[next_node_idx].spline.position;
    const fv2_t& cur_pos = node_sets[node_set].node_data[cur_node_idx].spline.position;

    float next_node_distance = getNextNodeDistance(node_set, cur_node_idx);
    float t = distance / next_node_distance;

    // May be wrong
    out_position.x = cur_pos.x * (1 - t) + next_pos.x * t;
    out_position.y = cur_pos.y * (1 - t) + next_pos.y * t;

  }
  // TODO: _evalDir()
}

// FUNCTION: LUXOR 0x00411110
float uiGameLevel::evalDValueDist(int a_node_set, int a_node_idx, float a_distance, int b_node_set, int b_node_idx, float b_distance)
{
  if(a_node_idx == b_node_idx)
    return b_distance - a_distance;
  if(a_node_idx >= b_node_idx)
  {
    if(a_node_idx <= b_node_idx)
      return 0.f;
    int node = a_node_idx - 1;
    float next_node_distance;
    float i;
    for(i = -a_distance; node > b_node_idx; i -= next_node_distance)
      next_node_distance = getNextNodeDistance(a_node_set, node--);
    return i - getNextNodeDistance(b_node_set, b_node_idx) - b_distance;
  }
  else
  {
    int node = a_node_idx + 1;
    float j;
    float next_node_distance;
    for (j = getNextNodeDistance(a_node_set, a_node_idx) - a_distance; node < b_node_idx; j += next_node_distance)
      next_node_distance = getNextNodeDistance(a_node_set, node++);
    return j + b_distance;
  }

}

// FUNCTION: LUXOR 0x004111E0
float uiGameLevel::evalDist(int a_node_set, int a_node_idx, float a_distance, int b_node_set, int b_node_idx, float b_distance)
{
  if (a_node_idx < 0)
    return evalDValueDist(a_node_set, a_node_idx, a_distance, b_node_set, b_node_idx, b_distance);
  if (b_node_idx - a_node_idx > 1)
    return evalDValueDist(a_node_set, a_node_idx, a_distance, b_node_set, b_node_idx, b_distance);
  fv2_t a_pos;
  fv2_t a_dir;
  fv2_t b_pos;
  fv2_t b_dir;
  evalPath(a_pos, a_dir, a_node_set, a_node_idx, a_distance);
  evalPath(b_pos, b_dir, b_node_set, b_node_idx, b_distance);
  return fv2::distance(a_pos, b_pos);
}
