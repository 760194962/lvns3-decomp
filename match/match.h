/* Shared declarations for the byte-matching sources (Visual C++ 4.2). */
#include <windows.h>
#include <stdlib.h>

extern WORD    g_skip;
extern WORD    g_input_flags;
extern RECT    g_dirty_rect;
extern HGLOBAL g_front_buffer;
extern HGLOBAL g_back_buffer;

void  pump_messages(void);
void *mem_lock(HGLOBAL h);
void  mem_unlock(HGLOBAL h);
