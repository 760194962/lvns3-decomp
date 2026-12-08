/* cd_fade_out @ 0x401520 -- 32 auxSetVolume steps x 30 ms, then cd_stop */
typedef struct AUXCAPSA {
    unsigned short wMid;
    unsigned short wPid;
    unsigned int vDriverVersion;
    CHAR szPname[32];
    unsigned short wTechnology;
    unsigned short wReserved1;
    unsigned int dwSupport;
} AUXCAPSA;

extern unsigned int g_cd_status;
extern unsigned int g_cd_state;
extern char g_cd_current;
extern unsigned short g_cd_present;

void cd_fade_out(void)
{
    unsigned int v3;  // edi
    unsigned int v4;  // edi
    unsigned int v0;  // [bp-0x34]
    AUXCAPSA v1;  // [bp-0x30]

    if (!g_cd_state)
        return;
    if (g_cd_status == 4 && g_cd_present && g_cd_current != 0xff)
    {
        auxGetDevCapsA(NULL, &v1, 48);
        if (!(*(char *)((void*)&v1 + 44) & 1))
        {
            cd_stop();
            return;
        }
        else if (*(char *)((void*)&v1 + 44) & 2)
        {
            v3 = 31;
            auxGetVolume(0, &v0);
            do
            {
                v4 = v3;
                auxSetVolume(0, (v4 * (unsigned short)(v0 >> 16) & 0xffffffe0) * 0x800 + (v4 * (v0 & 0xffff) >> 5));
                wait_ticks(3);
                v3 = v4 - 1;
            } while ((int)(v4 - 1) >= 0);
            cd_stop();
            auxSetVolume(0, v0);
            return;
        }
        else
        {
            cd_stop();
            return;
        }
    }
    cd_stop();
    return;
}
