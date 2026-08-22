#pragma once

#include <glad/glad.h>
#include <windows.h>

#define ASSERT(x) if (!(x)) { if (IsDebuggerPresent()) __debugbreak(); }
#define GlCall(x) GLClearError();\
  x;\
  ASSERT(gllogcall(#x , __FILE__ , __LINE__))

void GLClearError();
bool gllogcall(const char* function, const char* file, int line);