typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 copy : 8;
    u32 controller : 1;
    u32 slot : 4;
    u32 unk0_13 : 1;
    u32 countsAsDestroyed : 1;
    u32 unk0_15 : 3;
    u32 destination : 4;
    u32 skipCheck : 1;
    u32 unk0_23 : 9;
} SlotDepartureEvent;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u8 pad4[0x14 - 0x4];
    SlotDepartureEvent departure;
} Ov020Effect;

typedef struct {
    int unk0;
    u8 pad4[0x7cc - 0x4];
} Unk_Player;

extern Unk_Player data_ov020_0228105c[];
extern int Ov020_CanActivateSpecialSummonWithFreeZone(Ov020Effect *effect, Ov020Effect *unusedContext);
extern int func_ov020_021bdbe4(int copy);
extern int Card_IsToken(int id);
extern int Card_IsMonster(int id);

int Ov020_CanActivateRopeOfSpirit(Ov020Effect *effect, Ov020Effect *context) {
    if (Ov020_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if (data_ov020_0228105c[effect->player & 1].unk0 == 0) {
        return 0;
    }
    if (effect->event == 0x1b) {
        SlotDepartureEvent *details = &effect->departure;

        if (details->controller == effect->player && details->slot <= 4 &&
                details->skipCheck == 0 && details->countsAsDestroyed != 0 &&
                details->destination == 0xe) {
            int id = func_ov020_021bdbe4(details->copy);

            if (Card_IsToken(id) != 0) {
                return 0;
            }
            return Card_IsMonster(id) != 0;
        }
    }
    return 0;
}
