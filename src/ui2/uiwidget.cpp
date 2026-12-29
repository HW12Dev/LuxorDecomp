#define UI2_INTERNAL
#include "uiwidget.h"

#include "logger.h"

bool uiWidget::s_dynamicLoading;

// FUNCTION: UI2 0x1000E100
void uiWidget::setWidgetStates(bool visible, bool active, bool inputFocus, bool a4)
{
  setVisible(visible, a4);
  setActive(active, a4);
  setInputFocus(inputFocus, a4);
}

uiWidget *uiWidget::getWidget(const char *, int)
{
  return nullptr;
}

void uiWidget::assignCallbacks(_WidgetMap_s *, void *) {}

// FUNCTION: UI2 0x1000E080
void uiWidget::addChild(uiWidget* newChild, bool a2)
{
  _WidgetList_s* entry = MEMORYMGR_NEW(MEMORY_BANK_UI, _WidgetList_s, "uiwidget.cpp", 355);

  if(entry)
  {
    newChild->parent = this;
    entry->obj = newChild;
    entry->next = this->children;
    this->children = entry;

    if(a2)
      newChild->setWidgetStates(WIDGET_HAS_FLAG(this, WF_VISIBLE), WIDGET_HAS_FLAG(this, WF_ACTIVE), WIDGET_HAS_FLAG(this, WF_INPUT_FOCUS), true);
  } else
  {
    udLogger::log(LOGGER_ERROR, "%s::addChild(%s): Out of Memory\n", this->name, newChild->name);
  }
}

void uiWidget::detachFromParent() {}

int uiWidget::s_getDepthValue(const char *depth) { return 0; }

int uiWidget::_getDepthValue(const char *)
{
  return 0;
}

void uiWidget::defineDepth(const char *, unsigned int) {}

void uiWidget::registerProgCb(void (*)(uiWidget *, void *, e_uiProgressEvent), void *)
{
}

void uiProgressBar::setValue(int, bool) {}

void uiProgressBar::step() {}

void uiProgressBar::setRange(int, int) {}

// FUNCTION: UI2 0x1000DB80
uiWidget::uiWidget()
{
  depth = 0;
  flags = 0;
  parent = nullptr;
  children = nullptr;
}

void uiWidget::applyScriptlet(const char *) {}

bool uiWidget::_parseBoolean(Parser*) {return false;}
void uiWidget::_parseParams(Parser*, char*) {}
void uiWidget::_parseFlags(Parser*) {}
void uiWidget::_parseSingleFlag(const char*) {}
void uiWidget::update(int,int) {}
void uiWidget::render(int,int) {}
bool uiWidget::inputEvent(e_uiEvent,int,int,int,bool,bool) {return false;}
void uiWidget::initialize() {}

const char* uiWidget::getType()
{
  return "uiWidget";
}

// FUNCTION: UI2 0x1000DC40
bool uiWidget::isType(const char* type)
{
  return stricmp(type, "uiWidget") == 0;
}

void uiWidget::destroy(bool) {}
bool uiWidget::testBounds(int,int) {return false;}

// FUNCTION: UI2 0x1000E140
void uiWidget::setVisible(bool visible, bool applyToChildren)
{
  if(visible)
  {
    if(!WIDGET_HAS_FLAG(this, WF_VISIBLE))
    {
      _showWidget();
      WIDGET_SET_FLAG(this, WF_VISIBLE);
    }
  }
  else if (WIDGET_HAS_FLAG(this, WF_VISIBLE))
  {
    _hideWidget();
    WIDGET_UNSET_FLAG(this, WF_VISIBLE);
  }
  if(applyToChildren)
  {
    for (_WidgetList_s* child = children; child; child = child->next)
    {
      if(!child->obj->getOverrideVisible() && !child->obj->isType("uiDialog"))
        child->obj->setVisible(visible, true);
    }
  }
}

void uiWidget::setInputFocus(bool,bool) {}
bool uiWidget::setActive() const
{
  return false;
}
void uiWidget::setActive(bool,bool) {}
void uiWidget::overrideVisible(bool) {}
void uiWidget::overrideInputFocus(bool) {}
void uiWidget::overrideActive(bool) {}
bool uiWidget::getVisible() const {return false;}
bool uiWidget::getInputFocus() const {return false;}
bool uiWidget::getOverrideVisible() const {return false;}
bool uiWidget::getOverrideInputFocus() const {return false;}
bool uiWidget::getOverrideActive() const {return false;}
int uiWidget::getWidth() const {return 0;}
int uiWidget::getHeight() const {return 0;}
void uiWidget::setWidth(int) {}
void uiWidget::setHeight(int) {}
_uiTrace_s* uiWidget::trace(int,int,int,const char*) {return nullptr;}
snd3dHandle* uiWidget::_playWithPan(const char*, unsigned int, float, int) {return nullptr;}
void uiWidget::_initialize() {}
bool uiWidget::_inputEvent(e_uiEvent, int, int, int, bool, bool) {return false;}
_uiTrace_s* uiWidget::_trace(int,int,int,const char*) {return nullptr;}
void uiWidget::_showWidget() {}
void uiWidget::_hideWidget() {}
void uiWidget::_activate() {}
void uiWidget::_deactivate() {}
void uiWidget::_gainFocus() {}
void uiWidget::_loseFocus() {}
void uiWidget::setAlpha(unsigned char, unsigned int, unsigned int, bool) {}

// FUNCTION: UI2 0x1000D470
uiVisualWidget::uiVisualWidget()
{
}

void uiVisualWidget::releaseSprite() {}

bool uiVisualWidget::setSprite(const char *, int, int, bool) {return false;}

void uiVisualWidget::setAnim(int) {}

void uiVisualWidget::setFrame(int) {}

int uiVisualWidget::getFrame()
{
  return 0;
}

int uiVisualWidget::getSpriteId()
{
  return 0;
}

bool uiVisualWidget::testBounds(int,int) { return false; };

void uiVisualWidget::_render(int x, int y) {}

void uiVisualWidget::_update(int x, int y) {}

bool uiVisualWidget::_inputEvent(e_uiEvent, int, int, int, bool, bool) { return false; };

void uiVisualWidget::_activate() {};
void uiVisualWidget::_deactivate() {};

void uiVisualWidget::_parseParams(Parser *, char *) {}

void uiVisualWidget::setAlpha(unsigned char, unsigned int, unsigned int, bool) {}

float uiSliderButton::getValue() const { return 0.0f; }

void uiSliderButton::setValue(float) {}

void uiTextWidget::_render(int, int) {}

void uiTextWidget::_update(int, int) {}

void uiTextWidget::setFont(const char *) {}

void uiTextWidget::setJustify(unsigned int) {}

void uiTextWidget::_print(int, const UTF32_t *) {}

void uiTextWidget::_lerpToTargetAlpha() {}

void uiTextWidget::print(int, const char *, ...) {}

const UTF32_t *uiTextWidget::getText() { return nullptr; }

void uiButton::_parseHotkey(const char *) {}

int uiButton::_getButtonAnim() const { return 0; }

void uiButton::_resetHover(bool) {}

void uiButton::_parseSingleFlag(const char *) {}

bool uiButton::testBounds(int, int) { return false; }

void uiButton::_render(int a1, int a2) {}

void uiButton::_update(int a1, int a2) {}

bool uiButton::_inputEvent(e_uiEvent a1, int a2, int a3, int a4, bool a5, bool a6) { return false; }

void uiButton::_deactivate() {}

void uiButton::_loseFocus() {}

// FUNCTION: UI2 0x10003990
void uiButton::enable()
{
  WIDGET_SET_FLAG(this, WF_INPUT_FOCUS);
}

// FUNCTION: UI2 0x10004990
void uiButton::disable()
{
  WIDGET_UNSET_FLAG(this, WF_INPUT_FOCUS);
  _loseFocus();
  //if(g_ui->getInputFocusWidget() == this)
  //  g_ui->popInputFocusWidget();
}

void uiRadioGroup::setValue(int) {}

int uiRadioGroup::getValue() const { return 0; }

void uiParticleSystem::reset() {}

void uiParticleSystem::stop() {}
