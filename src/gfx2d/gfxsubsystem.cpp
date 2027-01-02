#define GFX2D_INTERNAL
#include "gfxsubsystem.h"

gfxSubsystem* g_gfx;

unsigned char g_whiteColor[3] = {0xff,0xff,0xff};

void gfxRenderer::registerThread(const char *) {}

void gfxRenderer::unregisterThread(const char *) {}

void gfxRenderer::suspend(bool) {}

void gfxRenderer::suspendRenderer(bool) {}

bool gfxRenderer::isForced16Bit()
{
  return false;
}

int gfxRenderer::getApproxTotalMemory()
{
  return 0;
}

int gfxRenderer::getApproxCurrentMemory()
{
  return 0;
}

bool gfxSubsystem::isHardwareAccelerated() const
{
  return false;
}

void gfxSubsystem::defineDepthNode(const char *, unsigned int) {}

int gfxSubsystem::getMaxDepthNode() const { return 0; }

int gfxSubsystem::getSpriteFrameCount(int, int) const
{
  return 0;
}

int gfxSubsystem::createParticleSystem(const char *)
{
  return 0;
}

void gfxSubsystem::psemit(int depth, int psys, float unknown) {}

int gfxSubsystem::update(unsigned int)
{
  return 0;
}

void gfxSubsystem::registerThread(const char *) {}

void gfxSubsystem::unregisterThread(const char *) {}

void gfxSubsystem::line(int depth, int start_x, int start_y, int end_x, int end_y, float, const unsigned char* const colour) {}

void gfxSubsystem::blt(int depth, int sprite, int dest_x, int dest_y, int src_x, int src_y, unsigned char unknown) {}
void gfxSubsystem::bltx_f(int depth, int, int sprite, float x, float y, int, int frame, unsigned char* const colour, unsigned char alpha, float opacity_maybe, bool, float, bool){}

int gfxSubsystem::createSprite(const char *)
{
  return 0;
}

int gfxSubsystem::getSpriteHeight(int) const
{
  return 0;
}

int gfxSubsystem::getSpriteWidth(int) const
{
  return 0;
}

int gfxSubsystem::createFont(const char *) { return 0; }

int gfxSubsystem::getFontHeight(int font) const { return 0; }

void gfxSubsystem::print(int depth, int font, int unknown2, int unknown3, int xpos, int ypos, int unknown6, unsigned char unknown7, const UTF32_t *text) {}

void gfxSubsystem::print(int depth, int font, int unknown2, int unknown3, int xpos, int ypos, int unknown6, unsigned char unknown7, const UTF8_t *text) {}

void gfxSubsystem::moveWindow() {}

void gfxSubsystem::displayChanged(HWND, int, int, int) {}

void gfxSubsystem::suspendRenderer(bool) {}
