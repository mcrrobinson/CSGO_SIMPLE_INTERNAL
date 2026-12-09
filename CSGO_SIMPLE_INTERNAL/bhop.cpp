#pragma once
#include "bhop.h"

DWORD WINAPI Bhop::BhopThread(LPVOID base) {
	while (true) {
		if (bhop) {
			if (localPlayer == NULL) {
				while (localPlayer == NULL) {
					localPlayer = *(DWORD*)(gameModule + hazedumper::signatures::dwLocalPlayer);
				}
			}
			else {
				DWORD flag = *(BYTE*)(localPlayer + hazedumper::netvars::m_fFlags);
				if (GetAsyncKeyState(VK_SPACE) && flag) {
					*(DWORD*)(gameModule + hazedumper::signatures::dwForceJump) = 6;
				}
			}
		}
	}
}