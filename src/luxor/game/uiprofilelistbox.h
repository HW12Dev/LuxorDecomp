#pragma once

#include "uiwidget.h"

class uiProfileListbox : public uiRadioGroup {
  UIWIDGET_SETUP(uiProfileListbox, uiRadioGroup, "uiprofilelistbox.h", 48);
  
  virtual void _render(int,int) {};
  virtual void _update(int,int) {};
};