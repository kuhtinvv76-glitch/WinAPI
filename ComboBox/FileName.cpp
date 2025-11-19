#include <WINDOWS.h>
#include "resource.h"
CONST CHAR* g_sz_VALUES[] = { "ФИО", "ДАННЫЕ", "ТЕЛЕФОН", "АДРЕС", "АНКЕТА", "ОБРАЗОВАНИЕ" };
BOOL CALLBACK DlgProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
INT WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, INT nCmdShow)
{
    DialogBoxParam(hInstance, MAKEINTRESOURCE(IDD_DIALOG1), NULL, DlgProc, 0);
    return 0;
}
BOOL CALLBACK DlgProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    static BOOL bPlaceholderActive = TRUE;
    static CHAR szLogin[256] = "";
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        HWND hCombo = GetDlgItem(hwnd, IDC_COMBO1);
        for (int i = 0; i < sizeof(g_sz_VALUES) / sizeof(g_sz_VALUES[0]); i++)
        {
            SendMessage(hCombo, CB_ADDSTRING, 0, (LPARAM)g_sz_VALUES[i]);
        }
         break;
    }
       case WM_COMMAND:
    {
        switch (LOWORD(wParam))
        {
        case IDOK:
        {
            HWND hCombo = GetDlgItem(hwnd, IDC_COMBO1);
            INT nIndex = SendMessage(hCombo, CB_GETCURSEL, 0, 0);
            if (nIndex != CB_ERR)
            {
                CHAR szBuffer[256];
                SendMessage(hCombo, CB_GETLBTEXT, nIndex, (LPARAM)szBuffer);
                CHAR szMessage[512];
                wsprintfA(szMessage, "Вы выбрали элемент № %d со значением '%s'", nIndex, szBuffer);
                MessageBoxA(hwnd, szMessage, "Информация", MB_OK | MB_ICONINFORMATION);
            }
            else
            {
                MessageBoxA(hwnd, "Пожалуйста, выберите элемент из списка", "Внимание", MB_OK | MB_ICONWARNING);
            }
            break;
        }
            case IDCANCEL:
            EndDialog(hwnd, 0);
            break;
        }
        break;
    }
       case WM_CLOSE:
        EndDialog(hwnd, 0);
        break;
    }
       return FALSE;
}
