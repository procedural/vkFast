#pragma once

#include "../../vkfast.h"

#include <stdio.h>  // For printf
#include <math.h>   // For sin, cos
#include <time.h>   // For time
#include <stdlib.h> // For rand
#include <string.h> // For memcpy
#include <limits.h> // For INT_MAX

#define FF __FILE__
#define LL __LINE__

typedef struct ReiiRgba8 {
  unsigned char r, g, b, a;
} ReiiRgba8;

typedef struct ReiiVec4 {
  union {
    struct { float x, y, z, w; };
    struct { float r, g, b, a; };
  };
} ReiiVec4;

static void RandomInit() {
  srand((unsigned)time(NULL));
}

static float RandomRange(float min, float max) {
  float n = rand() / (float)RAND_MAX;
  return min + n * (max - min);
}

static void vec3Mulf(float * out, const float * v, float f) {
  out[0] = v[0] * f;
  out[1] = v[1] * f;
  out[2] = v[2] * f;
}

static void vec3Add(float * out, const float * v1, const float * v2) {
  out[0] = v1[0] + v2[0];
  out[1] = v1[1] + v2[1];
  out[2] = v1[2] + v2[2];
}

static void vec3Cross(float * out, const float * v1, const float * v2) {
  float v1x = v1[0];
  float v1y = v1[1];
  float v1z = v1[2];

  float v2x = v2[0];
  float v2y = v2[1];
  float v2z = v2[2];

  out[0] = (v1y * v2z) - (v2y * v1z);
  out[1] = (v1z * v2x) - (v2z * v1x);
  out[2] = (v1x * v2y) - (v2x * v1y);
}

static void quatFromAxisAngle(float * out, const float * axis, float angle_rad) {
  float s = (float)sin(angle_rad / 2.f);
  float c = (float)cos(angle_rad / 2.f);

  out[0] = axis[0] * s;
  out[1] = axis[1] * s;
  out[2] = axis[2] * s;
  out[3] = c;
}

static void quatMul(float * out, const float * q1, const float * q2) {
  float q1x = q1[0];
  float q1y = q1[1];
  float q1z = q1[2];
  float q1w = q1[3];

  float q2x = q2[0];
  float q2y = q2[1];
  float q2z = q2[2];
  float q2w = q2[3];

  out[0] = q1x * q2w + q2x * q1w + (q1y * q2z - q2y * q1z);
  out[1] = q1y * q2w + q2y * q1w + (q1z * q2x - q2z * q1x);
  out[2] = q1z * q2w + q2z * q1w + (q1x * q2y - q2x * q1y);
  out[3] = q1w * q2w - (q1x * q2x + q1y * q2y + q1z * q2z);
}

static void quatRotateVec3(float * out, const float * v, const float * q) {
  float v4[4] = { v[0],  v[1],  v[2], 0};
  float nq[4] = {-q[0], -q[1], -q[2], q[3]};

  float t1[4];
  quatMul(t1, q, v4);
  float t2[4];
  quatMul(t2, t1, nq);
  
  out[0] = t2[0];
  out[1] = t2[1];
  out[2] = t2[2];
}

static void quatRotateVec3Fast(float * out, const float * v, const float * q) {
  // (cross(q.xyz, cross(q.xyz, v) + (v * q.w)) * 2.f) + v
  float vc[3] = {v[0], v[1], v[2]};
  vec3Cross(out, q, vc);
  float t1[3];
  vec3Mulf(t1, vc, q[3]);
  vec3Add(out, out, t1);
  vec3Cross(out, q, out);
  vec3Mulf(out, out, 2.f);
  vec3Add(out, out, vc);
}

#ifdef VKFAST_EXAMPLES_COMMON_INCLUDE_GLM // https://github.com/g-truc/glm/releases/tag/0.9.9.6
  #define GLM_FORCE_SWIZZLE
  #include "glm-0.9.9.6/glm/glm.hpp"
#endif

#ifdef VKFAST_EXAMPLES_COMMON_INCLUDE_GLFW3
  #if defined(_WIN32)
    #define GLFW_INCLUDE_NONE
    #define GLFW_NATIVE_INCLUDE_NONE
    #define GLFW_EXPOSE_NATIVE_WIN32
    #define HWND void *
    #include "../Common/glfw-3.4.bin.WIN64/include/GLFW/glfw3.h"       // https://github.com/glfw/glfw/releases/download/3.4/glfw-3.4.bin.WIN64.zip
    #include "../Common/glfw-3.4.bin.WIN64/include/GLFW/glfw3native.h" // https://github.com/glfw/glfw/releases/download/3.4/glfw-3.4.bin.WIN64.zip
    #undef HWND
    #ifdef APIENTRY
    #undef APIENTRY
    #endif
    #ifndef VKFAST_EXAMPLES_COMMON_DO_NOT_LINK_GLFW3
      #if defined(__C2C__) // https://github.com/r-lyeh/c2
        #pragma comment(lib, "../../Common/glfw-3.4.bin.WIN64/lib-vc2019/glfw3.dll")
      #else
        #pragma comment(lib, "../../Common/glfw-3.4.bin.WIN64/lib-vc2019/glfw3_mt.lib") // NOTE(Constantine): Path relative to example's vs2019/ folder.
        #pragma comment(lib, "User32.lib")
        #pragma comment(lib, "Shell32.lib")
        #pragma comment(lib, "Gdi32.lib")
      #endif
    #endif
  #elif defined(__linux__) && !defined(__ANDROID__)
    // brew install glfw
    #define GLFW_INCLUDE_NONE
    #define GLFW_EXPOSE_NATIVE_X11
    #include "/home/linuxbrew/.linuxbrew/Cellar/glfw/3.5.1/include/GLFW/glfw3.h"       // NOTE(Constantine): GLFW 3.5.1 as of Sep 12, 2026
    #include "/home/linuxbrew/.linuxbrew/Cellar/glfw/3.5.1/include/GLFW/glfw3native.h" // NOTE(Constantine): GLFW 3.5.1 as of Sep 12, 2026
  #else
    #error
  #endif
#endif

#ifdef VKFAST_EXAMPLES_COMMON_INCLUDE_PROFILE
  #include "../../extra/Modified profile/profile.h"
#else
  #define profileBegin(x)
  #define profileEnd(x)
  #define profileInsertBegin(x, y, z, w)
  #define profileInsertEnd(x, y, z, w)
#endif

#if !defined(VKFAST_EXAMPLES_COMMON_INCLUDE_GLM) // NOTE(Constantine)(Sep 20, 2026): GLM defines its own countof().
#define countof(x) (sizeof(x) / sizeof((x)[0]))
#endif

#ifdef __cplusplus
  #define VKFAST_EXAMPLES_COMMON_EXTERN_C extern "C"
#else
  #define VKFAST_EXAMPLES_COMMON_EXTERN_C
#endif

#if defined(_MSC_VER) && defined(_DEBUG)
  #define _CRTDBG_MAP_ALLOC
  //#include <crtdbg.h> // For _CrtSetDbgFlag
    #ifdef __cplusplus
    extern "C" {
    #endif
      __declspec(dllimport) int __cdecl _CrtSetDbgFlag(int _NewFlag);
    #ifdef __cplusplus
    }
    #endif
  #define _CRTDBG_ALLOC_MEM_DF  0x01 // Turn on debug allocation
  #define _CRTDBG_LEAK_CHECK_DF 0x20 // Leak check at program exit
#endif

#if defined(_WIN32)
  #pragma comment(lib, "shcore") // For SetProcessDpiAwareness
  //#include <shellscalingapi.h> // For SetProcessDpiAwareness
  #if defined(__MINGW32__)
    VKFAST_EXAMPLES_COMMON_EXTERN_C int SetProcessDPIAware();
  #elif defined(_WIN32)
    VKFAST_EXAMPLES_COMMON_EXTERN_C long SetProcessDpiAwareness(int value);
  #endif
  #define PROCESS_PER_MONITOR_DPI_AWARE 2
#endif

#if defined(__C2C__) // https://github.com/r-lyeh/c2
  #pragma comment(lib, "User32")
#endif
