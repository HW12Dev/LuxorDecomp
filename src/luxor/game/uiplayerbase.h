#pragma once

#include "uiwidget.h"

class uiPlayerBase : public uiWidget {
  UIWIDGET_SETUP(uiPlayerBase, uiWidget, "uiplayerbase.h", 59);
  
  virtual void _render(int,int) {};
  virtual void _update(int,int) {};
  
public:
  static bool s_init() {return true;}
};