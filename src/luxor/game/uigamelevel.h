#pragma once

#include "uiwidget.h"

#include "physics/phycollider.h"
#include "physics/phyresolver.h"

#include "fv2.h"

struct _W_Path_s {
  int vertexcount;
  fv2* vertices;
  int* indices;
  _W_Path_s* next;
};

class gameEngine;

class uiGameLevel : public uiVisualWidget, public phyResolver, public phyCollider {
  UIWIDGET_SETUP(uiGameLevel, uiVisualWidget, "uigamelevel.h", 130);
public:
  uiGameLevel();
protected:
  virtual void _render(int,int) OVERRIDE;
  virtual void _update(int,int) OVERRIDE;
  virtual bool _inputEvent(e_uiEvent, int, int, int, bool, bool) OVERRIDE;

  virtual void _activate() OVERRIDE;
  virtual void _deactivate() OVERRIDE;

protected:
  virtual void _parseParams(Parser* parser, char* token);

protected:
  void _addGLSprite(const char* depth, const char* sprite_name, int x, int y);
  void _addWorkingPath(const char* splinepath);
  void _finalizeGraph();

  static void _parsePathFile(_W_Path_s* path, Parser* parser, int* readVertices);
  

public:
  virtual void buildCollisionDatabase() OVERRIDE;

  int getStartNode(int);
  int getTermNode(int);
  float getNextNodeDistance(int, int);


  _W_Path_s* first_path;
  _W_Path_s* last_path;

  struct _SpriteEntry_s
  {
    int depth;
    char sprite_name[128];
    int sprite;
    int x_pos;
    int y_pos;
    _SpriteEntry_s* next;
  };
  _SpriteEntry_s* gl_sprite_start;
  _SpriteEntry_s* gl_sprite_end;


  int path_count;
  int warning_psys;

  char map_name[0x80];
  gameEngine *gameengine;
  int debug_spline_path_below_depth;
  int debug_spline_path_above_depth;
  int debug_spline_path_text_depth;
  int warning_psys_depth;
  int debug_font;
};
