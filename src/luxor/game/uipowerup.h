#pragma once

#include "uiwidget.h"

class uiPowerup : public uiWidget {
  UIWIDGET_SETUP(uiPowerup, uiWidget, "", 0);

  
  virtual void _render(int,int);
  virtual void _update(int,int);
public:
  static bool s_init() {return true;}
};