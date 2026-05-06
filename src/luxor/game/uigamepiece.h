#pragma once

#include "uiwidget.h"

#include "physics/phycollider.h"

class uiGamePiece : public uiWidget /*, public phyCollider*/ {
  UIWIDGET_SETUP(uiGamePiece, uiWidget, "", 0);


  virtual void _render(int,int) {};
  virtual void _update(int,int) {};
};