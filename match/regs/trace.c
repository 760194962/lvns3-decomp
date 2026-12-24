/* Stands in for C2.EXE in a private copy of the compiler: starts the real one (C2R.EXE)
 * as a debugger and logs values at a few addresses. regs.py builds and drives it.
 *
 * REGS_POINTS  file with one line per address:  <hex address> <item> <item> ...
 * REGS_LOG     the log: per hit one line with the address and the items' values
 *
 * An item is a register or a hex address, then any number of +off (add, read) and
 * >off (add, read again), all hex:  esi+4>10  is  *(*(esi + 4) + 0x10).
 * A leading w keeps 16 bits, a leading $ prints the string at the value, and @T
 * lists the table of live ranges with their neighbours.
 * Without the two variables it only passes the call on. */
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CODE     0x401000           /* .text of C2.EXE 4.2 */
#define CODE_END 0x479000
#define TABLE    0x486f20           /* 3 x 32 chains of live ranges */

typedef struct { DWORD addr; BYTE old; char items[400]; } Point;

static Point points[32], *at[CODE_END - CODE];
static int count;
static HANDLE proc;

static DWORD rd(DWORD a)
{
    DWORD v = 0;
    ReadProcessMemory(proc, (void *)(uintptr_t)a, &v, 4, 0);
    return v;
}

static void poke(DWORD a, BYTE b)
{
    WriteProcessMemory(proc, (void *)(uintptr_t)a, &b, 1, 0);
    FlushInstructionCache(proc, (void *)(uintptr_t)a, 1);
}

static void put_table(FILE *f)
{
    for (int b = 0; b < 96; b++)
        for (DWORD n = rd(TABLE + 4 * b); n; n = rd(n)) {
            fprintf(f, "\nN %d %lx", b, n);
            for (int j = 1; j < 11; j++)
                fprintf(f, " %lx", rd(n + 4 * j));
            fprintf(f, " :");
            for (DWORD l = rd(n + 8); l; l = rd(l))
                fprintf(f, " %lx", rd(l + 4));
        }
}

static void put_item(FILE *f, const char *t, const WOW64_CONTEXT *x)
{
    static const char names[8][4] = { "eax", "ebx", "ecx", "edx", "esi", "edi", "ebp", "esp" };
    const DWORD regs[8] = { x->Eax, x->Ebx, x->Ecx, x->Edx, x->Esi, x->Edi, x->Ebp, x->Esp };
    int wide = *t != 'w', text = *t == '$', i;
    char *e;
    DWORD v;

    if (!wide || text)
        t++;
    for (i = 0; i < 8 && strncmp(t, names[i], 3); i++)
        ;
    if (i < 8) {
        v = regs[i];
        t += 3;
    } else {
        v = strtoul(t, &e, 16);
        t = e;
    }
    while (*t) {
        v = rd(v + strtoul(t + 1, &e, 16));
        t = e;
    }
    if (text) {
        char s[128] = "";
        ReadProcessMemory(proc, (void *)(uintptr_t)v, s, sizeof s - 1, 0);
        for (i = 0; s[i] > ' ' && s[i] < 127; i++)
            ;
        s[i] = 0;
        fprintf(f, " %s", i ? s : "?");
    } else
        fprintf(f, " %lx", wide ? v : v & 0xffff);
}

static void hit(FILE *f, const Point *p, const WOW64_CONTEXT *x)
{
    char s[sizeof p->items];

    fprintf(f, "%lx", p->addr);
    strcpy(s, p->items);
    for (char *t = strtok(s, " \r\n"); t; t = strtok(NULL, " \r\n"))
        if (!strcmp(t, "@T"))
            put_table(f);
        else
            put_item(f, t, x);
    fputc('\n', f);
}

int main(void)
{
    char self[MAX_PATH], cmd[32768], line[512], *args = GetCommandLineA();
    const char *points_path = getenv("REGS_POINTS"), *log_path = getenv("REGS_LOG");
    int debug = points_path && log_path;
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    DEBUG_EVENT e;
    DWORD code = 99, old;
    Point *step = NULL;
    FILE *f, *g;

    GetModuleFileNameA(0, self, MAX_PATH);
    strcpy(strrchr(self, '\\') + 1, "C2R.EXE");
    if (*args == '"')
        args = strchr(args + 1, '"') + 1;
    else
        while (*args && *args != ' ')
            args++;
    snprintf(cmd, sizeof cmd, "\"%s\"%s", self, args);
    GetStartupInfoA(&si);               /* the pipes and handles of CL.EXE */
    if (!CreateProcessA(self, cmd, 0, 0, TRUE, debug ? DEBUG_ONLY_THIS_PROCESS : 0, 0, 0, &si, &pi))
        return 99;
    if (!debug) {
        WaitForSingleObject(pi.hProcess, INFINITE);
        GetExitCodeProcess(pi.hProcess, &code);
        return code;
    }

    proc = pi.hProcess;
    g = fopen(points_path, "r");
    f = fopen(log_path, "wb");
    if (!f || !g) {
        TerminateProcess(proc, 99);
        return 99;
    }
    setvbuf(f, 0, _IOFBF, 1 << 20);
    while (count < 32 && fgets(line, sizeof line, g)) {
        Point *p = &points[count];
        if (sscanf(line, "%lx %399[^\r\n]", &p->addr, p->items) >= 1 && p->addr >= CODE && p->addr < CODE_END) {
            at[p->addr - CODE] = p;
            count++;
        }
    }
    fclose(g);

    while (WaitForDebugEvent(&e, INFINITE)) {
        DWORD cont = DBG_CONTINUE;

        if (e.dwDebugEventCode == CREATE_PROCESS_DEBUG_EVENT) {
            if (e.u.CreateProcessInfo.hFile)
                CloseHandle(e.u.CreateProcessInfo.hFile);
            VirtualProtectEx(proc, (void *)CODE, CODE_END - CODE, PAGE_EXECUTE_READWRITE, &old);
            for (int i = 0; i < count; i++) {
                points[i].old = (BYTE)rd(points[i].addr);
                poke(points[i].addr, 0xcc);
            }
        } else if (e.dwDebugEventCode == LOAD_DLL_DEBUG_EVENT) {
            if (e.u.LoadDll.hFile)
                CloseHandle(e.u.LoadDll.hFile);
        } else if (e.dwDebugEventCode == EXIT_PROCESS_DEBUG_EVENT) {
            code = e.u.ExitProcess.dwExitCode;
            ContinueDebugEvent(e.dwProcessId, e.dwThreadId, cont);
            break;
        } else if (e.dwDebugEventCode == EXCEPTION_DEBUG_EVENT) {
            DWORD c = e.u.Exception.ExceptionRecord.ExceptionCode;
            DWORD a = (DWORD)(uintptr_t)e.u.Exception.ExceptionRecord.ExceptionAddress;

            if (c == 0x4000001E || c == EXCEPTION_SINGLE_STEP) {
                if (step)                       /* past the instruction: arm it again */
                    poke(step->addr, 0xcc);
                step = NULL;
            } else if (c == 0x4000001F || c == EXCEPTION_BREAKPOINT) {
                if (a >= CODE && a < CODE_END && at[a - CODE]) {
                    WOW64_CONTEXT x;
                    x.ContextFlags = WOW64_CONTEXT_FULL;
                    Wow64GetThreadContext(pi.hThread, &x);
                    step = at[a - CODE];
                    hit(f, step, &x);
                    poke(a, step->old);
                    x.Eip = a;
                    x.EFlags |= 0x100;
                    Wow64SetThreadContext(pi.hThread, &x);
                }                               /* else: the loader's own */
            } else
                cont = DBG_EXCEPTION_NOT_HANDLED;
        }
        ContinueDebugEvent(e.dwProcessId, e.dwThreadId, cont);
    }
    fclose(f);
    return code;
}
