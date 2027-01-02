#pragma once

#include "uiwidget.h"

#include "physics/phycollider.h"
#include "physics/phyresolver.h"

#include "fv2.h"

struct _W_Path_s {
  int vertexcount;
  fv2_t* vertices;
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
  void _freeWorkingPaths();
  void _finalizeGraph();

  static void _parsePathFile(_W_Path_s* path, Parser* parser, int* readVertices);
  

public:
  virtual void buildCollisionDatabase() OVERRIDE;

  int getStartNode(int node_set);
  int getTermNode(int node_set);
  float getNextNodeDistance(int node_set, int node);

  // distance is 0-1
  void setViseTrigger(int node_set, float vise_spawn_distance);
  void setMidTrigger(int node_set, float mid_start_distance, float mid_end_distance);

  void setGameEngine(gameEngine* engine) {this->game_engine = engine;}

  void fixDValue(int& node_set, int& node_idx, float& distance);
  float getCurrentDistance(int node_set, int node_idx, float distance) const;

  void evalPath(fv2_t& out_position, fv2_t& out_dir, int node_set, int node_idx, float distance);
  float evalDValueDist(int a_node_set, int a_node_idx, float a_distance, int b_node_set, int b_node_idx, float b_distance);
  float evalDist(int a_node_set, int a_node_idx, float a_distance, int b_node_set, int b_node_idx, float b_distance);

  int pathCount() const {return path_count;}

  enum e_NodeInfo_Flags {
    e_NodeInfo_Flags_None = 0,
    e_NodeInfo_Flags_Spawn = 1,
    e_NodeInfo_Flags_Terminate = 2,
    e_NodeInfo_Flags_Hidden = 4
  };
  struct _NodeInfo_s {
    BSpline2 spline;
    float distance_to_next;
    e_NodeInfo_Flags flags;
  };
  struct _NodeSet_s {
    int num_nodes;
    float total_distance;
    float vise_spawn_distance;
    float mid_start_distance;
    float min_end_distance;
    float path_win_dist;
    int warning_psys;
    _NodeInfo_s* node_data;
  };

  _W_Path_s* first_working_path;
  _W_Path_s* last_working_path;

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

  _NodeSet_s* node_sets;

  int path_count;
  int warning_psys;

  char map_name[0x80];
  gameEngine *game_engine;
  int debug_spline_path_below_depth;
  int debug_spline_path_above_depth;
  int debug_spline_path_text_depth;
  int warning_psys_depth;
  int debug_font;
};
