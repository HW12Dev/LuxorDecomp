#include "uigamebutton_level.h"

#include "gfxsubsystem.h"

uiGameButton_Level::uiGameButton_Level()
{
  caninteract = false;
}

bool uiGameButton_Level::_inputEvent(e_uiEvent a1, int a2, int a3, int a4, bool a5, bool a6)
{
  return !caninteract && uiRadioButton::_inputEvent(a1, a2, a3, a4, a5, a6);
}

