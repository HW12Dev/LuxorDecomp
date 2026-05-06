#include "gameentry.h"

#include "gamemenustate.h"

// FUNCTION: LUXOR 0x00409050
gameMainState* gameEntry::_initGameMainState()
{
  return MEMORYMGR_NEW(MEMORY_BANK_GAME, gameMenuState, "gameentry.cpp", 49);
}

// FUNCTION: LUXOR 0x004090C0
const char *gameEntry::_getDepthFileName()
{
  return "data/uiscript/depths.txt";
}
