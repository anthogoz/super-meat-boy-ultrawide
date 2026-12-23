#include <windows.h>
void Mod_Init(HMODULE);
static HRESULT(WINAPI*real)(HINSTANCE,DWORD,REFIID,void**,IUnknown*);
HRESULT WINAPI Proxy_DirectInput8Create(HINSTANCE h,DWORD v,REFIID i,void**o,IUnknown*u){HRESULT r;
 if(!real){WCHAR p[MAX_PATH+16];UINT n=GetSystemDirectoryW(p,MAX_PATH);HMODULE m;if(!n||n>=MAX_PATH)return E_FAIL;lstrcatW(p,L"\\dinput8.dll");m=LoadLibraryW(p);if(!m)return E_FAIL;real=(void*)GetProcAddress(m,"DirectInput8Create");if(!real)return E_FAIL;}
 r=real(h,v,i,o,u);
 return r;}
BOOL WINAPI DllMain(HINSTANCE h,DWORD r,void*x){if(r==DLL_PROCESS_ATTACH){DisableThreadLibraryCalls(h);
 Mod_Init(h);}return TRUE;}
