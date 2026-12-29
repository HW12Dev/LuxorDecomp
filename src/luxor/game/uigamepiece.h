#pragma once

#include "uiwidget.h"

#include "physics/phycollider.h"

struct _PieceData_s;

class uiGamePiece : public uiWidget /*, public phyCollider*/ {
  UIWIDGET_SETUP(uiGamePiece, uiWidget, "", 0);


  virtual void _render(int x, int y) OVERRIDE;
  virtual void _update(int x, int y) OVERRIDE;
public:
  static bool s_init() {return true;}


private:
  void _renderDebugGameLogic(int x, int y);

  _PieceData_s* piece_data;
};