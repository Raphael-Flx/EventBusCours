#pragma once
// Remplace le crtdbg.h de MinGW : _DEBUG compile comme sous MSVC, sans detection de fuites
#include <cstddef>
#include <new>

#define _NORMAL_BLOCK 1

struct _CrtMemState
{
	int unused;
};

#define _CrtMemCheckpoint(s) ((void)0)
#define _CrtMemDifference(s1, s2, s3) ((int)0)
#define _CrtMemDumpStatistics(s) ((void)0)
#define _CrtDumpMemoryLeaks() ((int)0)
#define _CrtSetDbgFlag(f) ((int)0)
#define _CrtSetBreakAlloc(a) ((long)0)
#define _CrtCheckMemory() ((int)1)

inline void* operator new(std::size_t size, int, const char*, int) { return ::operator new(size); }
inline void* operator new[](std::size_t size, int, const char*, int) { return ::operator new[](size); }
inline void operator delete(void* p, int, const char*, int) noexcept { ::operator delete(p); }
inline void operator delete[](void* p, int, const char*, int) noexcept { ::operator delete[](p); }
