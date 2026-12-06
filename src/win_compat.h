#ifndef GBRT_WIN_COMPAT_H
#define GBRT_WIN_COMPAT_H

#ifdef _WIN32
#include <direct.h>
#include <sys/stat.h>

#ifndef mkdir
#define mkdir(path, mode) _mkdir(path)
#endif

/* Khronos headers mark GL entry points __declspec(dllimport) on Windows.
 * We resolve them at runtime through SDL_GL_GetProcAddress instead, so the
 * declarations must be plain (see gles2_loader.c). */
#ifndef GL_APICALL
#define GL_APICALL
#endif

#endif

#endif
