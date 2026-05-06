#define UI2_INTERNAL
#include "uisubsystem.h"

UI2_API uiSubsystem* g_ui;

uiSubsystem::uiSubsystem() {}

int uiSubsystem::initialize(Preferences *)
{
  return 0;
}

void uiSubsystem::gfxStatistics(bool, const char *fontPath)
{
}

uiWidget *uiSubsystem::loadUI(const char *)
{
  return nullptr;
}

void uiSubsystem::pushDialog(uiDialog *, bool) {}

void uiSubsystem::popDialog(uiDialog *, bool) {}

void uiSubsystem::setTopLevelWidget(uiWidget *) {}

uiDialog *uiSubsystem::topDialog()
{
  return nullptr;
}

bool uiSubsystem::isDialogPushed(uiDialog *) { return false; }

void uiSubsystem::reportDialogStack() {}

int uiSubsystem::render(unsigned int)
{
  return 0;
}

void uiSubsystem::s_registerWidget(const char *type, uiWidget *(__cdecl *)())
{
}

void uiSubsystem::inputEvent(e_uiEvent, int, int, int) {}

bool uiSubsystem::topDialogIsIdle(uiDialog *)
{
  return false;
}

int uiSubsystem::shutdown() { return 0; }

void uiSubsystem::forceTerminate() {}
