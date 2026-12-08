/* handle_free @ 0x403500 -- if *a0 non-zero, mem_unlock, mem_free, and zero *a0 */
void handle_free(int *a0)
{
    if (*a0)
    {
        mem_unlock(*a0);
        mem_free(*a0);
        *a0 = 0;
    }
    return;
}
