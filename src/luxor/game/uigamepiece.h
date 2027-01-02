#pragma once

#include "uiwidget.h"

#include "physics/phycollider.h"

struct _PieceData_s;
class gameEngine;

struct _PieceMetadata_s {
    int sprite;
    int shadow_sprite;
    int width;
    int height;
    int frame_count;
    int idle_psys;
    float radius;
    float unknown;
};

enum e_PieceData_PieceType {
  e_PieceData_PieceType_Ball1 = 0x0,
  e_PieceData_PieceType_Ball2 = 0x1,
  e_PieceData_PieceType_Ball3 = 0x2,
  e_PieceData_PieceType_Ball4 = 0x3,
  e_PieceData_PieceType_Ball5 = 0x4,
  e_PieceData_PieceType_Ball6 = 0x5,
  e_PieceData_PieceType_Ball7 = 0x6,
  e_PieceData_PieceType_Vise = 0x7,
  e_PieceData_PieceType_BallBomb = 0x8,
  e_PieceData_PieceType_LightingBeam = 0x9,
  e_PieceData_PieceType_Wild = 0xA,
  e_PieceData_PieceType_Unknown11 = 0xB,

  e_PieceData_PieceType_NumTypes
};

enum e_PieceEffect {
  e_PieceEffect_Unknown0 = 0,
  e_PieceEffect_Unknown1 = 1,
  e_PieceEffect_Unknown2 = 2,
  e_PieceEffect_Reverse = 3,
  e_PieceEffect_Unknown4 = 4,
  e_PieceEffect_Slow = 5,
  e_PieceEffect_Stop = 6,
  e_PieceEffect_Unknown8 = 8,
};

class uiGamePiece : public uiWidget /*, public phyCollider*/ {
  UIWIDGET_SETUP(uiGamePiece, uiWidget, "", 0);

  uiGamePiece() : uiWidget() {}


  virtual void _render(int x, int y) OVERRIDE;
  virtual void _update(int x, int y) OVERRIDE;
public:

  static void s_setGameEngine(gameEngine* engine);
  static bool s_init();

  static float s_getRadius(e_PieceData_PieceType type);
  static int s_getFrameCount(e_PieceData_PieceType type);

  void setData(_PieceData_s* data) {piece_data = data;}

private:
  static _PieceMetadata_s s_pieceData[e_PieceData_PieceType_NumTypes];
  static gameEngine* s_gameEngine;
  static int s_depthHiddenOverlay;
  static int s_depthNShadow;
  static int s_depthHShadow;
  static int s_depthHidden;
  static int s_depthNPsys;
  static int s_depthHPsys;
  static int s_depthDebugText;
  static int s_debugFont;
  static int s_spriteOverlayId;

private:
  void _renderDebugGameLogic(int x, int y);

  _PieceData_s* piece_data;
};