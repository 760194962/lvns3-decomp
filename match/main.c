#include "match.h"

// SYMBOL 0x42859C g_app_title

extern HWND  g_hwnd;
extern char *g_app_title;

void game_exit(char *msg);
WORD random_byte(WORD mode);
void input_poll_keys(void);
void cd_poll_loop(void);

#define MSG_NO_RESTART "\217I\227\271\202\265\202\334\202\267\201B"  /* 終了します。 */
#define MSG_TO_256_UP "\223\226\203\134\203t\203g\202\315\202Q\202T\202U\220F\210\310\211\272\202\314\203\202\201[\203h\202\305\202\315\213N\223\256\202\305\202\253\202\334\202\271\202\361\201B\n\202Q\202T\202U\220F\203\202\201[\203h\202\311\225\317\215X\202\265\202\334\202\267\202\251\201H"  /* 当ソフトは２５６色以下のモードでは起動できません。\n２５６色モードに変更しますか？ */
#define MSG_REBOOT "\220\335\222\350\202\360\227L\214\370\202\311\202\267\202\351\202\311\202\315\203V\203X\203e\203\200\202\360\215\304\213N\223\256\202\267\202\351\225K\227v\202\252\202\240\202\350\202\334\202\267\201B\n\215\304\213N\223\256\202\265\202\334\202\267\202\251\201H"  /* 設定を有効にするにはシステムを再起動する必要があります。\n再起動しますか？ */
#define MSG_TO_256 "\223\226\203\134\203t\203g\202\315\202Q\202T\202U\220F\203\202\201[\203h\202\305\202\314\213N\223\256\202\360\220\204\217\247\202\265\202\334\202\267\201B\n\202Q\202T\202U\220F\203\202\201[\203h\202\311\225\317\215X\202\265\202\334\202\267\202\251\201H"  /* 当ソフトは２５６色モードでの起動を推奨します。\n２５６色モードに変更しますか？ */
#define MSG_NO_256 "\223\226\203\134\203t\203g\202\315\202Q\202T\202U\220F\210\310\211\272\202\314\203\202\201[\203h\202\305\202\315\213N\223\256\202\305\202\253\202\334\202\271\202\361\201B\n\217I\227\271\202\265\202\334\202\267\201B"  /* 当ソフトは２５６色以下のモードでは起動できません。\n終了します。 */

// FUNCTION 0x4035D0
int pump_messages(void)
{
    MSG msg;
    int quit = 0;

    if (PeekMessage(&msg, NULL, 0, 0, PM_NOREMOVE)) {
        if (msg.message == WM_QUIT) {
            game_exit(NULL);
            quit = 1;
        } else {
            quit = 0;
            PeekMessage(&msg, NULL, 0, 0, PM_REMOVE);
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
    random_byte(2);
    input_poll_keys();
    cd_poll_loop();
    return quit;
}

// FUNCTION 0x403650
void check_display_mode(void)
{
    DEVMODE dm;
    HDC     dc;
    LONG    r;

    dc = GetDC(g_hwnd);
    if (GetDeviceCaps(dc, BITSPIXEL) > 8) {
        dm.dmBitsPerPel = 8;
        dm.dmFields = DM_BITSPERPEL;
        dm.dmSize = sizeof(dm);
        dm.dmDriverExtra = 0;
        r = ChangeDisplaySettings(&dm, CDS_TEST);
        if (r == 0 || r == 1) {
            ShowCursor(TRUE);
            if (MessageBox(g_hwnd, MSG_TO_256, g_app_title, MB_OKCANCEL | MB_ICONQUESTION) == IDOK) {
                if (r == 1) {
                    if (MessageBox(g_hwnd, MSG_REBOOT, g_app_title, MB_OKCANCEL | MB_ICONQUESTION) == IDOK)
                        r = 0;
                }
                if (r == 0) {
                    if (ChangeDisplaySettings(&dm, CDS_UPDATEREGISTRY) == 1)
                        ExitWindowsEx(EWX_REBOOT, 0);
                }
            }
            ShowCursor(FALSE);
        }
    } else if (GetDeviceCaps(dc, BITSPIXEL) < 8) {
        dm.dmBitsPerPel = 8;
        dm.dmFields = DM_BITSPERPEL;
        dm.dmSize = sizeof(dm);
        dm.dmDriverExtra = 0;
        r = ChangeDisplaySettings(&dm, CDS_TEST);
        if (r == 0 || r == 1) {
            ShowCursor(TRUE);
            if (MessageBox(g_hwnd, MSG_TO_256_UP, g_app_title, MB_OKCANCEL | MB_ICONQUESTION) == IDOK) {
                if (r == 1) {
                    if (MessageBox(g_hwnd, MSG_REBOOT, g_app_title, MB_OKCANCEL | MB_ICONQUESTION) == IDOK)
                        r = 0;
                }
                if (r == 0) {
                    if (ChangeDisplaySettings(&dm, CDS_UPDATEREGISTRY) == 1)
                        ExitWindowsEx(EWX_REBOOT, 0);
                }
            } else {
                MessageBox(g_hwnd, MSG_NO_RESTART, g_app_title, MB_ICONASTERISK);
                game_exit(NULL);
            }
            ShowCursor(FALSE);
        } else {
            ShowCursor(TRUE);
            MessageBox(g_hwnd, MSG_NO_256, g_app_title, MB_ICONASTERISK);
            ShowCursor(FALSE);
            game_exit(NULL);
        }
    }
    ReleaseDC(g_hwnd, dc);
}
