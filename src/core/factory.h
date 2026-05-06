#pragma once

#ifndef PLATFORM_API
#ifdef PLATFORM_INTERNAL
#define PLATFORM_API __declspec(dllexport)
#else
#define PLATFORM_API __declspec(dllimport)
#endif
#endif

template<typename T, int memorybank>
class Factory {
public:
  Factory(const char* name) {};
};