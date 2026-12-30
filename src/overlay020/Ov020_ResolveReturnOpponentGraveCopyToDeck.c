typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 copy;
    u8 pad1[3];
} UnkDeparture;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 4;
    u8 pad4[0x14 - 0x4];
    UnkDeparture departure;
} Ov020Effect;

extern int Ov020_FindInGrave(int player, int idx);
extern void Ov020_QueueMoveCopyGraveToDeck(int player, int copy, int flag);

int Ov020_ResolveReturnOpponentGraveCopyToDeck(Ov020Effect *effect) {
    if (effect->event == 0x16) {
        UnkDeparture *details = &effect->departure;

        if (Ov020_FindInGrave(1 - effect->player, details->copy) >= 0) {
            Ov020_QueueMoveCopyGraveToDeck(1 - effect->player, details->copy, 1);
        }
    }
    return 0;
}
