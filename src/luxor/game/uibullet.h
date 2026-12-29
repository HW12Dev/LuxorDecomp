#pragma once

#include "uiwidget.h"

class uiBullet : public uiWidget {
  UIWIDGET_SETUP(uiBullet, uiWidget, "uibullet.h", 51);
  
  virtual void _render(int,int) {};
  virtual void _update(int,int) {};
public:
  static bool s_init() {return true;}
};