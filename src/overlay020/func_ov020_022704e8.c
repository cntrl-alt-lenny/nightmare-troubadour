typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    int unk0;
    int unk4;
} Unk_02283560;

typedef struct {
    int unk0;
    int unk4;
} Unk_02284280;

typedef struct {
    int unk0;
    int unk4;
} Unk_be4;

typedef struct {
    char pad0[0xbbc];
    int unkbbc;
    unsigned int unkbc0;
    int unkbc4;
    int unkbc8;
    int unkbcc;
    char padbd0[0xbe4 - 0xbd0];
    Unk_be4 unkbe4;
    char padbec[0xc24 - 0xbec];
    int unkc24;
} Ov020Animation;

struct SoundEntry;

extern Unk_02283560 data_ov020_02283560;
extern Unk_02284280 data_ov020_02284280[16];

extern void *func_ov020_022761e8(Unk_02284280 *slots, int id, int value, Unk_be4 *position, int arg4);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int clamp(int value, int low, int high) {
    if (value > high) {
        return high;
    }
    if (value < low) {
        return low;
    }
    return value;
}

static inline u16 pack(int high, int low) {
    u8 a = high;
    u8 b = low;

    return (a << 8) | b;
}

static inline int contains(Unk_02284280 *slots, int id) {
    int i;

    for (i = 0; i < 16; i++, slots++) {
        if (slots->unk0 != 0 && slots->unk4 == id) {
            return 1;
        }
    }
    return 0;
}

int func_ov020_022704e8(Ov020Animation *self) {
    switch (self->unkbc8) {
    case 0: {
        u16 lo;
        int decrease;
        int magnitude;
        int total;
        Unk_02284280 *slots;

        if (self->unkbcc < 15) {
            break;
        }
        lo = self->unkbc0;
        magnitude = lo & 0xff;
        decrease = (lo >> 8) & 0xff;
        total = (u16)(self->unkbc0 >> 16);
        magnitude = clamp(magnitude, 0, 99);
        total = clamp(total, 0, 99);
        slots = data_ov020_02284280;
        if (decrease != 0) {
            magnitude += 100;
        }
        func_ov020_022761e8(slots, 15, pack(total, magnitude), &self->unkbe4, 0);
        data_ov020_02283560.unk4 = 0;
        self->unkbc8 = 1;
        self->unkbcc = 0;
        break;
    }
    case 1: {
        Unk_02284280 *slots = data_ov020_02284280;

        if ((((u16)self->unkbc0 >> 8) & 0xff) != 0) {
            if (self->unkbcc == 57) {
                Sound_PlayEffect(0x62, -1, 0, 1);
            }
        } else {
            if (self->unkbcc == 72) {
                Sound_PlayEffect(0x63, -1, 0, 1);
            }
        }
        if (!contains(slots, 15)) {
            self->unkbc8 = 2;
            self->unkbcc = 0;
        }
        break;
    }
    case 2:
        data_ov020_02283560.unk4 = 1;
        self->unkc24 = 12;
        self->unkbbc = 0;
        return 0;
    }
    self->unkbcc += 1;
    return 1;
}
