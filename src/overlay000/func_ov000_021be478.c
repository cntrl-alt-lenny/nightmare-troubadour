typedef unsigned short u16;

extern int Card_GetDefence(int id);
extern int Card_IsMonster(int id);

int func_ov000_021be478(const u16 *a, const u16 *b) {
    return -(Card_GetDefence(*a) + Card_IsMonster(*a)) + (Card_GetDefence(*b) + Card_IsMonster(*b));
}
