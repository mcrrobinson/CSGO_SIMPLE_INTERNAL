#pragma once
#ifndef FOV_H
#define FOV_H

#include <Windows.h>
#include "offsets.h"

#endif
class Fov
{
public:
	DWORD gameModule;
	DWORD localPlayer;
	bool fov = false;
	int fov_value = 90;

	// Need a static mathic to use start thread fucntion to pass a pointer of the 
	// instance as LP param argument to CreateThread();
    static DWORD WINAPI StaticFovThread(LPVOID base)
    {
        Fov* This = (Fov*)base;
		return This->FovThread(base);
    }
    DWORD FovThread(LPVOID base)
    {
		this->gameModule = (DWORD)GetModuleHandle("client.dll");
		this->localPlayer = *(DWORD*)(gameModule + hazedumper::signatures::dwLocalPlayer);

		while (true) {
			if (this->fov) {
				if (this->localPlayer != NULL) {
					*(int*)(this->localPlayer + hazedumper::netvars::m_iDefaultFOV) = this->fov_value;
				}
				else {
					while (this->localPlayer == NULL) {
						this->localPlayer = *(DWORD*)(this->gameModule + hazedumper::signatures::dwLocalPlayer);
					}
				}
			}
		}
		// This will likely break the DLL as it's calling an exit thread inside of the thread?
		FreeLibraryAndExitThread(static_cast<HMODULE>(base), 1);
    }
};

// Need to write exit thread helper function.