typedef unsigned int u32;
typedef volatile unsigned int vu32;

#define REG_DB_DISPCNT (*(vu32 *)0x4001000)
#define REG_DB_BG2OFS (*(vu32 *)0x4001018)

typedef struct {
    int step;
    int unk4;
    char pad8[0x50];
    int unk58;
    char pad5c[0x3c];
    int unk98;
} Unk_ov021_022622e0;

extern Unk_ov021_022622e0 data_ov021_022622e0;

static inline u32 GetVisiblePlane(void) {
    return (REG_DB_DISPCNT & 0x1f00) >> 8;
}

static inline void SetVisiblePlane(u32 plane) {
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | (plane << 8);
}

void func_ov021_0225fc90(void) {
    Unk_ov021_022622e0 *work = &data_ov021_022622e0;

    switch (work->unk4) {
    case 0x12:
        if (work->unk58 < 0) {
            return;
        }
    case 7:
        REG_DB_BG2OFS = work->unk98++ & 0xff;
        SetVisiblePlane(GetVisiblePlane() | 4);
        return;
    case 0x16:
        return;
    default:
        SetVisiblePlane(GetVisiblePlane() & ~4);
        return;
    }
}
