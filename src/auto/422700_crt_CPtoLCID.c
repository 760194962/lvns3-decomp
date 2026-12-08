/* crt_CPtoLCID @ 0x422700 -- MSVC 4.2 CRT static CPtoLCID (mbctype.c): map CJK code pages 932/936/949/950 to LCID */

unsigned int crt_CPtoLCID(unsigned int a0)
{
    switch (a0)
    {
    case 932:
        return 1041;
    case 933: case 934: case 935: case 937: case 938: case 939: case 940: case 941: case 942: case 943: case 944: case 945: case 946: case 947: case 948:
        return 0;
    case 936:
        return 2052;
    case 949:
        return 1042;
    case 950:
        return 0x404;
    default:
        return 0;
    }
}
