#include "stdafx.h"
#include "LocalInput.h"
#include <mmsystem.h>

#include "GameProcMain.h"
#include "GameEng.h"

CLocalInput::CLocalInput()
{
    m_lpDI = nullptr;
    m_lpDIDKeyboard = nullptr;

    m_hWnd = nullptr;

    m_bNoKeyDown = false;

    m_nMouseFlag = 0;
    m_nMouseFlagOld = 0;

    m_dwTickLBDown = 0;
    m_dwTickRBDown = 0;

    m_ptCurMouse.x = m_ptCurMouse.y = 0;
    m_ptOldMouse.x = m_ptOldMouse.y = 0;

    SetRect(&m_rcLBDrag, 0, 0, 0, 0);
    SetRect(&m_rcMBDrag, 0, 0, 0, 0);
    SetRect(&m_rcRBDrag, 0, 0, 0, 0);

    SetRect(&m_rcMLimit, 0, 0, 0, 0);

    memset(m_byCurKeys, 0, sizeof(m_byCurKeys));
    memset(m_byOldKeys, 0, sizeof(m_byOldKeys));
    memset(m_bKeyPresses, 0, sizeof(m_bKeyPresses));
    memset(m_bKeyPresseds, 0, sizeof(m_bKeyPresseds));
    memset(m_dwTickKeyPress, 0, sizeof(m_dwTickKeyPress));
}

CLocalInput::~CLocalInput()
{
    if (m_lpDIDKeyboard != nullptr)
    {
        UnacquireKeyboard();

        m_lpDIDKeyboard->Release();
        m_lpDIDKeyboard = nullptr;
    }

    if (m_lpDI != nullptr)
    {
        m_lpDI->Release();
        m_lpDI = nullptr;
    }
}

bool CLocalInput::Init(HINSTANCE hInst, HWND hWnd)
{
    HRESULT rval;

    m_hWnd = hWnd;

    rval = DirectInput8Create(hInst, DIRECTINPUT_VERSION, IID_IDirectInput8, (void**) &m_lpDI, nullptr);
    if (rval != DI_OK)
        return false;

    rval = m_lpDI->CreateDevice(GUID_SysKeyboard, &m_lpDIDKeyboard, nullptr);
    if (rval == DI_OK)
    {
        m_lpDIDKeyboard->SetDataFormat(&c_dfDIKeyboard);
        m_lpDIDKeyboard->SetCooperativeLevel(hWnd, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND | DISCL_NOWINKEY);

        AcquireKeyboard();
    }

    return true;
}

void CLocalInput::SetActiveDevices(bool bKeyboard)
{
    if (bKeyboard)
        AcquireKeyboard();
    else 
        UnacquireKeyboard();
}

void CLocalInput::KeyboardFlushData()
{
    memset(m_byOldKeys, 0, NUMDIKEYS);
    memset(m_byCurKeys, 0, NUMDIKEYS);
}

void CLocalInput::MouseSetLimits(int x1, int y1, int x2, int y2)
{
    m_rcMLimit.left = x1;
    m_rcMLimit.top = y1;
    m_rcMLimit.right = x2;
    m_rcMLimit.bottom = y2;
}

void CLocalInput::MouseSetPos(int x, int y)
{
    if ((m_ptCurMouse.x = x) >= m_rcMLimit.right)
        m_ptCurMouse.x = m_rcMLimit.right-1;

    if ((m_ptCurMouse.y = y) >= m_rcMLimit.bottom)
        m_ptCurMouse.y = m_rcMLimit.bottom-1;

    if ((m_ptCurMouse.x = x) <= m_rcMLimit.left)
        m_ptCurMouse.x = m_rcMLimit.left+1;

    if ((m_ptCurMouse.y = y) <= m_rcMLimit.top)
        m_ptCurMouse.y = m_rcMLimit.top+1;
}

bool CLocalInput::KeyboardGetKeyState(int nDIKey)
{
    if (nDIKey < 0 || nDIKey >= NUMDIKEYS)
        return false;

    return m_byCurKeys[nDIKey] != 0;
}

void CLocalInput::AcquireKeyboard()
{
    if (m_lpDIDKeyboard != nullptr)
    {
        HRESULT rval = m_lpDIDKeyboard->Acquire();
        if (rval == DI_OK || rval == S_FALSE)
        {
            KeyboardFlushData();
            return;
        }
    }
}

void CLocalInput::UnacquireKeyboard()
{
    KeyboardFlushData();

    if (m_lpDIDKeyboard != nullptr)
    {
        m_lpDIDKeyboard->Unacquire();
    }
}

void CLocalInput::Tick()
{
    HRESULT err;

    HWND hWndActive = ::GetActiveWindow();
    if (hWndActive != m_hWnd)
        return;

    memcpy(m_byOldKeys, m_byCurKeys, NUMDIKEYS);

    err = m_lpDIDKeyboard->GetDeviceState(NUMDIKEYS, m_byCurKeys);
    if (err != DI_OK)
        AcquireKeyboard();
    else
    {
        m_bNoKeyDown = true;

        for (int i = 0; i < NUMDIKEYS; i++)
        {
            if (!m_byOldKeys[i] && m_byCurKeys[i])
                m_bKeyPresses[i] = true;
            else
                m_bKeyPresses[i] = false;

            if (m_byOldKeys[i] && !m_byCurKeys[i])
                m_bKeyPresseds[i] = true;
            else
                m_bKeyPresseds[i] = false;

            if (m_byCurKeys[i])
                m_bNoKeyDown = false;
        }
    }

    m_ptOldMouse = m_ptCurMouse;

    RECT rcClient;
    ::GetClientRect(m_hWnd, &rcClient);
    ::GetCursorPos(&m_ptCurMouse);
    ::ScreenToClient(m_hWnd, &m_ptCurMouse);

    if (PtInRect(&rcClient, m_ptCurMouse))
    {
        m_nMouseFlagOld = m_nMouseFlag;
        m_nMouseFlag = 0;

        if (_IsKeyDown(VK_LBUTTON))
            m_nMouseFlag |= MOUSE_LBDOWN;

        if (_IsKeyDown(VK_MBUTTON))
            m_nMouseFlag |= MOUSE_MBDOWN;

        if (_IsKeyDown(VK_RBUTTON))
            m_nMouseFlag |= MOUSE_RBDOWN;

        if (!(m_nMouseFlagOld & MOUSE_LBDOWN) && (m_nMouseFlag & MOUSE_LBDOWN))
            m_nMouseFlag |= MOUSE_LBCLICK;

        if (!(m_nMouseFlagOld & MOUSE_MBDOWN) && (m_nMouseFlag & MOUSE_MBDOWN))
            m_nMouseFlag |= MOUSE_MBCLICK;

        if (!(m_nMouseFlagOld & MOUSE_RBDOWN) && (m_nMouseFlag & MOUSE_RBDOWN))
            m_nMouseFlag |= MOUSE_RBCLICK;

        if ((m_nMouseFlagOld & MOUSE_LBDOWN) && !(m_nMouseFlag & MOUSE_LBDOWN))
            m_nMouseFlag |= MOUSE_LBCLICKED;

        if ((m_nMouseFlagOld & MOUSE_MBDOWN) && !(m_nMouseFlag & MOUSE_MBDOWN))
            m_nMouseFlag |= MOUSE_MBCLICKED;

        if ((m_nMouseFlagOld & MOUSE_RBDOWN) && !(m_nMouseFlag & MOUSE_RBDOWN))
            m_nMouseFlag |= MOUSE_RBCLICKED;

        static DWORD dwDblClk = GetDoubleClickTime();
        if (m_nMouseFlag & MOUSE_LBCLICKED)
        {
            static DWORD dwCLicked = 0;
            if (timeGetTime() < dwCLicked + dwDblClk)
                m_nMouseFlag |= MOUSE_LBDBLCLK;
            dwCLicked = timeGetTime();
        }

        if (m_nMouseFlag & MOUSE_MBCLICKED)
        {
            static DWORD dwCLicked = 0;
            if (timeGetTime() < dwCLicked + dwDblClk)
                m_nMouseFlag |= MOUSE_MBDBLCLK;
            dwCLicked = timeGetTime();
        }

        if (m_nMouseFlag & MOUSE_RBCLICKED)
        {
            static DWORD dwCLicked = 0;
            if (timeGetTime() < dwCLicked + dwDblClk)
                m_nMouseFlag |= MOUSE_RBDBLCLK;
            dwCLicked = timeGetTime();
        }

        if (m_nMouseFlag & MOUSE_LBDOWN)
        {
            m_rcLBDrag.right = m_ptCurMouse.x;
            m_rcLBDrag.bottom = m_ptCurMouse.y;
        }

        if (m_nMouseFlag & MOUSE_MBDOWN)
        {
            m_rcMBDrag.right = m_ptCurMouse.x;
            m_rcMBDrag.bottom = m_ptCurMouse.y;
        }

        if (m_nMouseFlag & MOUSE_RBDOWN)
        {
            m_rcRBDrag.right = m_ptCurMouse.x;
            m_rcRBDrag.bottom = m_ptCurMouse.y;
        }

        if (m_nMouseFlag & MOUSE_LBCLICK)
        {
            m_rcLBDrag.left = m_ptCurMouse.x;
            m_rcLBDrag.top = m_ptCurMouse.y;
        }

        if (m_nMouseFlag & MOUSE_MBCLICK)
        {
            m_rcMBDrag.left = m_ptCurMouse.x;
            m_rcMBDrag.top = m_ptCurMouse.y;
        }

        if (m_nMouseFlag & MOUSE_RBCLICK)
        {
            m_rcRBDrag.left = m_ptCurMouse.x;
            m_rcRBDrag.top = m_ptCurMouse.y;
        }
    }
}
