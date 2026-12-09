#pragma once
#include <Windows.h>
#include "offsets.h"

bool fov = false;
static int fov_value = 60;

DWORD WINAPI FOVThread(PVOID base) {
	DWORD gameModule = (DWORD)GetModuleHandle("client.dll");
	DWORD localPlayer = *(DWORD*)(gameModule + hazedumper::signatures::dwLocalPlayer);

	while (true) {
		if (fov) {
			if (localPlayer != NULL) {
				*(int*)(localPlayer + hazedumper::netvars::m_iDefaultFOV) = fov_value;
			}
			else {
				while (localPlayer == NULL) {
					localPlayer = *(DWORD*)(gameModule + hazedumper::signatures::dwLocalPlayer);
				}
			}
		}
	}
}