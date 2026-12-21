#pragma once

// NOTE(Constantine):
// This file is written by DeepSeek.
// AGI is here, ladies and gentlemen: https://www.reddit.com/r/DeepSeek/comments/1yle1jn/agi_is_here_ladies_and_gentlemen/
// https://chat.deepseek.com/share/mdw2viyaab3n9o58nc

#ifdef _WIN32
// ===========================================================================
// Minimal Win32 declarations (replaces the use of <windows.h> in redgpu_32.c)
// ===========================================================================

// --- Basic types ---
typedef void *          HANDLE;
typedef void *          HWND;
typedef void *          HINSTANCE;
typedef void *          HMODULE;
typedef void *          LPVOID;
typedef const void *    LPCVOID;
typedef char *          LPSTR;
typedef const char *    LPCSTR;
typedef unsigned short  WCHAR;
typedef const WCHAR *   LPCWSTR;
typedef unsigned long   DWORD;
typedef int             BOOL;
typedef unsigned int    UINT;
typedef long            LONG;
typedef unsigned short  WORD;
typedef unsigned char   BYTE;
typedef uintptr_t       WPARAM;
typedef intptr_t        LPARAM;

typedef struct tagPOINT {
  LONG x;
  LONG y;
} POINT;

// --- Handles / sentinel values ---
#define INVALID_HANDLE_VALUE ((HANDLE)(long long)-1)

// --- BOOL values ---
#define FALSE 0
#define TRUE  1

// --- Standard handles ---
#define STD_OUTPUT_HANDLE ((DWORD)-11)
#define STD_ERROR_HANDLE  ((DWORD)-12)

// --- Window styles ---
#define WS_POPUP     0x80000000L
#define WS_MAXIMIZE  0x01000000L
#define WS_VISIBLE   0x10000000L

// --- CW_USEDEFAULT ---
#define CW_USEDEFAULT ((int)0x80000000)

// --- Messages ---
#define WM_QUIT       0x0012
#define WM_CLOSE      0x0010
#define WM_DESTROY    0x0002
#define WM_SYSCOMMAND 0x0112

// --- PeekMessage flags ---
#define PM_REMOVE 0x0001

// --- File access / sharing / creation ---
#define FILE_READ_DATA   0x00000001
#define FILE_SHARE_READ  0x00000001
#define FILE_SHARE_WRITE 0x00000002
#define OPEN_EXISTING    3
#define FILE_ATTRIBUTE_NORMAL 0x00000080

// --- File mapping protection / access ---
#define PAGE_READONLY 0x02
#define FILE_MAP_READ 0x0004

// --- WNDCLASSEXA ---
typedef struct tagWNDCLASSEXA {
  UINT      cbSize;
  UINT      style;
  void *    lpfnWndProc;      // WNDPROC
  int       cbClsExtra;
  int       cbWndExtra;
  HINSTANCE hInstance;
  void *    hIcon;
  void *    hCursor;
  void *    hbrBackground;
  LPCSTR    lpszMenuName;
  LPCSTR    lpszClassName;
  void *    hIconSm;
} WNDCLASSEXA;

// --- MSG ---
typedef struct tagMSG {
  HWND   hwnd;
  UINT   message;
  WPARAM wParam;
  LPARAM lParam;
  DWORD  time;
  POINT  pt;
  DWORD  lPrivate;
} MSG;

// --- Function pointer type for WNDPROC ---
typedef long long (*WNDPROC)(HWND, UINT, UINT, LONG);

// --- Win32 function prototypes ---
// Kernel32
HMODULE __stdcall GetModuleHandleA(LPCSTR lpModuleName);
HANDLE  __stdcall GetStdHandle(DWORD nStdHandle);
BOOL    __stdcall WriteConsoleA(HANDLE hConsoleOutput, LPCVOID lpBuffer, DWORD nNumberOfCharsToWrite, DWORD *lpNumberOfCharsWritten, LPVOID lpReserved);
HANDLE  __stdcall CreateFileW(LPCWSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode, LPVOID lpSecurityAttributes, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplateFile);
HANDLE  __stdcall CreateFileMappingA(HANDLE hFile, LPVOID lpFileMappingAttributes, DWORD flProtect, DWORD dwMaximumSizeHigh, DWORD dwMaximumSizeLow, LPCSTR lpName);
LPVOID  __stdcall MapViewOfFile(HANDLE hFileMappingObject, DWORD dwDesiredAccess, DWORD dwFileOffsetHigh, DWORD dwFileOffsetLow, size_t dwNumberOfBytesToMap);
BOOL    __stdcall UnmapViewOfFile(LPCVOID lpBaseAddress);
BOOL    __stdcall CloseHandle(HANDLE hObject);
void    __stdcall OutputDebugStringA(LPCSTR lpOutputString);

// User32
typedef long long (__stdcall *WNDPROC)(HWND, UINT, UINT, LONG);
long long __stdcall DefWindowProcA(HWND hWnd, UINT Msg, UINT wParam, LONG lParam);
WORD    __stdcall RegisterClassExA(const WNDCLASSEXA *lpwcx);
HWND    __stdcall CreateWindowExA(DWORD dwExStyle, LPCSTR lpClassName, LPCSTR lpWindowName, DWORD dwStyle, int X, int Y, int nWidth, int nHeight, HWND hWndParent, void *hMenu, HINSTANCE hInstance, LPVOID lpParam);
BOOL    __stdcall DestroyWindow(HWND hWnd);
BOOL    __stdcall PeekMessageA(MSG *lpMsg, HWND hWnd, UINT wMsgFilterMin, UINT wMsgFilterMax, UINT wRemoveMsg);
BOOL    __stdcall TranslateMessage(const MSG *lpMsg);
long long __stdcall DispatchMessageA(const MSG *lpMsg);

#endif // _WIN32