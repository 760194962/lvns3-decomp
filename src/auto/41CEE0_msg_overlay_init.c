/* msg_overlay_init @ 0x41CEE0 -- initialize frame-stepped overlay message state for wavy-BG msg_show / msg_show_wave_v */
extern unsigned short g_430732;
extern unsigned short g_430734;
extern unsigned short g_430736;
extern unsigned short g_430738;
extern unsigned short g_43073a;
extern unsigned short g_43073c;
extern unsigned short g_43073e;
extern unsigned short g_430740;
extern unsigned short g_430742;
extern unsigned short g_430744;
extern unsigned short g_430746;
extern char g_430748;
extern unsigned short g_43074a;
extern char g_43074c;
extern unsigned int g_43b634;
extern char g_msg_overlay_active;
extern HGLOBAL g_msg_data;

void msg_overlay_init(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3, unsigned short a4)
{
    g_430746 = a2 - (mem_lock_once(g_msg_data) & 0xffff);
    g_430740 = a0;
    g_43073e = a0;
    g_430742 = a1;
    g_430744 = a1;
    g_430738 = a3;
    g_430748 = 0;
    g_430732 = a4;
    g_43074c = 0;
    g_43073a = 0;
    g_43b634 = msg_overlay_step;
    g_msg_overlay_active = 1;
    g_43074a = 0;
    g_430734 = 0;
    g_43073c = 0;
    g_430736 = 0;
    input_clear();
    return;
}
