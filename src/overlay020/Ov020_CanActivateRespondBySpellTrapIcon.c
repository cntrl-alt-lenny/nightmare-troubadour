typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 unk2;
} Ov020Effect;

extern u32 Card_GetType(int id);
extern u32 Card_GetIcon(int id);

int Ov020_CanActivateRespondBySpellTrapIcon(Ov020Effect *effect, Ov020Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    switch (effect->id) {
    case 0x134f:
        if (Card_GetType(previous->id) == 0x16 && Card_GetIcon(previous->id) == 2) {
            return 1;
        }
        return 0;
    case 0x1350:
        if (Card_GetType(previous->id) == 0x16 && Card_GetIcon(previous->id) == 4) {
            return 1;
        }
        return 0;
    case 0x1351:
        if (Card_GetType(previous->id) == 0x17 && Card_GetIcon(previous->id) == 4) {
            return 1;
        }
        return 0;
    }
    return 0;
}
