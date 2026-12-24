/* The part of the comparison that runs in both programs: in the original through
 * host.c, in the port through platform_sdl.c (LVNS3_CROSSCHECK). It starts one
 * scenario from a fixed state, gives both the same clock and input, and writes one
 * record per call of pump_messages(). Visual C++ 4.2 compiles it too: plain C89.
 *
 * CROSS_SCN    scenario number, hex, or "title": the whole program from its start
 * CROSS_CALLS  instead of running the scenario, call these functions of the original's one
 *              after the other: "408EE0,7;403FA0,20" is trans_out(7), wait_ticks(20)
 * CROSS_SEED   chooses the input and the starting variables (0: all zero)
 * CROSS_MODE   0 skipping, 1 normal speed; +2 right clicks as well; +4 quick date and time;
 *              +8 no input at all; 17 normal speed, but quick clicks
 * CROSS_PUMPS  end after that many records
 * CROSS_LOG    the records
 * CROSS_DUMP   number of one record to dump completely, into CROSS_LOG + ".dump" */

typedef struct {
    DWORD n, screen, pal, state, shown;
    WORD  scn, pos, input, mx, my, rng;
    BYTE  disp, mode, weather, cd, skip, trans, pad[2];
} CrossRec;

#define CROSS_STATE_LEN 9028
static DWORD cross_n, cross_max, cross_dump, cross_rnd, cross_next, cross_moved;
static int   cross_mode, cross_on;
static FILE *cross_log;
static char  cross_path[512];

static unsigned long cross_env(const char *name, int base, unsigned long def)
{
    const char *s = getenv(name);
    return s && *s ? strtoul(s, NULL, base) : def;
}

static DWORD cross_random(DWORD n)
{
    cross_rnd = cross_rnd * 1103515245u + 12345u;
    return (cross_rnd >> 16) % n;
}

static DWORD cross_hash(const void *p, DWORD bytes)
{
    const DWORD *d = (const DWORD *)p;
    DWORD h = 0x811C9DC5u, i;

    for (i = 0; i < bytes / 4; i++)
        h = (h ^ d[i]) * 0x01000193u, h ^= h >> 15;
    return h;
}

/* the window as it is seen: in colours, so that nothing differs while all is black */
static DWORD cross_seen(void)
{
    const BYTE *w = X_SHOWN;
    DWORD c[256], h = 0x811C9DC5u, i;

    memset(c, 0, sizeof c);
    for (i = 0; i < 236; i++)
        c[i] = (X_PALETTE[i].peRed << 16 | X_PALETTE[i].peGreen << 8 | X_PALETTE[i].peBlue) * 0x9E3779B1u;
    for (i = 0; i < 640 * 480; i += 4) {
        h = (h ^ c[w[i]] ^ (c[w[i + 1]] >> 8 | c[w[i + 1]] << 24)) * 0x01000193u;
        h = (h ^ h >> 15 ^ c[w[i + 2]] ^ (c[w[i + 3]] >> 8 | c[w[i + 3]] << 24)) * 0x01000193u;
    }
    return h;
}

static void cross_end(const char *why)
{
    if (cross_log) {
        fclose(cross_log);
        cross_log = NULL;
    }
    printf("%lu records, %s\n", (unsigned long)cross_n, why);
    fflush(stdout);
    cross_quit();
}

/* the state without the parts that are not state: the save key and the checksum */
static const BYTE *cross_state(void)
{
    static BYTE s[CROSS_STATE_LEN];

    memcpy(s, X_STATE, CROSS_STATE_LEN);
    memset(s, 0, 0xB4);
    memset(s + 0x11C, 0, 4);
    return s;
}

/* what every GetTickCount() adds to the clock: nothing, until a loop waits for the
 * time without calling pump_messages() */
static DWORD cross_calls;
static DWORD cross_waiting(void)
{
    return ++cross_calls > 1000 && cross_calls % 100 == 0 ? 10 : 0;
}

/* called at the start of every pump_messages(), after the clock has moved on */
static void cross_pump(void)
{
    CrossRec r;

    cross_calls = 0;
    if (!cross_on)
        return;
    memset(&r, 0, sizeof r);
    r.n = cross_n;
    r.screen = cross_hash(X_FRONT, 640 * 480);
    r.shown = cross_seen();
    r.pal = cross_hash(X_PALETTE, 236 * 4);
    r.state = cross_hash(cross_state(), CROSS_STATE_LEN);
    r.scn = X_WORD(g_script_num);
    r.pos = X_WORD(g_script_pos);
    r.input = X_WORD(g_input_flags);
    r.mx = X_WORD(g_mouse_x);
    r.my = X_WORD(g_mouse_y);
    r.rng = X_WORD(X_RNG);
    r.disp = X_BYTE(g_disp_state);
    r.mode = (BYTE)X_WORD(g_game_mode);
    r.weather = X_BYTE(g_weather);
    r.cd = X_BYTE(g_cd_current);
    r.skip = (BYTE)X_WORD(g_skip);
    r.trans = (BYTE)X_WORD(g_in_transition);
    fwrite(&r, sizeof r, 1, cross_log);
    if (cross_n == cross_dump) {
        FILE *f;
        strcat(cross_path, ".dump");
        f = fopen(cross_path, "wb");
        fwrite(X_FRONT, 1, 640 * 480, f);
        fwrite(X_SHOWN, 1, 640 * 480, f);
        fwrite(X_PALETTE, 1, 236 * 4, f);
        fwrite(cross_state(), 1, CROSS_STATE_LEN, f);
        fclose(f);
        cross_end("dumped");
    }
    if (++cross_n >= cross_max)
        cross_end("limit");

    if (!(cross_mode & 1) && X_WORD(g_game_mode) == 4)
        X_WORD(g_skip) = 1;
    if (!(cross_mode & 8) && cross_n >= cross_next) {
        DWORD k = cross_random(16);

        cross_next = cross_n + ((cross_mode & 17) == 1 ? 5 + cross_random(80) : 1 + cross_random(3));
        /* the bookmark menu of the original steps from the wrong entry, even past the
         * last, when a key comes right after the pointer; the port does not */
        if (k >= 3 && k < 6 && cross_n < cross_moved + 40)
            k = 15;
        if (k < 3) {
            cross_moved = cross_n;
            X_WORD(g_mouse_x) = (WORD)cross_random(640);
            X_WORD(g_mouse_y) = (WORD)cross_random(480);
        } else if (k < 5)
            X_WORD(g_input_flags) |= 0x04;      /* down */
        else if (k < 6)
            X_WORD(g_input_flags) |= 0x01;      /* up */
        else if (k < 7 && (cross_mode & 2))
            X_WORD(g_input_flags) |= 0x10;      /* right click */
        else
            X_WORD(g_input_flags) |= 0x20;      /* click */
    }
}

static int cross_whole(void)
{
    const char *s = getenv("CROSS_SCN");
    return s && !strcmp(s, "title");
}

static void cross_start(void)
{
    WORD scn = cross_whole() ? 0 : (WORD)cross_env("CROSS_SCN", 16, 1);
    DWORD seed = cross_env("CROSS_SEED", 10, 0);
    const char *log = getenv("CROSS_LOG");

    cross_mode = (int)cross_env("CROSS_MODE", 10, 0);
    cross_max = cross_env("CROSS_PUMPS", 10, 2000);
    cross_dump = cross_env("CROSS_DUMP", 10, 0xFFFFFFFFu);
    cross_rnd = seed * 7919u + scn;
    strcpy(cross_path, log ? log : "cross.log");
    cross_log = fopen(cross_path, "wb");

    X_WORD(g_cd_present) = 0;           /* sound is left out: its timing is the hardware's */
    X_WORD(g_se_enabled) = 0;
    X_WORD(g_auto_skip) = 0;
    X_WORD(g_auto_cursor) = 0;
    X_WORD(g_weather_enable) = 1;
    X_WORD(g_fast_datetime) = (WORD)((cross_mode & 4) != 0);
    X_WORD(g_force_fade) = 0;
    X_WORD(g_skip) = 0;
    X_WORD(g_can_skip) = 0;
    X_WORD(g_input_flags) = 0;
    X_WORD(g_mouse_x) = X_WORD(g_mouse_y) = 0;
    X_WORD(g_script_stop) = 0;
    X_BYTE(g_text_speed) = 1;
    X_WORD(X_RNG) = 0x1357;
}

/* effects that no scenario uses, and what is hard to reach with chance input */
static void cross_run_calls(const char *s)
{
    typedef int (*Fn)(int, int, int);

    while (*s) {
        char *e;
        DWORD addr = strtoul(s, &e, 16);
        int a[3], n = 0;

        a[0] = a[1] = a[2] = 0;
        while (*e == ',' && n < 3)
            a[n++] = (int)strtol(e + 1, &e, 0);
        ((Fn)cross_function(addr))(a[0], a[1], a[2]);
        s = *e == ';' ? e + 1 : e + strlen(e);
    }
    cross_end("calls done");
}

/* takes the place of game_main() for one scenario */
static void cross_main(void)
{
    WORD scn = (WORD)cross_env("CROSS_SCN", 16, 1);
    DWORD seed = cross_env("CROSS_SEED", 10, 0);
    BYTE *eb;
    WORD *ev;
    int i;

    cross_start();
    cross_clock(1000);

    for (i = 0; i < 5; i++)
        x_name_load_default((WORD *)(X_STATE + 0xB4 + 12 * i), i);
    x_buf_clear_show(X_HANDLE(g_front_buffer));
    x_fill_buffer(X_HANDLE(g_back_buffer));
    x_pal_set_black();
    if (seed)
        for (i = 0; i < 0x80; i++)
            X_STATE[0x120 + i] = (BYTE)cross_random(cross_random(4) ? 4 : 60);
    X_WORD(g_script_num) = 0xFFFF;
    x_script_load(scn, 1);
    eb = (BYTE *)x_mem_lock(X_HANDLE(g_event_data));
    ev = (WORD *)eb;
    X_WORD(g_script_pos) = ev[0] >= 2 && eb[ev[1]] == 0x20 ? ev[2] : ev[1];
    x_mem_unlock(X_HANDLE(g_event_data));
    x_pal_fade_from_black(1);
    cross_on = 1;
    if (getenv("CROSS_CALLS"))
        cross_run_calls(getenv("CROSS_CALLS"));
    while (X_WORD(g_script_stop) != 1) {
        X_WORD(g_game_mode) = 4;
        X_WORD(g_script_stop) = 0;
        x_script_run();
    }
    cross_end("script ended");
}
