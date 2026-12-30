typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 copy : 8;
    u32 controller : 1;
    u32 slot : 4;
    u32 unk0_13 : 1;
    u32 unk0_14 : 4;
    u32 destination : 4;
    u32 unk0_22 : 10;
} SlotDepartureEvent;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u8 pad4[0x14 - 0x4];
    SlotDepartureEvent departure;
} Ov020Effect;

extern int func_ov020_021bdbe4(int copy);
extern int Card_IsMonster(int id);

int Ov020_CanActivateShinatoKingOfAHigherPlane(Ov020Effect *effect) {
    if (effect->event == 0x16) {
        SlotDepartureEvent *details = &effect->departure;

        if (details->controller == effect->player) {
            return 0;
        }
        if (details->unk0_13 == 0) {
            return 0;
        }
        if (details->destination != 0xe) {
            return 0;
        }
        return Card_IsMonster(func_ov020_021bdbe4(details->copy)) != 0;
    }
    return 0;
}
