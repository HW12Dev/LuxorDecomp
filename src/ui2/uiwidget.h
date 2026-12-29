#pragma once

#ifdef UI2_INTERNAL
#define UI2_API __declspec(dllexport)
#else
#define UI2_API __declspec(dllimport)
#endif

#include "decomphelpers.h"

#include "memorymanager.h"

#include "object.h"
#include "strtypes.h"

#include "uisubsystem.h"
#include "core_parser.h"

#include <stdio.h>
#include <string.h>

class snd3dHandle;

class uiWidget;

struct _WidgetMap_s {
  typedef void(__cdecl*CallbackType)(uiWidget*, void*, int, int);

  const char* widgetname;
  CallbackType onhover;
  CallbackType onpressed;
  CallbackType unknown2;
  CallbackType unknown3;
  CallbackType unknown4;

  _WidgetMap_s(const char* widgetname, CallbackType onpressed)
  {
    this->widgetname = widgetname;
    this->onhover = nullptr;
    this->onpressed = onpressed;
    this->unknown2 = nullptr;
    this->unknown3 = nullptr;
    this->unknown4 = nullptr;
  }
};

enum e_uiProgressEvent {};

struct _uiTrace_s;

struct _WidgetList_s {
  uiWidget* obj;
  _WidgetList_s* next;
};

#define UIWIDGET_ALLOCATOR(type, file, line) \
static uiWidget* s_allocator() \
{\
  return MEMORYMGR_NEW(MEMORY_BANK_UI, type, file, line)();\
}

#define UIWIDGET_SETUP(type, parenttype, allocfile, allocline) \
public:\
UIWIDGET_ALLOCATOR(type, allocfile, allocline); \
virtual const char* getType() OVERRIDE {return #type;} \
virtual bool isType(const char* t) OVERRIDE {return stricmp(t, #type) == 0 || parenttype::isType(t);} \
virtual void destroy(bool freeMem) OVERRIDE {object_utils::s_destroy(this, freeMem, MEMORY_BANK_UI);}

#define WF_ACTIVE (1 << 0)
#define WF_VISIBLE (1 << 1)
#define WF_INPUT_FOCUS (1 << 2)
#define WF_ALPHA_TEST (1 << 3)
#define WF_ROOT_COORDS (1 << 4)
#define WF_IGNORE_ALPHA (1 << 5)

#define WF_OVERRIDE_VISIBLE (1 << 9)

#define UIB_PRESSED (1 << 16)
#define UIB_HOVER (1 << 17)
#define UIB_DONTDRAWIDLE (1 << 18)

#define WIDGET_HAS_FLAG(widget, flag_) ((widget->flags & flag_) != 0)
#define WIDGET_SET_FLAG(widget, flag_) widget->flags |= (flag_);
#define WIDGET_UNSET_FLAG(widget, flag_) widget->flags &= ~(flag_);

class gameMenuState;
class UI2_API uiWidget {
  friend class gameMenuState;
public:
  uiWidget();

public:
  virtual void applyScriptlet(const char*);
protected:
  virtual bool _parseBoolean(Parser* parser);
  virtual void _parseParams(Parser* parser, char* token);
  virtual void _parseFlags(Parser* parser);
  virtual void _parseSingleFlag(const char*);
public:
  virtual void update(int x, int y);
  virtual void render(int x, int y);
  virtual bool inputEvent(e_uiEvent,int,int,int,bool,bool);
  virtual void initialize();

  virtual const char* getType();
  virtual bool isType(const char*);

  virtual void destroy(bool); // windows only

  virtual bool testBounds(int,int);
  virtual void setVisible(bool visible, bool applyToChildren);
  virtual void setInputFocus(bool,bool);

  // these two are here in reverse order, MSVC flips their order for some reason
  virtual void setActive(bool,bool);
  virtual bool setActive(void) const;

  virtual void overrideVisible(bool);
  virtual void overrideInputFocus(bool);
  virtual void overrideActive(bool);
  virtual bool getVisible() const;
  virtual bool getInputFocus() const;
  virtual bool getOverrideVisible() const;
  virtual bool getOverrideInputFocus() const;
  virtual bool getOverrideActive() const;
  virtual int getWidth() const;
  virtual int getHeight() const;
  virtual void setWidth(int);
  virtual void setHeight(int);
  virtual _uiTrace_s* trace(int,int,int,const char*);
  virtual snd3dHandle* _playWithPan(const char*, unsigned int, float, int);
protected:
  virtual void _initialize();
  virtual void _render(int a1, int a2) = 0;
  virtual void _update(int a1, int a2) = 0;
  virtual bool _inputEvent(e_uiEvent a1, int a2, int a3, int a4, bool a5, bool a6);
  virtual _uiTrace_s* _trace(int,int,int,const char*);
  virtual void _showWidget();
  virtual void _hideWidget();
  virtual void _activate();
  virtual void _deactivate();
  virtual void _gainFocus();
  virtual void _loseFocus();
public:
  virtual void setAlpha(unsigned char, unsigned int, unsigned int, bool);

  void setWidgetStates(bool visible, bool active, bool inputFocus, bool a4);

  uiWidget* getWidget(const char*, int);

  void assignCallbacks(_WidgetMap_s*, void*);

  void addChild(uiWidget* newChild, bool a2);
  void detachFromParent();

  static int s_getDepthValue(const char* depth);

protected:
  int _getDepthValue(const char*);
public:
  static void defineDepth(const char*, unsigned int);
  static void registerProgCb(void(*)(uiWidget*, void*, e_uiProgressEvent), void*);

  static bool s_dynamicLoading;

public:
  int unknown;
  int unknown2;
  int unknown3;
  int unknown4;
  int unknown5;
  int unknown6;
  char name[32];
  int x_pos;
  int y_pos;
  int unknown17;
  int unknown18;
  int unknown19;
  int depth;
  int flags;
  uiWidget* parent;
  _WidgetList_s *children;
  int unknown24;
  int unknown25;
  int unknown26;
};

#define uiWidget_setName(widget, newName) {_snprintf(widget->name, sizeof(widget->name) - 1, newName);}
#define uiWidget_setDepth(widget, depth_) {widget->depth = widget->_getDepthValue(depth_);}

class UI2_API uiVisualWidget : public uiWidget {
  UIWIDGET_SETUP(uiVisualWidget, uiWidget, "", 0);
public:
  uiVisualWidget();

public:
  virtual void releaseSprite();
  virtual bool setSprite(const char*,int,int,bool);
  virtual void setAnim(int);
  virtual void setFrame(int);
  virtual int getFrame();
  virtual int getSpriteId();


public:
  virtual bool testBounds(int,int) OVERRIDE;

protected:  
  virtual void _render(int x, int y) OVERRIDE;
  virtual void _update(int x, int y) OVERRIDE;
  virtual bool _inputEvent(e_uiEvent a1, int a2, int a3, int a4, bool a5, bool a6) OVERRIDE;

  
  virtual void _activate() OVERRIDE;
  virtual void _deactivate() OVERRIDE;

  
  virtual void _parseParams(Parser* parser, char* token) OVERRIDE;
public:
  virtual void setAlpha(unsigned char, unsigned int, unsigned int, bool) OVERRIDE;

  //virtual float getAlpha();

protected:
  int spriteid;
  int anim;
  int animframe;
  char spritename[128];
  unsigned char vw_unknown4_1;
  unsigned __int8 vw_unknown4_2;
  char vw_unknown4_3;
  char vw_unknown4_4;
  int vw_unknown5_1;
  int lerp_time;
  int vw_unknown5_3;
  int tile_count_vertical;
  int tile_count_horizontal;
};

class UI2_API uiNonVisualWidget : public uiWidget {
  UIWIDGET_SETUP(uiNonVisualWidget, uiWidget, "", 0);
protected:
  virtual void _render(int,int) OVERRIDE {}
  virtual void _update(int,int) OVERRIDE {}
};

class UI2_API uiDialog : public uiNonVisualWidget {
  UIWIDGET_SETUP(uiDialog, uiNonVisualWidget, "", 0);
public:
  virtual void reset();
  virtual void enter();
  virtual void exit();
  virtual void hide();
  virtual void idle();
  virtual void getState();
  virtual void getLastState();

public:
  void setUserValue(int val) {uservalue = val;}
  int getUserValue() const {return uservalue;}


public:
  int unknown_dialog[3];
  int dialogstate;
  int unknown_dialog2;
  int uservalue;
};

class UI2_API uiProgressBar : public uiVisualWidget {
  UIWIDGET_SETUP(uiProgressBar, uiVisualWidget, "", 0);
public:
  virtual void setValue(int, bool);

  void step();
  void setRange(int,int);
};

class UI2_API uiButton : public uiVisualWidget {
  UIWIDGET_SETUP(uiButton, uiVisualWidget, "", 0);
protected:
  virtual void _parseHotkey(const char*);
  virtual int _getButtonAnim() const;
  virtual void _resetHover(bool);

protected:
  virtual void _parseSingleFlag(const char*) OVERRIDE;
public:
  virtual bool testBounds(int,int) OVERRIDE;
protected:
  virtual void _render(int a1, int a2) OVERRIDE;
  virtual void _update(int a1, int a2) OVERRIDE;
  virtual bool _inputEvent(e_uiEvent a1, int a2, int a3, int a4, bool a5, bool a6) OVERRIDE;

  virtual void _deactivate() OVERRIDE;
  virtual void _loseFocus() OVERRIDE;
public:
  void enable();
  void disable();

public:
  bool b_unknown1;
  bool b_unknown2;
  int b_unknown3;
  int b_unknown4;
  char particlesystem[128];
  char clicksound[128];
  char highlightsound[128];
};
class UI2_API uiSprite : public uiVisualWidget {};

class UI2_API uiParticleSystem : public uiWidget {
public:
  void reset();
  void stop();
};

class UI2_API uiDigitalBanner : public uiWidget {};

class UI2_API uiTextWidget : public uiWidget {
protected:
  virtual void _render(int,int) OVERRIDE;
  virtual void _update(int,int) OVERRIDE;

public:
  virtual void setAlpha(unsigned char, unsigned int, unsigned int, bool) OVERRIDE;

  virtual void setFont(const char*);
  virtual void setJustify(unsigned int);

protected:
  virtual void _print(int, const UTF32_t*);
  virtual void _lerpToTargetAlpha();

public:
  void print(int, const char*, ...);

  const UTF32_t* getText();
};

class UI2_API uiRadioGroup : public uiNonVisualWidget {
  UIWIDGET_SETUP(uiRadioGroup, uiNonVisualWidget, "", 0);
public:

  int getValue() const;
  void setValue(int newValue);
};

class UI2_API uiRadioButton : public uiButton {
  UIWIDGET_SETUP(uiRadioButton, uiButton, "", 0);
public:
  int getValue() const { return value; }
  void setValue(int newValue) { value = newValue; }

public:
  int value;
  bool selected;
};

class UI2_API uiToggleButton : public uiButton {
  UIWIDGET_SETUP(uiToggleButton, uiButton, "", 0);
public:
  virtual bool setSprite2(const char*);
  virtual void setToggle(bool toggle);
  virtual bool getToggle() const;
  virtual void toggle();

protected:
  virtual void _render(int a1, int a2) OVERRIDE;
  virtual void _activate() OVERRIDE;
  virtual void _deactivate() OVERRIDE;
};

class UI2_API uiSliderButton : public uiButton {
public:
  float getValue() const;
  void setValue(float);
};