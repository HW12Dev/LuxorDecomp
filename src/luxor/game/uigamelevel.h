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

class uiGameLevel : public uiVisualWidget, public phyResolver, public phyCollider {
  UIWIDGET_SETUP(uiGameLevel, uiVisualWidget, "uigamelevel.h", 130);
public:
  uiGameLevel();
protected:
  virtual void _render(int,int);
  virtual void _update(int,int);
  virtual bool _inputEvent(e_uiEvent, int, int, int, bool, bool);

  virtual void _activate();
  virtual void _deactivate();

protected:
  virtual void _parseParams(Parser* parser, char* token);

protected:
  void _addWorkingPath(const char* splinepath);
  void _finalizeGraph();

  static void _parsePathFile(_W_Path_s* path, Parser* parser, int* readVertices);
  

public:
  virtual void buildCollisionDatabase() OVERRIDE;

  int getStartNode(int);
  int getTermNode(int);
  float getNextNodeDistance(int, int);


  _W_Path_s* firstpath;
  _W_Path_s* lastpath;

  char mapname[0x80];

  int debugsplinepathbelowdepth;
  int debugsplinepathabovedepth;
  int debugsplinepathtextdepth;
  int gamelevelwarningpsysdepth;
  int debugfont;
};
