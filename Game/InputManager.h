#pragma once
#include "pch.h"

class UInputManager
{
private:
    bool KeyStates[256];
    bool PrevKeyStates[256];

    UInputManager()
    {
        memset(KeyStates, 0, sizeof(KeyStates));
        memset(PrevKeyStates, 0, sizeof(PrevKeyStates));
    }

public:
    static UInputManager& Instance() {
        static UInputManager inst;
        return inst;
    }

    //void Update()
    //{
    //    memcpy(PrevKeyStates, KeyStates, sizeof(KeyStates));
    //}

    // 키가 눌려있음
    bool IsKeyPressed(int key) const { return KeyStates[key]; }

    // 키가 눌림
    bool IsKeyJustPressed(int key) const { return KeyStates[key] && !PrevKeyStates[key]; }

    // 키가 떼짐
    bool IsKeyJustReleased(int key) const { return !KeyStates[key] && PrevKeyStates[key]; }

    void SetKeyState(int key, bool pressed) { KeyStates[key] = pressed; }
};