typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x300];
    u32 unk300_0 : 9;
    u32 unk300_9 : 1;
    u32 unk300_10 : 5;
    u32 unk300_15 : 1;
    u32 unk300_16 : 1;
    u32 unk300_17 : 1;
    u32 unk300_18 : 1;
    u32 unk300_19 : 1;
    u32 unk300_20 : 12;
} Unk_0227ff30;

extern Unk_0227ff30 data_ov020_0227ff30;
extern int func_ov020_02238b0c(void);
extern int func_ov020_02238a20(void);
extern int func_ov020_0221f798(void);
extern int func_ov020_0223894c(void);

int func_ov020_02238858(void) {
    if (data_ov020_0227ff30.unk300_17) {
        if (func_ov020_02238b0c() != 0) {
            data_ov020_0227ff30.unk300_17 = 0;
        }
        return 1;
    }
    if (data_ov020_0227ff30.unk300_15) {
        if (func_ov020_02238a20() != 0) {
            data_ov020_0227ff30.unk300_15 = 0;
        }
        return 1;
    }
    if (data_ov020_0227ff30.unk300_9) {
        if (func_ov020_0221f798() != 0) {
            data_ov020_0227ff30.unk300_9 = 0;
        }
        return 1;
    }
    if (data_ov020_0227ff30.unk300_19) {
        if (func_ov020_0223894c() != 0) {
            data_ov020_0227ff30.unk300_19 = 0;
        }
        return 1;
    }
    return 0;
}
