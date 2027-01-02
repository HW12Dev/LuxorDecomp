#pragma once

#include "object.h"

#ifdef UI2_INTERNAL
#define UI2_API __declspec(dllexport)
#else
#define UI2_API __declspec(dllimport)
#endif

class Preferences;

class uiSubsystem;
extern UI2_API uiSubsystem* g_ui;

class uiWidget;
class uiDialog;


enum e_uiEvent {
  e_uiEvent_MouseMove = 0,
  e_uiEvent_LeftMouseDown = 1,
  e_uiEvent_LeftMouseUp = 2,
  e_uiEvent_KeyDown = 3,
  e_uiEvent_KeyUp = 4
};

// 68 bytes
class UI2_API uiSubsystem : public Allocator<uiSubsystem, MEMORY_BANK_UI> {
public:
  uiSubsystem();
  int initialize(Preferences*);

  void gfxStatistics(bool, const char* fontPath);
  uiWidget* loadUI(const char*);

  void pushDialog(uiDialog*, bool);
  void popDialog(uiDialog*, bool);
  
  void setTopLevelWidget(uiWidget*);

  uiDialog* topDialog();
  bool isDialogPushed(uiDialog*);

  void reportDialogStack();

  int render(unsigned int);

  static void s_registerWidget(const char* type, uiWidget*(__cdecl*)());

  void inputEvent(e_uiEvent, int, int, int);

  bool topDialogIsIdle(uiDialog*);

  int shutdown();
  void forceTerminate();

private:
  char classsize[68];
};