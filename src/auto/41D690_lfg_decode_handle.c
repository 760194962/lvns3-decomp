/* lfg_decode_handle @ 0x41D690 -- lock DIB and raw LFG HGLOBALs and invoke lfg_decode (640x480) */
unsigned int lfg_decode_handle(HGLOBAL a0, HGLOBAL a1, int a2, unsigned short a3)
{
    unsigned int v0;  // eax
    unsigned int v1;  // eax
    unsigned int v3;  // eax

    v0 = mem_lock(a1);
    v1 = mem_lock(a0);
    v3 = lfg_decode(v1 + 1064, v1 + 40, v0, 640, 480, a2, _INSERT(0, 0, a3), 1);
    mem_unlock(a0);
    mem_unlock(a1);
    return v3;
}
