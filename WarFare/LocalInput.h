#pragma once

#include <DInput.h>
#include "My_3DStruct.h"

const int DK_NONE = 0;
const int DK_RELEASE = 1;
const int DK_PRESS = 2;
const int DK_REPEAT = 4;
const int NUMDIKEYS = 256;

const int MOUSE_LBCLICK   = 0x1;
const int MOUSE_LBCLICKED = 0x2;
const int MOUSE_LBDOWN    = 0x4;
const int MOUSE_MBCLICK   = 0x8;
const int MOUSE_MBCLICKED = 0x10;
const int MOUSE_MBDOWN    = 0x20;
const int MOUSE_RBCLICK   = 0x40;
const int MOUSE_RBCLICKED = 0x80;
const int MOUSE_RBDOWN    = 0x100;
const int MOUSE_LBDBLCLK  = 0x200;
const int MOUSE_MBDBLCLK  = 0x400;
const int MOUSE_RBDBLCLK  = 0x800;

class CLocalInput
{
private:
    void AcquireKeyboard();
    void UnacquireKeyboard();

protected:
    LPDIRECTINPUT8          m_lpDI;
    LPDIRECTINPUTDEVICE8    m_lpDIDKeyboard;

    HWND m_hWnd;

    int m_nMouseFlag, m_nMouseFlagOld;
    uint32_t m_dwTickLBDown;
    uint32_t m_dwTickRBDown;

    POINT   m_ptCurMouse;
    POINT   m_ptOldMouse;

    RECT    m_rcLBDrag;
    RECT    m_rcMBDrag;
    RECT    m_rcRBDrag;

    RECT m_rcMLimit;
    uint8_t m_byCurKeys[NUMDIKEYS];
    uint8_t m_byOldKeys[NUMDIKEYS];
    bool m_bKeyPresses[NUMDIKEYS];
    bool m_bKeyPresseds[NUMDIKEYS];
    bool m_bNoKeyDown;

    uint32_t m_dwTickKeyPress[NUMDIKEYS];
    
public:
    void KeyboardClearInput(int iIndex = -1)
    {
        if(-1 == iIndex)
        {
            memset(m_byOldKeys, 0, sizeof(m_byOldKeys));
            memset(m_byCurKeys, 0, sizeof(m_byCurKeys));
            memset(m_bKeyPresses, 0, sizeof(m_bKeyPresses));
            memset(m_bKeyPresseds, 0, sizeof(m_bKeyPresseds));
        }
        else if(iIndex >= 0 && iIndex < NUMDIKEYS)
        {
            m_byCurKeys[iIndex] = m_byOldKeys[iIndex] = m_bKeyPresses[iIndex] = m_bKeyPresseds[iIndex] = 0;
        }
    }
    bool IsNoKeyDown() { return m_bNoKeyDown; }
    bool IsKeyDown(int iIndex) { if(iIndex < 0 || iIndex >= NUMDIKEYS) return false; return m_byCurKeys[iIndex] != 0; }
    bool IsKeyPress(int iIndex) { if(iIndex < 0 || iIndex >= NUMDIKEYS) return false; return m_bKeyPresses[iIndex]; }
    bool IsKeyPressed(int iIndex) { if(iIndex < 0 || iIndex >= NUMDIKEYS) return false; return m_bKeyPresseds[iIndex]; }
    
    bool Init(HINSTANCE hInst, HWND hWnd);

    void Tick(void);
    void KeyboardFlushData();
    void MouseSetLimits(int x1, int y1, int x2, int y2);
    void SetActiveDevices(bool bKeyboard);
    void MouseSetPos(int x, int y);

    bool KeyboardGetKeyState(int nDIKey);

    const POINT MouseGetPos() { return m_ptCurMouse; }
    const POINT MouseGetPosOld() { return m_ptOldMouse; }
    
    RECT MouseGetLBDragRect() { return m_rcLBDrag; }
    RECT MouseGetMBDragRect() { return m_rcMBDrag; }
    RECT MouseGetRBDragRect() { return m_rcRBDrag; }

    int MouseGetFlag() { return m_nMouseFlag; }
    int MouseGetFlagOld() { return m_nMouseFlagOld; }
    void MouseRemoveFlag(int nFlag = -1) { if(-1 == nFlag) m_nMouseFlag = m_nMouseFlagOld = 0; else m_nMouseFlag &= (~nFlag); }

    CLocalInput(void);
    ~CLocalInput(void);
};
