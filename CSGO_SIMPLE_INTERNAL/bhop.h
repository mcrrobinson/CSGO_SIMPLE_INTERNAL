#pragma once
#ifndef BHOP_H
#define BHOP_H

#include <Windows.h>
#include "offsets.h"

#endif
class Bhop
{
public:
    DWORD gameModule = NULL;
    DWORD localPlayer = NULL;
    bool bhop = false;

    // Need a static mathic to use start thread fucntion to pass a pointer of the 
    // instance as LP param argument to CreateThread();
    static DWORD WINAPI StaticBhopThread(LPVOID base){
        Bhop* This = (Bhop*)base;
        return This->BhopThread(base);
    }
    DWORD BhopThread(LPVOID base){
        this->gameModule = (DWORD)GetModuleHandle("client.dll");
        this->localPlayer = *(DWORD*)(this->gameModule + hazedumper::signatures::dwLocalPlayer);

        while (true) {
            if (this->bhop) {
                if (this->localPlayer == NULL) {
                    while (this->localPlayer == NULL) {
                        this->localPlayer = *(DWORD*)(this->gameModule + hazedumper::signatures::dwLocalPlayer);
                    }
                }
                else {
                    DWORD flag = *(BYTE*)(this->localPlayer + hazedumper::netvars::m_fFlags);
                    if (GetAsyncKeyState(VK_SPACE) && flag) {
                        *(DWORD*)(this->gameModule + hazedumper::signatures::dwForceJump) = 6;
                    }
                }
            }
        }

        // This will likely break the DLL as it's calling an exit thread inside of the thread?
        FreeLibraryAndExitThread(static_cast<HMODULE>(base), 1);
    }
};