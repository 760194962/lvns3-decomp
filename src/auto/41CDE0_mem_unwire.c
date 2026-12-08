/* mem_unwire @ 0x41CDE0 -- GlobalUnWire wrapper */
void mem_unwire(HGLOBAL a0)
{
    GlobalUnWire(a0);
    return;
}
