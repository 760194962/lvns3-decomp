/* msg_overlay_wait_icon @ 0x41D490 -- blink and clear 26x26 overlay wait/page icon by masking front pixels with 0x7F */
typedef struct st_41d490_0 {
    unsigned int field_0;
    unsigned int field_4;
    unsigned int field_8;
    unsigned int field_c;
    unsigned int field_10;
    unsigned int field_14;
    unsigned short field_18;
} st_41d490_0;

extern short g_430734;
extern unsigned short g_430736;
extern unsigned short g_43073c;
extern unsigned short g_430740;
extern unsigned short g_430742;
extern unsigned short g_43074a;
extern char g_input_flags;
extern unsigned short g_fb_width;
extern unsigned short g_fb_height;
extern unsigned int g_front_pixels;
extern HGLOBAL g_front_buffer;
extern unsigned int g_43c62c;
extern unsigned int g_43c63c;

void msg_overlay_wait_icon(void)
{
    unsigned int v12;  // eax
    unsigned int v13;  // edx
    unsigned int *v22;  // edi
    unsigned int *v23;  // edi
    unsigned int *v24;  // edi
    unsigned int *v25;  // edi
    unsigned int *v26;  // edi
    unsigned short *v27;  // edi
    unsigned int v29;  // eax
    unsigned int v30;  // edx
    unsigned int v31;  // 4177
    unsigned int v14;  // 4177
    unsigned int v32;  // id
    unsigned int v33;  // ac
    unsigned int v34;  // ebx
    unsigned int v35;  // esi
    unsigned int v36;  // edi
    unsigned int j;  // ecx
    unsigned int v38;  // ecx
    unsigned int *v39;  // edi
    unsigned int *v40;  // edi
    unsigned int *v41;  // edi
    unsigned int v15;  // id
    unsigned int *v42;  // edi
    unsigned int *v43;  // edi
    unsigned short *v44;  // edi
    unsigned int v16;  // ac
    unsigned int v17;  // ebx
    unsigned int v18;  // esi
    unsigned int v19;  // edi
    unsigned int i;  // ecx
    unsigned int v21;  // ecx
    unsigned int v0;  // [bp-0x38]
    unsigned int v1;  // [bp-0x34]
    char *v2;  // [bp-0x30]
    char *v3;  // [bp-0x2c]
    unsigned int v4;  // [bp-0x28]
    st_41d490_0 *v5;  // [bp-0x24]
    unsigned int v6;  // [bp-0x20]
    unsigned int v7;  // [bp-0x1c]
    unsigned int v8;  // [bp-0x18]
    st_41d490_0 *v9;  // [bp-0x8]
    char v10;  // [bp-0x4]

    if (g_input_flags & 48)
    {
        g_43c62c = mem_lock(g_front_buffer);
        g_43c63c = g_43c62c + 40;
        v12 = g_43c63c + 0x400;
        g_front_pixels = v12;
        v13 = g_fb_width * (g_fb_height - g_430742 - 1) + g_430740;
        v9 = v13 + v12;
        v14 = _ccall(3, v13, v12, 0);
        v8 = v14 | 0x202 | v15 * 0x200000 & 0x200000 | v16 * 0x40000 & 0x40000;
        v7 = v12;
        v6 = g_430740;
        v5 = v9;
        v4 = v17;
        v3 = &v8;
        v2 = &v10;
        v1 = v18;
        v0 = v19;
        i = 26;
        do
        {
            v21 = i;
            v9->field_0 = v9->field_0 & 0x7f7f7f7f;
            v22 = &v9->field_4;
            *v22 = *v22 & 0x7f7f7f7f;
            v23 = v22 + 1;
            *v23 = *v23 & 0x7f7f7f7f;
            v24 = v23 + 1;
            *v24 = *v24 & 0x7f7f7f7f;
            v25 = v24 + 1;
            *v25 = *v25 & 0x7f7f7f7f;
            v26 = v25 + 1;
            *v26 = *v26 & 0x7f7f7f7f;
            v27 = v26 + 1;
            *v27 = *v27 & 0x7f7f;
            v9 = (char *)v27 - g_fb_width - 25;
            i = v21 - 1;
        } while (i);
        mem_unlock(g_front_buffer);
        g_43074a = 0;
        g_43073c = 0;
        input_clear();
        return;
    }
    else if (g_430736)
    {
        g_430736 = g_430736 - 1;
        return;
    }
    else if (!g_43073c)
    {
        text_draw_glyph(g_430740, g_430742, g_430734, 128, 0xffff);
        g_430736 = 4;
        g_43073c = 1;
        return;
    }
    else
    {
        g_43c62c = mem_lock(g_front_buffer);
        g_43c63c = g_43c62c + 40;
        v29 = g_43c63c + 0x400;
        g_front_pixels = v29;
        v30 = g_fb_width * (g_fb_height - g_430742 - 1) + g_430740;
        v9 = v30 + v29;
        v31 = _ccall(3, v30, v29, 0);
        v8 = v31 | 0x202 | v32 * 0x200000 & 0x200000 | v33 * 0x40000 & 0x40000;
        v7 = v29;
        v6 = g_430740;
        v5 = v9;
        v4 = v34;
        v3 = &v8;
        v2 = &v10;
        v1 = v35;
        v0 = v36;
        j = 26;
        do
        {
            v38 = j;
            v9->field_0 = v9->field_0 & 0x7f7f7f7f;
            v39 = &v9->field_4;
            *v39 = *v39 & 0x7f7f7f7f;
            v40 = v39 + 1;
            *v40 = *v40 & 0x7f7f7f7f;
            v41 = v40 + 1;
            *v41 = *v41 & 0x7f7f7f7f;
            v42 = v41 + 1;
            *v42 = *v42 & 0x7f7f7f7f;
            v43 = v42 + 1;
            *v43 = *v43 & 0x7f7f7f7f;
            v44 = v43 + 1;
            *v44 = *v44 & 0x7f7f;
            v9 = (char *)v44 - g_fb_width - 25;
            j = v38 - 1;
        } while (j);
        mem_unlock(g_front_buffer);
        g_430736 = 4;
        g_43073c = 0;
        return;
    }
}
