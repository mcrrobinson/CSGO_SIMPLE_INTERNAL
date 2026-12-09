#pragma once
#ifndef CHAMS_H
#define CHAMS_H

#include <Windows.h>
#include "offsets.h"

#endif
class Chams
{
    DWORD gameModule;
    DWORD localPlayer;
    bool chams = false;

public:
    static DWORD WINAPI StaticChamsThread(LPVOID base)
    {
        Chams* This = (Chams*)base;
        return This->ChamsThread();
    }
    DWORD ChamsThread(void)
    {
        gameModule = (DWORD)GetModuleHandle("client.dll");
        localPlayer = *(DWORD*)(gameModule + hazedumper::signatures::dwLocalPlayer);

        while (true) {
            if (chams) {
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
};