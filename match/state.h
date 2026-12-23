/* Saved game state at 0x434C40. The original keeps these in one structure:
 * loops over two of its arrays only compile to the same code that way. */
typedef struct {
    WORD script, msg;
} HistEntry;

typedef struct {
    BYTE  key[0xB4];
    WORD  names[5][6];          /* 0x434CF4 */
    BYTE  weather;              /* 0x434D30 */
    BYTE  pad0;
    WORD  chr_order[6];         /* 0x434D32 */
    WORD  script_pos;           /* 0x434D3E */
    WORD  script_num;           /* 0x434D40 */
    BYTE  cd_current;           /* 0x434D42 */
    BYTE  se_current;
    BYTE  se_state;
    BYTE  pad1;
    WORD  se_loops;
    WORD  se_param;             /* 0x434D48 */
    BYTE  bg_shown;             /* 0x434D4A */
    BYTE  bg_stored;
    BYTE  cg_v;
    BYTE  cg_h;
    WORD  chr_id[6];            /* 0x434D4E */
    BYTE  color_filter;         /* 0x434D5A */
    BYTE  pad2;
    DWORD checksum;             /* 0x434D5C */
    BYTE  vars[222];            /* 0x434D60 */
    BYTE  seen[512];            /* 0x434E3E */
    WORD  hist_count;           /* 0x43503E */
    WORD  hist_pos;
    HistEntry hist[2000];       /* 0x435042 */
    BYTE  tail[2];
} GameState;

extern GameState g_state;
