#pragma once

#ifndef PLATFORM_API
#ifdef PLATFORM_INTERNAL
#define PLATFORM_API __declspec(dllexport)
#else
#define PLATFORM_API __declspec(dllimport)
#endif
#endif

struct CommandLineCommand {
char name[32];
int unknown1;
int unknown2;
char pad[12];
};
class PLATFORM_API CommandLine {
public:
  CommandLine();

  void addCommand(const char*, int, int);

  void init(int argc, char** argv);

  bool cmdExists(const char*);

private:
  char** argv;
  int argc;
  CommandLineCommand* commands;
  int commandCount;
};