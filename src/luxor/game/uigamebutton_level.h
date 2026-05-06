#pragma once

#include "uiwidget.h"

class uiGameButton_Level : public uiRadioButton {
  UIWIDGET_SETUP(uiGameButton_Level, uiRadioButton, "", 0);
public:
  uiGameButton_Level();

  void setCanInteract(bool value) { caninteract = value; }

protected:
  virtual bool _inputEvent(e_uiEvent a1, int a2, int a3, int a4, bool a5, bool a6);

protected:
  bool caninteract;
};