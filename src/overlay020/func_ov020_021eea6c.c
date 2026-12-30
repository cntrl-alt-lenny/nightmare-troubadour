typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 event : 6;
    u16 unk2_12 : 2;
    u16 swapPlayer : 1;
    u16 unk2_15 : 1;
    u16 unk4_0 : 5;
    u16 copy : 8;
    u16 unk4_13 : 3;
    u16 unk6;
    u32 unk8[3];
    u32 value;
} Ov020Effect;

typedef struct {
    char pad0[0x4c8];
    u32 eventCount;
    char pad4cc[4];
    u8 events[0x20];
    u32 details[0x20];
} UnkState;

extern UnkState data_ov020_02280274;

int func_ov020_021eea6c(Ov020Effect *effect) {
    u32 i;
    u32 value;

    switch (effect->event) {
    case 6: case 7: case 8: case 11: case 12: case 22:
    case 25: case 26: case 27:
        value = effect->value & 0xff;
        break;
    case 28: case 29: case 30:
        break;
    default:
        return 0;
    }
    for (i = 0; i < data_ov020_02280274.eventCount; i++) {
        switch (effect->event) {
        case 6: case 7: case 8: case 11: case 12: case 22:
        case 25: case 26: case 27:
            if (effect->event == data_ov020_02280274.events[i] &&
                value == (data_ov020_02280274.details[i] & 0xff)) {
                return 0;
            }
            break;
        case 28: case 29: case 30:
            switch (data_ov020_02280274.events[i]) {
            case 28: case 29: case 30:
                return 0;
            }
            break;
        }
    }
    return 1;
}
