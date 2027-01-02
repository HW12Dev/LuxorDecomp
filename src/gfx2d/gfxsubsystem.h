#pragma once

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

#include "object.h"
#include "str.h"

#ifdef GFX2D_INTERNAL
#define GFX2D_API __declspec(dllexport)
#else
#define GFX2D_API __declspec(dllimport)
#endif

class gfxRenderer : public Allocator<gfxRenderer, MEMORY_BANK_GRAPHICS> {
public:
  virtual void initialize() = 0;
  virtual void shutdown() = 0;
  virtual void setFullscreen() = 0;
  virtual void displayChanged() = 0;
  virtual void extDisplayChanged() = 0;
  virtual void beginFrame() = 0;
  virtual void endFrame() = 0;
  virtual void unknown8() = 0;
  virtual void createBitmap() = 0;
  virtual void clearFrame() = 0;
  virtual void moveWindow() = 0;
  virtual void registerThread(const char*);
  virtual void unregisterThread(const char*);
  virtual void drawLine(float, float, float, float, float, const unsigned char* color) = 0;
  virtual void drawPoint(int, int, float, const unsigned char*) = 0;
  virtual void suspend(bool);
  virtual void suspendRenderer(bool);
  virtual void getScreen() = 0;
  virtual void isHWRenderer() = 0;
  virtual bool isForced16Bit();
  virtual int getApproxTotalMemory();
  virtual int getApproxCurrentMemory();

public:
};

class Preferences;
class gfxSubsystem;
extern GFX2D_API gfxSubsystem* g_gfx;

extern GFX2D_API unsigned char g_whiteColor[3];

struct gfxPreferences;

struct gfxBitmapFactory;
struct gfxSpriteFactory;
struct gfxFontFactory;
struct gfxPaletteFactory;
struct gfxSplineFactory;
struct gfxParticleSystemFactory;
struct gfxParticleSystemInstanceFactory;
struct gfxSceneGraph2D;

class GFX2D_API gfxSubsystem : public Allocator<gfxSubsystem, MEMORY_BANK_MAIN> {
public:
  virtual bool initialize(Preferences*, HWND);
  virtual void activate();
  virtual void deactivate();
  virtual void setFullscreen(bool);
  virtual bool getFullscreen();
  virtual void setGraphicsDetail(int);
  virtual int getGraphicsDetail();
  virtual void shutdown();

  bool isHardwareAccelerated() const;

  void moveWindow();
  void displayChanged(HWND, int, int, int);
  void suspendRenderer(bool);
  void defineDepthNode(const char*, unsigned int);
  int getMaxDepthNode() const;
  int getSpriteFrameCount(int, int) const;

  int createParticleSystem(const char*);
  void psemit(int depth, int psys, float unknown);

  int update(unsigned int);
  void registerThread(const char*);
  void unregisterThread(const char*);

  void line(int depth, int start_x, int start_y, int end_x, int end_y, float, const unsigned char* const colour);
  void blt(int depth, int sprite, int dest_x, int dest_y, int src_x, int src_y, unsigned char unknown);
  void bltx_f(int depth, int, int sprite, float x, float y, int, int frame, unsigned char* const colour, unsigned char, float opacity_maybe, bool, float, bool);

  int createSprite(const char*);
  int getSpriteHeight(int) const;
  int getSpriteWidth(int) const;

  int createFont(const char*);
  int getFontHeight(int font) const;


  void print(int depth, int font, int unknown2, int unknown3, int xpos, int ypos, int unknown6, unsigned char unknown7, const UTF32_t* text);

  // UTF8 version of UTF32 print, ifdef'd out in windows to do nothing
  void print(int depth, int font, int unknown2, int unknown3, int xpos, int ypos, int unknown6, unsigned char unknown7, const UTF8_t* text);

public:
  gfxPreferences *gfxpreferences;
  gfxRenderer *renderer;
  gfxBitmapFactory *bitmapfactory;
  gfxSpriteFactory *spritefactory;
  gfxFontFactory *fontfactory;
  gfxParticleSystemFactory *psysfactory;
  gfxParticleSystemInstanceFactory *psysinstancefactory;
  gfxPaletteFactory *palettefactory;
  gfxSplineFactory *splinefactory;
  gfxSceneGraph2D *scenegraph2d;
};

class gfxSceneGraph2D : public Allocator<gfxSceneGraph2D, MEMORY_BANK_GRAPHICS> {

public:
  gfxRenderer* renderer;
  gfxSpriteFactory* spritefactory;
  gfxFontFactory* fontfactory;
  gfxParticleSystemInstanceFactory* psysinstancefactory;
};
