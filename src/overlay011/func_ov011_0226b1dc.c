typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u8 pad0[0xbfc];
    u32 unkbfc_0 : 4;
    u32 unkbfc_4 : 4;
    u32 unkbfd : 8;
    u32 unkbfe : 8;
    u32 unkbff : 8;
    u32 unkc00_0 : 17;
    u32 unkc00_17 : 4;
} Ov011_0227da00;

extern Ov011_0227da00 data_ov011_0227da00;

void func_ov011_0226b1dc(void) {
    data_ov011_0227da00.unkbfd = 1;
    data_ov011_0227da00.unkbfc_0 = 0;
    data_ov011_0227da00.unkbfc_4 = 15;
    data_ov011_0227da00.unkbff = 0;
    data_ov011_0227da00.unkbfe = 0;
}
