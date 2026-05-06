#pragma once


#ifndef PLATFORM_API
#ifdef PLATFORM_INTERNAL
#define PLATFORM_API __declspec(dllexport)
#else
#define PLATFORM_API __declspec(dllimport)
#endif
#endif

PLATFORM_API void mt_srand(unsigned int seed);
PLATFORM_API unsigned int mt_rand();