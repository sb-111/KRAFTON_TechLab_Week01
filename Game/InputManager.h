#pragma once
#include "pch.h"

class InputManager
{
private:
    static InputManager* Instance;
    bool KeyStates[256];
    bool PrevKeyStates[256];

    InputManager()
    {
        memset(KeyStates, 0, sizeof(KeyStates));
        memset(PrevKeyStates, 0, sizeof(PrevKeyStates));
    }

public:
    static InputManager* GetInstance()
    {
        if (!Instance)
            Instance = new InputManager();
        return Instance;
    }

    void Update()
    {
        memcpy(PrevKeyStates, KeyStates, sizeof(KeyStates));
    }

    bool IsKeyPressed(int key) const { return KeyStates[key]; }
    bool IsKeyJustPressed(int key) const { return KeyStates[key] && !PrevKeyStates[key]; }
    bool IsKeyJustReleased(int key) const { return !KeyStates[key] && PrevKeyStates[key]; }
    void SetKeyState(int key, bool pressed) { KeyStates[key] = pressed; }
};