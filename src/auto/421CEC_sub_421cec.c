/* sub_421cec @ 0x421CEC */
typedef struct EXCEPTION_RECORD {
    int ExceptionCode;
    unsigned int ExceptionFlags;
    struct EXCEPTION_RECORD *ExceptionRecord;
    void* ExceptionAddress;
    unsigned int NumberParameters;
    UIntPtr ExceptionInformation[15];
} EXCEPTION_RECORD;

void sub_421cec(void* a0)
{
    void* v0;  // [bp-0x20]
    char *v1;  // [bp-0x14]
    char v2;  // [bp-0x4]

    v1 = &v2;
    RtlUnwind(a0, v0, NULL, NULL);
    return;
}
