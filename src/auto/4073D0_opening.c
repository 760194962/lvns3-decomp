/* opening @ 0x4073D0 -- four-part opening timed to CD track 3; returns 1 if it ran to the end */
typedef struct ustruct_3 {
    int field_0;
    unsigned int field_4;
    int field_8;
    unsigned int field_c;
} ustruct_3;

typedef struct st_4073d0_0 {
    struct st_4073d0_0 *field_0;
} st_4073d0_0;

extern unsigned int g_425c00;
extern unsigned int g_425c04;
extern unsigned int g_425c08;
extern unsigned int g_425c0c;
extern unsigned int g_425c10;
extern unsigned int g_425c14;
extern unsigned int g_425c18;
extern unsigned int g_425c1c;
extern unsigned int g_425c20;
extern unsigned int g_425c2c;
extern unsigned int g_425c30;
extern unsigned int g_425cd0;
extern unsigned int g_425d08;
extern int g_425d14[];
extern int g_425d18[];
extern int g_425d1c[];
extern int g_425d20[];
extern int g_425d24[];
extern int g_425d28[];
extern st_4073d0_0 *g_425e0c;
extern char g_425e10;
extern char g_425e28;
extern char g_425e2c;
extern int g_front_buffer;
extern char g_pal_cur;
extern char g_434c20;
extern unsigned int g_back_buffer;
extern int g_43dc70;
extern unsigned short g_43dc78;
extern short g_43dc7a;
extern void g_43dc7c;
extern unsigned short g_43dc7e;
extern int g_43dc90;
extern unsigned int g_43dc94;
extern unsigned int g_43dc98;
extern int g_43dc9c;
extern int g_43dca0;
extern unsigned int g_43dca4;

int opening(void)
{
    int i;  // esi
    int idx;  // esi
    unsigned int *v23;  // ebx
    int v24;  // edi
    unsigned int v25;  // ebp
    unsigned int *n;  // esi
    st_4073d0_0 **iter;  // edi
    unsigned int v28;  // ecx
    void* node;  // esi
    unsigned short v30;  // ax
    unsigned int v31;  // edx
    st_4073d0_0 **v32;  // eax
    unsigned int v15;  // esi
    st_4073d0_0 **v33;  // eax
    unsigned int *v34;  // edi
    st_4073d0_0 **v35;  // ebx
    int *j;  // edi
    int *iter1;  // ebx
    int idx1;  // edi
    unsigned int v19;  // ebp
    int index;  // edi
    char *iter2;  // eax
    int *m;  // edi
    unsigned int v0;  // [bp-0xa0]
    char v1;  // [bp-0x8c], Other Possible Types: unsigned int
    unsigned int v2;  // [bp-0x88]
    int v3;  // [bp-0x84]
    int v4;  // [bp-0x80]
    int v5;  // [bp-0x7c]
    int v6;  // [bp-0x78]
    unsigned int v7;  // [bp-0x74]
    unsigned int v8;  // [bp-0x70]
    st_4073d0_0 **v9;  // [bp-0x6c]
    st_4073d0_0 **v10;  // [bp-0x54]
    st_4073d0_0 **v11;  // [bp-0x50]

    i = 0;
    g_43dc90 = 0;
    g_43dc94 = 0;
    g_43dca0 = 0;
    g_43dc98 = 0;
    v2 = 0;
    input_clear();
    do
    {
        idx = i + 1;
        str_format(&v11, "OP%02d.LF2", i);
        (&v2)[idx] = pak_load(&v11, &v1, 0);
        bg_load(49);
        i = idx;
    } while (i < 4);
    lf2_draw(g_back_buffer, v3, 120, 90, 124);
    weather_set(4);
    v0 = 0;
    cd_play(1);
    g_43dca4 = GetTickCount();
    v15 = opening_wait_until(g_425c00);
    if (!v15)
    {
        trans_in(0);
        bg_erase(0);
        v15 = opening_wait_until(g_425c04);
        if (v15)
            goto LABEL_407502;
        trans_in_dither();
        lf2_draw(g_back_buffer, v4, 120, 90, 124);
        pal_restore();
        v15 = opening_wait_until(g_425c08);
    }
    if (v15)
        goto LABEL_40753b;
    trans_in_dither();
    bg_erase(0);
    v15 = opening_wait_until(g_425c0c);
LABEL_407502:
    if (v15)
        goto LABEL_40755e;
    trans_in_dither();
    lf2_draw(g_back_buffer, v5, 120, 90, 124);
    pal_restore();
    v15 = opening_wait_until(g_425c10);
LABEL_40753b:
    if (v15)
        goto LABEL_407597;
    trans_in_dither();
    bg_erase(0);
    v15 = opening_wait_until(g_425c14);
LABEL_40755e:
    if (v15)
        goto LABEL_4075b0;
    trans_in_dither();
    lf2_draw(g_back_buffer, v6, 120, 90, 124);
    pal_restore();
    v15 = opening_wait_until(g_425c18);
LABEL_407597:
    if (!v15)
    {
        trans_in_dither();
        v15 = opening_wait_until(g_425c1c);
    }
LABEL_4075b0:
    trans_out(0);
    weather_stop();
    j = &v3;
    do
    {
        handle_free(j);
        j += 1;
    } while (j < &v7);
    bg_free();
    if (!v15)
    {
        str_format(&v11, "LIGHT.LFG");
        v3 = pak_load(&v11, &v1, 0);
        lfg_decode_handle(g_back_buffer, v3, 0, 0);
        iter1 = &g_43dc90;
        idx1 = 0;
        handle_free(&v3);
        do
        {
            v19 = *(int *)&(&g_425e10)[idx1];
            iter1 += 1;
            index = idx1 + 8;
            v8 = *(int *)&(&g_425e28)[idx1];
            v9 = *(int *)&(&g_425e2c)[idx1];
            v7 = *(int *)(index + (char *)&g_425e0c);
            v1 = v19 * *(int *)(index + (char *)&g_425e0c);
            *(unsigned int *)((char *)iter1 - 4) = mem_alloc(v1, &v11);
            buf_grab_rect(*(int *)((char *)iter1 - 4), g_back_buffer, v8, (unsigned short)v9, v19, v7);
            idx1 = index;
        } while (idx1 < 24);
        handle_free(&v3);
        str_format(&v11, "OP_NAME.LF2");
        v3 = pak_load(&v11, &v1, 0);
        lf2_read_header(v3, &g_43dc70);
        if (g_43dc7c & 3)
        {
            *(unsigned short *)&g_43dc7c = *(short *)&g_43dc7c + 3 & 0xfffc;
            if ((int)(g_43dc78 + *(short *)&g_43dc7c) > 640)
                *(unsigned short *)&g_43dc7c = 640 - g_43dc78;
        }
        buf_fill_rect(g_back_buffer, 0, 0, 639, 479, 230);
        lf2_draw(g_back_buffer, v3, 0, 0, 0);
        handle_free(&v3);
        g_43dca0 = mem_alloc(g_43dc7e * *(short *)&g_43dc7c, &v11);
        buf_grab_rect(g_43dca0, g_back_buffer, g_43dc78, g_43dc7a, *(short *)&g_43dc7c, g_43dc7e);
        g_43dc9c = 0xffffffff;
        bg_load(19);
        v15 = opening_wait_until(g_425c20);
    }
    if (!v15)
    {
        pal_save();
        iter2 = &g_pal_cur;
        do
        {
            *iter2 = 0xff;
            iter2 += 4;
            *(iter2 - 3) = 0xff;
            *(iter2 - 2) = 0xff;
        } while (iter2 < &g_434c20);
        pal_fade_to_white(1);
        pal_load_saved();
        buf_copy(g_front_buffer, g_back_buffer);
        bg_load(0x11);
        if (opening_sky_scroll(24) == 1)
        {
            v15 = 1;
            pal_dim();
        }
        v2 = 1;
    }
    m = &g_43dc90;
    do
    {
        handle_free(m);
        m += 1;
    } while (m < &g_43dc9c);
    handle_free(&g_43dca0);
    if (!v15)
    {
        v15 = opening_wait_until(g_425c2c);
        if (v15 && !(pal_dim(), !v15))
            goto LABEL_4079fe;
        v2 = 0;
        trans_out(0);
        weather_stop();
    }
    if (v15)
        goto LABEL_407ad7;
    v23 = &g_425c30;
    v24 = 0;
    do
    {
        v25 = v24 * 4;
        bg_load(*(int *)(4 * v24 + 4349200));
        v15 = opening_wait_until(*v23);
        if (v15)
            goto LABEL_4079f4;
        trans_in(10);
        chr_load(*(int *)(v25 + (char *)&g_425d14[0]), *(int *)(v25 + (char *)&g_425d18[0]));
        v15 = opening_wait_until(v23[1]);
        if (v15)
            goto LABEL_4079f4;
        chr_fade_a(3);
        bg_erase(0);
        chr_load(*(int *)(v25 + (char *)&g_425d1c[0]), *(int *)(v25 + (char *)&g_425d20[0]));
        v15 = opening_wait_until(v23[2]);
        if (v15)
            goto LABEL_4079f4;
        chr_fade_a(3);
        bg_erase(0);
        chr_load(*(int *)(v25 + (char *)&g_425d24[0]), *(int *)(v25 + (char *)&g_425d28[0]));
        v15 = opening_wait_until(v23[3]);
        if (v15)
            goto LABEL_4079f4;
        chr_fade_a(3);
        v15 = opening_wait_until(v23[4]);
        if (v15)
            goto LABEL_4079f4;
        v23 += 5;
        v24 += 7;
        trans_out(10);
    } while (v24 < 56);
    goto LABEL_407a06;
LABEL_4079f4:
    trans_out(0);
LABEL_4079fe:
    if (v15)
    {
        cd_fade_out();
        return v2;
    }
LABEL_407a06:
    n = " ";
    random_byte(1);
    iter = &v9;
    for (v28 = 7; v28; n += 1)
    {
        v28 -= 1;
        *iter = *n;
        iter += 1;
    }
    node = &v9;
    do
    {
        node += 4;
        v30 = random_byte(2);
        v31 = *(int *)((char *)node - 4);
        v32 = &(&v9)[(int)(v30 * 7 + ((int)(v30 * 7) >> 31 & 0xff)) >> 8];
        *(st_4073d0_0 **)((char *)node - 4) = *v32;
        *v32 = v31;
    } while (node < &v11);
    v33 = g_425e0c;
    v34 = &g_425cd0;
    v35 = &v9;
    v10 = g_425e0c;
    do
    {
        cg_load_v(_INSERT(v33, 0, *(char *)v35));
        v15 = opening_wait_until(*v34);
        if (v15)
            goto LABEL_407acd;
        trans_in(10);
        v15 = opening_wait_until(v34[1]);
        if (v15)
            goto LABEL_407acd;
        if (v35 == &v10)
            break;
        v34 += 2;
        v35 += 1;
        trans_out(10);
        v33 = &v11;
    } while (v35 < &v11);
    goto LABEL_407adb;
LABEL_407acd:
    trans_out(0);
LABEL_407ad7:
    if (v15)
    {
        cd_fade_out();
        return v2;
    }
LABEL_407adb:
    pal_fade_to_white(1);
    bg_load(0x11);
    title_logo();
    buf_copy(g_front_buffer, g_back_buffer);
    blit_back_to_front(NULL);
    weather_set(4);
    opening_wait_until(g_425d08);
    pal_fade_from_white(3);
    wait_click();
    pal_dim();
    v2 = 1;
    return v2;
}
