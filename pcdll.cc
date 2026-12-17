#include "pch.h"

#ifdef __cplusplus
#define NPP_EXPORT extern "C" __declspec(dllexport)
#else
#define NPP_EXPORT __declspec(dllexport)
#endif

#define TIMER_ID_SEL 1
const TCHAR PLUGIN_NAME[] = TEXT("Bettersam");
NppData nppData;
FuncItem funcItem[1];
BOOL isEnabled = FALSE;
HWND pendingScintilla = NULL;

void CALLBACK SelectionTimerProc(HWND hwnd, UINT uMsg, UINT_PTR idEvent, DWORD dwTime)
{
	KillTimer(hwnd, idEvent);
	if (pendingScintilla != NULL && isEnabled) {
		Sci_Position selLen = SendMessage(pendingScintilla, SCI_GETSELECTIONEND, 0, 0) - SendMessage(pendingScintilla, SCI_GETSELECTIONSTART, 0, 0);
		if (selLen > 0) {
			char *rawText = (char *)calloc((size_t)selLen + 1, sizeof(char));
			if (rawText != NULL) {
				SendMessage(pendingScintilla, SCI_GETSELTEXT, (WPARAM)(selLen + 1), (LPARAM)rawText);
				if ((Sci_Position)strlen(rawText) < selLen) {
					free(rawText);
					return;
				}
				UINT codePage = (UINT)SendMessage(pendingScintilla, SCI_GETCODEPAGE, 0, 0);
				if (codePage == 0) {
					codePage = CP_ACP;
				}
				int wideLen = MultiByteToWideChar(codePage, 0, rawText, -1, NULL, 0);
				if (wideLen > 0) {
					wchar_t *wideText = (wchar_t *)calloc((size_t)wideLen, sizeof(wchar_t));
					if (wideText != NULL) {
						MultiByteToWideChar(codePage, 0, rawText, -1, wideText, wideLen);
						int writeIdx = 0;
						for (int readIdx = 0; wideText[readIdx] != L'\0'; readIdx++) {
							wchar_t ch = wideText[readIdx];
							if (ch != 0xFFFD && (ch >= 0x20 || ch == L'\t' || ch == L'\r' || ch == L'\n')) {
								wideText[writeIdx++] = ch;
							}
						}
						wideText[writeIdx] = L'\0';
						if (writeIdx > 0) {
							MessageBoxW(nppData._nppHandle, wideText, wideText, MB_OK);
						}
						free(wideText);
					}
				}
				free(rawText);
			}
		}
	}
}

void toggleEnable(void)
{
	isEnabled = !isEnabled;	
	HMENU hMenu = (HMENU)SendMessage(nppData._nppHandle, NPPM_GETMENUHANDLE, NPPPLUGINMENU, 0);
	if (hMenu)
	{
		const TCHAR* newText = isEnabled ? TEXT("Disable") : TEXT("Enable");
		ModifyMenu(hMenu, funcItem[0]._cmdID, MF_BYCOMMAND | MF_STRING, funcItem[0]._cmdID, newText);
	}
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
	return TRUE;
}

NPP_EXPORT void setInfo(NppData notpadPlusData)
{
	nppData = notpadPlusData;
}

NPP_EXPORT const TCHAR * getName(void)
{
	return PLUGIN_NAME;
}

NPP_EXPORT FuncItem * getFuncsArray(int *nbF)
{
	*nbF = 1;
	lstrcpy(funcItem[0]._itemName, TEXT("Enable"));
	funcItem[0]._pFunc = toggleEnable;
	funcItem[0]._init2Check = false;
	funcItem[0]._pShKey = NULL;
	return funcItem;
}

NPP_EXPORT void beNotified(SCNotification *notifyCode)
{
	switch (notifyCode->nmhdr.code) {
	case SCN_UPDATEUI:
		if (notifyCode->updated & SC_UPDATE_SELECTION) {
			pendingScintilla = (HWND)notifyCode->nmhdr.hwndFrom;
			Sci_Position selLen = SendMessage(pendingScintilla, SCI_GETSELECTIONEND, 0, 0) - SendMessage(pendingScintilla, SCI_GETSELECTIONSTART, 0, 0);
			if (selLen > 0 && isEnabled) SetTimer(nppData._nppHandle, TIMER_ID_SEL, 1000, SelectionTimerProc);
		}
		break;
	}
}

NPP_EXPORT LRESULT messageProc(UINT Message, WPARAM wParam, LPARAM lParam)
{
	return TRUE;
}

#ifdef UNICODE
NPP_EXPORT BOOL isUnicode(void)
{
	return TRUE;
}
#endif