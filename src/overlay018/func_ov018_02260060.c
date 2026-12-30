extern char *GameText_Get(int id);

char *func_ov018_02260060(int index)
{
    return GameText_Get(index + 0x104);
}
