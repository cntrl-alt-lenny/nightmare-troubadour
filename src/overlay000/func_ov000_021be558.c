typedef unsigned short u16;
typedef unsigned int u32;

extern u16 Card_GetSortOrder(int id);
extern int Card_GetAttack(int id);
extern int Card_IsMonster(int id);
extern int Card_GetDefence(int id);
extern u32 Card_GetType(int id);
extern u32 Card_GetAttribute(int id);
extern u32 Card_GetLevel(int id);
extern int Card_GetFrame(int id);
extern u32 Card_GetIcon(int id);
extern int func_02027604(int id);

int func_ov000_021be558(int order, int key, const u32 *cards, u32 *out, int count) {
    int found = 0;
    int i;

    for (i = 0; i < count; i++) {
        const u16 *card = (const u16 *)&cards[i];
        int value;

        switch (order) {
        case 1:
            value = Card_GetSortOrder(*card);
            break;
        case 2:
            value = Card_GetAttack(*card) + Card_IsMonster(*card);
            break;
        case 3:
            value = Card_GetDefence(*card) + Card_IsMonster(*card);
            break;
        case 6:
            value = Card_GetType(*card);
            break;
        case 5:
            value = Card_GetAttribute(*card);
            break;
        case 4:
            value = Card_GetLevel(*card);
            break;
        case 7:
            value = Card_GetFrame(*card);
            break;
        case 9:
            value = Card_GetIcon(*card);
            break;
        case 8:
            value = func_02027604(*card);
            break;
        case 0:
        default:
            value = 0;
            break;
        }
        if (key == value) {
            out[found++] = cards[i];
        }
    }
    return found;
}
