typedef unsigned int u32;

extern u32 Card_GetLevel(int id);

/* The original compares the level as a signed value. */
int Card_IsMonster(int id) {
    return (int)Card_GetLevel(id) > 0;
}
