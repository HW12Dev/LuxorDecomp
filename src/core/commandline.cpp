#define PLATFORM_INTERNAL
#include "commandline.h"

CommandLine::CommandLine() {}

// FUNCTION: CORE 0x10001320
void CommandLine::addCommand(const char *, int, int)
{
}

// FUNCTION: CORE 0x10001300
void CommandLine::init(int argc, char** argv)
{
}

// FUNCTION: CORE 0x100013C0
bool CommandLine::cmdExists(const char *)
{
  return false;
}
