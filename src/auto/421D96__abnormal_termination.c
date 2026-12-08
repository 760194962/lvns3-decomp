/* _abnormal_termination @ 0x421D96 -- MSVC 4.2 CRT SEH (exsup.asm): returns 1 if current __finally is executing due to unwind */
typedef struct st_421d96_0 {
    char padding_0[12];
    unsigned int field_c;
} st_421d96_0;

typedef struct st_421d96_1 {
    char padding_0[4];
    unsigned int field_4;
    unsigned int field_8;
    struct st_421d96_0 *field_c;
} st_421d96_1;

unsigned int _abnormal_termination(void)
{
    unsigned int v1;  // eax
    st_421d96_1 *v2;  // ecx

    v1 = 0;
    v2 = NtGetCurrentTeb()->Reserved1[0];
    if (v2->field_4 == _unwind_handler && v2->field_8 == v2->field_c->field_c)
        v1 = 1;
    return v1;
}
