#include "uigamepiece.h"

#include "gameconstants.h"
#include "gameengine.h"
#include "gfxsubsystem.h"

// GLOBAL: LUXOR 0x00426740
_PieceMetadata_s uiGamePiece::s_pieceData[e_PieceData_PieceType_NumTypes] = {
  {-1, -1, -1, -1, -1, 0, 16.f, 0.f},
  {-1, -1, -1, -1, -1, 0, 16.f, 0.f},
  {-1, -1, -1, -1, -1, 0, 16.f, 0.f},
  {-1, -1, -1, -1, -1, 0, 16.f, 0.f},
  {-1, -1, -1, -1, -1, 0, 16.f, 0.f},
  {-1, -1, -1, -1, -1, 0, 16.f, 0.f},
  {-1, -1, -1, -1, -1, 0, 16.f, 0.f},
  {-1, -1, -1, -1, -1, 0, 16.f, 0.f},
  {-1, -1, -1, -1, -1, 0, 16.f, 0.f},
  {-1, -1, -1, -1, -1, 0, 16.f, 0.f},
  {-1, -1, -1, -1, -1, 0, 32.f, 0.f},
  {-1, -1, -1, -1, -1, 0, 16.f, 0.f},
  //{-1, -1, -1, -1, -1, 0, 0.f, 0.f}
};

// GLOBAL: LUXOR 0x004289D8
gameEngine* uiGamePiece::s_gameEngine = nullptr;
// GLOBAL: LUXOR 0x004289F4
int uiGamePiece::s_depthHiddenOverlay = 0;
// GLOBAL: LUXOR 0x004289DC
int uiGamePiece::s_depthNShadow = 0;
// GLOBAL: LUXOR 0x004289E0
int uiGamePiece::s_depthHShadow = 0;
// GLOBAL: LUXOR 0x004289E4
int uiGamePiece::s_depthHidden = 0;
// GLOBAL: LUXOR 0x004289E8
int uiGamePiece::s_depthNPsys = 0;
// GLOBAL: LUXOR 0x004289EC
int uiGamePiece::s_depthHPsys = 0;
// GLOBAL: LUXOR 0x004289F0
int uiGamePiece::s_depthDebugText = 0;
// GLOBAL: LUXOR 0x004266A0
int uiGamePiece::s_debugFont = 0;
// GLOBAL: LUXOR 0x004266A4
int uiGamePiece::s_spriteOverlayId = 0;

// FUNCTION: LUXOR 0x00411960
void uiGamePiece::s_setGameEngine(gameEngine* engine)
{
  s_gameEngine = engine;
}

const char* sc_pieceSpriteOverlayFile[] = {"data/sprites/game/ball_overlay.spr"};
// GLOBAL: LUXOR 0x004266AC
const char* sc_pieceSpriteFiles[] = {
  "data/sprites/game/ball_1.spr",
  "data/sprites/game/ball_2.spr",
  "data/sprites/game/ball_3.spr",
  "data/sprites/game/ball_4.spr",
  "data/sprites/game/ball_5.spr",
  "data/sprites/game/ball_6.spr",
  "data/sprites/game/ball_7.spr",
  "data/sprites/game/vise.spr",
  "",
  "",
  "data/sprites/game/ball_wild.spr",
  "data/sprites/particles/vise.spr",
};
// GLOBAL: LUXOR 0x004266DC
const char* sc_pieceShadowSpriteFiles[] = {
  "data/sprites/game/ball_shadow.spr",
  "data/sprites/game/ball_shadow.spr",
  "data/sprites/game/ball_shadow.spr",
  "data/sprites/game/ball_shadow.spr",
  "data/sprites/game/ball_shadow.spr",
  "data/sprites/game/ball_shadow.spr",
  "data/sprites/game/ball_shadow.spr",
  "",
  "",
  "",
  "data/sprites/game/ball_shadow.spr",
  "",
};
// GLOBAL: LUXOR 0x0042670C
const char* sc_piecePsysFiles[] = {
  "",
  "",
  "",
  "",
  "",
  "",
  "",
  "",
  "data/psys/idle_ball_bomb.psys",
  "",
  "data/psys/idle_ball_wild.psys",
  ""
};

// FUNCTION: LUXOR 0x00411970
bool uiGamePiece::s_init()
{
  for(int i = 0; i < ARRAYSIZE(s_pieceData); i++)
  {
    if(!*sc_pieceSpriteFiles[i])
      continue;

    _PieceMetadata_s* meta = &s_pieceData[i];
    meta->sprite = g_gfx->createSprite(sc_pieceSpriteFiles[i]);
    if(meta->sprite == -1)
      return false;
    if(g_gfx->isHardwareAccelerated())
    {
      if(*sc_pieceShadowSpriteFiles[i])
      {
        meta->shadow_sprite = g_gfx->createSprite(sc_pieceShadowSpriteFiles[i]);
        if(meta->shadow_sprite == -1)
          return false;
      }
    }
    meta->width = g_gfx->getSpriteWidth(meta->sprite);
    meta->height = g_gfx->getSpriteHeight(meta->sprite);
    meta->frame_count = g_gfx->getSpriteFrameCount(meta->sprite, 0);
    if(*sc_piecePsysFiles[i])
      meta->idle_psys = g_gfx->createParticleSystem(sc_piecePsysFiles[i]);
    meta->unknown = meta->radius * PI / (float)meta->frame_count;
  }
  if(g_gfx->isHardwareAccelerated())
  {
    if(*sc_pieceSpriteOverlayFile[0])
      s_spriteOverlayId = g_gfx->createSprite(sc_pieceSpriteOverlayFile[0]);
  }
  uiGamePiece::s_depthHiddenOverlay = uiWidget::s_getDepthValue("GamePieceHiddenOverlay");
  uiGamePiece::s_depthNShadow = uiWidget::s_getDepthValue("GamePieceNShadow");
  uiGamePiece::s_depthHShadow = uiWidget::s_getDepthValue("GamePieceHShadow");
  uiGamePiece::s_depthHidden = uiWidget::s_getDepthValue("GamePieceHidden");
  uiGamePiece::s_depthNPsys = uiWidget::s_getDepthValue("GamePieceNormalPsys");
  uiGamePiece::s_depthHPsys = uiWidget::s_getDepthValue("GamePieceHiddenPsys");
  uiGamePiece::s_depthDebugText = uiWidget::s_getDepthValue("GamePieceDebugText");
  uiGamePiece::s_debugFont = g_gfx->createFont("data/fonts/debug.font");
  return uiGamePiece::s_debugFont != -1;
}

float uiGamePiece::s_getRadius(e_PieceData_PieceType type)
{
  return s_pieceData[type].radius;
}

int uiGamePiece::s_getFrameCount(e_PieceData_PieceType type)
{
  return s_pieceData[type].frame_count;
}

// incorrect logic, so i can see the pieces
// STUB: LUXOR 0x00411D20
void uiGamePiece::_render(int x, int y)
{
  if(!piece_data || (piece_data->flags & e_PieceData_Flags_Allocated) == 0)
    return;

  g_gfx->bltx_f(
    this->depth,
    0,
    s_pieceData[piece_data->piece_type].sprite,
    x_pos + x, y_pos + y,
    0,
    piece_data->frame,
    g_whiteColor,
    0xff,
    1.f,
    true,
    0.f,
    true
  );


  _renderDebugGameLogic(x, y);
}

// incorrect logic, so i can see the pieces
// STUB: LUXOR 0x00411F00
void uiGamePiece::_update(int x, int y)
{
  if(!piece_data || (piece_data->flags & e_PieceData_Flags_Allocated) == 0)
    // killPsys
    return;
  x_pos = piece_data->position_offset.x + piece_data->screen_position.x - s_pieceData[piece_data->piece_type].width / 2;
  y_pos = piece_data->position_offset.y + piece_data->screen_position.y - s_pieceData[piece_data->piece_type].height / 2;
  unknown17 = s_pieceData[piece_data->piece_type].width + x_pos;
  unknown18 = s_pieceData[piece_data->piece_type].height + y_pos;
}

// Found in the Mac Steam version of the game, doesn't make it to PC Steam
void uiGamePiece::_renderDebugGameLogic(int x, int y)
{


  const char* state = "";
  switch(piece_data->piece_state)
  {
    case e_PieceData_State_Idle:
      state = "I";
      break;
    case e_PieceData_State_Inserting:
      state = "INS";
      break;
    case e_PieceData_State_Collapsing:
      state = "COL";
      break;
    case e_PieceData_State_ChainReaction_1:
      state = "CR";
      break;
    case e_PieceData_State_ChainReaction_2:
      state = "R";
      break;
    case e_PieceData_State_Momentum:
      state = "M";
      break;
      case e_PieceData_State_Vise:
      state = "V";
      break;
      case e_PieceData_State_ToBeFreed:
      state = "D";
      break;
      case e_PieceData_State_Unknown8_W:
      state = "W";
      break;
      case e_PieceData_State_Unknown9_F:
      state = "F";
      break;
  }
    

  
  // utf8 print doesn't do anything on windows
  UTF32_t text[0x80];
  memset(text, 0, sizeof(text));
  str::ncpy(text, (UTF8_t*)state, sizeof(text) / sizeof(text[0]));
  g_gfx->print(s_depthDebugText, s_debugFont, 0, 2, x + (int)piece_data->screen_position.x, y + (int)piece_data->screen_position.y + 15, -1, 0xff, text);
}