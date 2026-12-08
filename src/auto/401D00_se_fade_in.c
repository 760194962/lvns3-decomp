/* se_fade_in @ 0x401D00 -- bytecode A7: call se_play_ex(a0, a1, 1) to play loaded SE with 32-step volume fade-in */
void se_fade_in(unsigned short a0, unsigned short a1)
{
    unsigned int v0;  // [bp-0x4]

    v0 = 1;
    se_play_ex(a0, a1);
    return;
}
