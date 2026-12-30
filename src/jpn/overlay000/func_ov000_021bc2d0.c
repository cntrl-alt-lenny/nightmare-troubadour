typedef unsigned short u16;

extern int Card_GetDefence(int id);
extern int Card_IsMonster(int id);

int func_ov000_021bc2d0(const void *left, const void *right) {
    const u16 *a = left;
    const u16 *b = right;

    return -(Card_GetDefence(*a) + Card_IsMonster(*a)) + (Card_GetDefence(*b) + Card_IsMonster(*b));
}
