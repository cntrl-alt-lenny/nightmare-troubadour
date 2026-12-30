typedef struct {
    int unk0;
    int unk4;
    int unk8;
} Entry_020609a8;

typedef struct {
    char pad0[0xb6c];
    int unkb6c;
    int unkb70;
    char padb74[4];
    int unkb78;
    int unkb7c[2];
    char padb84[8];
    int unkb8c;
    char padb90[0x10];
    int unkba0[2];
    char padba8[0x64];
    int unkc0c;
    int unkc10;
    int unkc14;
    int unkc18;
    int unkc1c;
} SharedState;

/* Three views of one table: each member has its own symbol. */
extern Entry_020609a8 data_020609a8[];
extern Entry_020609a8 data_020609ac[];
extern Entry_020609a8 data_020609b0[];
extern SharedState gSharedState;

void func_02011f18(int index) {
    gSharedState.unkb8c = 0;
    gSharedState.unkba0[0] = data_020609a8[index].unk0;
    gSharedState.unkba0[1] = data_020609ac[index].unk0;
    gSharedState.unkc0c = data_020609b0[index].unk0;
    gSharedState.unkc10 = 0;
    gSharedState.unkc1c = 0;
    gSharedState.unkc14 = 1;
    gSharedState.unkc18 = 1;
    gSharedState.unkb70 = 1;
    gSharedState.unkb78 = 2;
    gSharedState.unkb7c[0] = 1;
    gSharedState.unkb7c[1] = 1;
    gSharedState.unkb6c = 9;
}
