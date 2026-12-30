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
extern int func_0202745c(int id);
extern int func_ov000_021bc4ac(int order, int key, const u32 *cards, u32 *out, int count);

static inline int GetSortKey(int order, const u16 *card) {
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
        value = func_0202745c(*card);
        break;
    case 0:
    default:
        value = 0;
        break;
    }
    return value;
}

int func_ov000_021bbe00(int order, int key, const u32 *cards, u32 *out, int count) {
    int n = 0;
    int i;

    switch (order) {
    case 7:
        if (key == -1) {
            for (i = 0; i < count; i++) {
                if (GetSortKey(order, (const u16 *)&cards[i]) <= 6) {
                    out[n++] = cards[i];
                }
            }
        } else {
            n = func_ov000_021bc4ac(order, key, cards, out, count);
        }
        break;
    case 4:
        switch (key) {
        case 1:
            for (i = 0; i < count; i++) {
                if (GetSortKey(order, (const u16 *)&cards[i]) <= 4) {
                    out[n++] = cards[i];
                }
            }
            break;
        case 2:
            for (i = 0; i < count; i++) {
                int level = GetSortKey(order, (const u16 *)&cards[i]);
                if (level == 5 || level == 6) {
                    out[n++] = cards[i];
                }
            }
            break;
        case 3:
            for (i = 0; i < count; i++) {
                if (GetSortKey(order, (const u16 *)&cards[i]) >= 7) {
                    out[n++] = cards[i];
                }
            }
            break;
        }
        break;
    default:
        n = func_ov000_021bc4ac(order, key, cards, out, count);
        break;
    }
    return n;
}
