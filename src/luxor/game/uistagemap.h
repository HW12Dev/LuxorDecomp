#pragma once

#include "uiwidget.h"

#include "uigamebutton_level.h"

struct uiStageMap_StageData {
  char stagename[128];
  int levelcount;
  uiGameButton_Level* stagebutton;
  uiGameButton_Level** levelbuttons;
  uiRadioGroup* levelradiogroup;

  int* leveldata;
};

// 0x168 bytes
class uiStageMap : public uiVisualWidget {
  UIWIDGET_SETUP(uiStageMap, uiVisualWidget, "uistagemap.h", 52);
public:
  uiStageMap();
protected:

  virtual void _render(int,int) OVERRIDE;
  virtual void _update(int,int) OVERRIDE;

  virtual void _parseParams(Parser* parser, char* token) OVERRIDE;

private:
  void _loadMapName(int stage, int level);
  const char* _getMapName(int stage, int level);

public:
  int getStage();
  int getLevel();

  int getStageValue();
  int getLevelValue();

  void setStageAndLevel(int stage, int level);

  void setCurrentStage(int stage) {currentstage = stage;}

private:


  int depthbutton;
  int stagecount;

  uiStageMap_StageData* stagedata;

  uiRadioGroup* rgstages;
  uiTextWidget* tstagename;
  uiTextWidget* tstagenum;
  uiTextWidget* tmapname;

  int currentstage;

  int mapcount;
  char** mapnames;

  int levelpsys;
  int levelpsysinstance;

  int stagepsys;
  int stagepsysinstance;

  int stagecompletepsys;
  int stagecompletepsysinstance;

  int selectedstage;
  int selectedlevel;


  bool ingame_bool;

  int stagevalue;
  int levelvalue;
};