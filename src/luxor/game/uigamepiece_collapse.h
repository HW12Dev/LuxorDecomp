#pragma once

#include "uiwidget.h"

class uiGamePiece_Collapse : public uiWidget {
  UIWIDGET_SETUP(uiGamePiece_Collapse, uiWidget, "uigamepiece_collapse.h", 31);

  uiGamePiece_Collapse();
  
  virtual void _render(int,int) {};
  virtual void _update(int,int) {};
public:
  static bool s_init() {return true;}

private:
  int particalsysteminstance;
};