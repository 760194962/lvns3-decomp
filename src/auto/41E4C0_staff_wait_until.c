/* staff_wait_until @ 0x41E4C0 -- wait until g_staff_clock + ms, pumping messages (unskippable); returns 0 */
extern unsigned int g_staff_clock;

unsigned int staff_wait_until(unsigned int a0)
{
    unsigned int count;  // eax

    input_clear();
    do
    {
        pump_messages();
        count = GetTickCount();
    } while (g_staff_clock + a0 > count);
    return 0;
}
