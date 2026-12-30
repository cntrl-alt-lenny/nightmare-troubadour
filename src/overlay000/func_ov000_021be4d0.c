typedef unsigned short u16;

extern int Card_GetAttack(int id);
extern int Card_IsMonster(int id);

int func_ov000_021be4d0(const void *left, const void *right) {
    const u16 *a = left;
    const u16 *b = right;

    return -(Card_GetAttack(*a) + Card_IsMonster(*a)) + (Card_GetAttack(*b) + Card_IsMonster(*b));
}
