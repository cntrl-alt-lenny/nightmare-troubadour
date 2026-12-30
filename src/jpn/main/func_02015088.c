#include "../game/main_shared.h"
extern Main_02019a88 *func_02019880(void);
extern int func_020187a0(void);
extern unsigned int func_ov000_021be784(void);
extern void func_02017e78(int arg0, int arg1);
extern void func_020187c0(int a);
extern void func_02017e54(void);
extern unsigned int func_020187d8(void);
extern unsigned int func_02017ea0(Main_020192dc *arg0);
extern void func_02017ec0(void);
extern void func_02019638(int a, unsigned int b);

void func_02015088(Main_020192dc *arg0) {
    Main_02019a88 *work = func_02019880();

    if (work->unk4b4 == 0 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 1;
            if (!work->unk488_0) {
                work->unk494_19 = 0;
            }
        } else if (work->unk4b8 == 1) {
            arg0->unk10_8 = 0x6a;
            work->unk494_19 = 1;
        }
    } else if (work->unk4b4 == 1 && work->unk480_24) {
        work->unk490_2 = 0;
        work->unk490_4 = 0;
        arg0->unk10_8 = 2;
    } else if (work->unk4b4 == 2 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 3;
        } else if (work->unk4b8 == 1) {
            if (func_020187a0() == 0x12) {
                arg0->unk10_8 = 4;
            }
        }
    } else if (work->unk4b4 == 3 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            if (func_ov000_021be784() == 0) {
                arg0->unk10_8 = 5;
                work->unk4ac = 0;
            } else {
                func_02017e78(2, 1);
                func_020187c0(0);
                func_02017e54();
            }
        } else if (work->unk4b8 == 1) {
            if (func_020187d8() == 0) {
                arg0->unk10_8 = 6;
                if (!work->unk488_0) {
                    func_020187c0(0);
                }
            } else {
                arg0->unk10_8 = 7;
                if (!work->unk488_0) {
                    func_02017e78(2, 2);
                    func_020187c0(0);
                }
            }
        }
    } else if (work->unk4b4 == 4 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 8;
            work->unk4ac = 0;
            work->unk494_14 = 0;
        } else if (work->unk4b8 == 1) {
            arg0->unk10_8 = 9;
        }
    } else if (work->unk4b4 == 5 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 3;
        }
        if (work->unk4b8 == 3 && func_020187a0() == 0x12) {
            arg0->unk10_8 = 4;
        } else if (work->unk4b8 == 2) {
            if (func_ov000_021be784() == 0) {
                arg0->unk10_8 = 0xa;
                work->unk4ac = 0;
            } else {
                func_02017e78(5, 3);
                func_020187c0(0);
                func_02017e54();
            }
        } else if (work->unk4b8 == 1) {
            if (func_020187d8() == 0) {
                arg0->unk10_8 = 0xb;
            } else {
                arg0->unk10_8 = 7;
                if (!work->unk488_0) {
                    func_02017e78(5, 4);
                    func_020187c0(0);
                }
            }
        }
    } else if (work->unk4b4 == 6 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 2;
        }
        if (work->unk4b8 == 2) {
            arg0->unk10_8 = 0xd;
            work->unk4ac = 0;
            work->unk494_14 = 0;
        } else if (work->unk4b8 == 1) {
            arg0->unk10_8 = 0xe;
        }
    } else if (work->unk4b4 == 7 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 3;
        }
        if (work->unk4b8 == 3 && func_020187a0() == 0x12) {
            arg0->unk10_8 = 4;
        } else if (work->unk4b8 == 2) {
            if (func_ov000_021be784() == 0) {
                arg0->unk10_8 = 0xf;
                work->unk4ac = 0;
            } else {
                func_02017e78(7, 3);
                func_020187c0(0);
            }
        } else if (work->unk4b8 == 1) {
            if (func_020187d8() == 0) {
                arg0->unk10_8 = 0x10;
            } else {
                arg0->unk10_8 = 7;
                if (!work->unk488_0) {
                    func_02017e78(7, 4);
                    func_020187c0(0);
                }
            }
        }
    } else if (work->unk4b4 == 8 && work->unk480_24) {
        if (work->unk4b8 == 0) {
            work->unk4b8 = 3;
        }
        if (work->unk4b8 == 3) {
            arg0->unk10_8 = 0x12;
        } else if (work->unk4b8 == 2) {
            arg0->unk10_8 = 0x75;
            work->unk494_4 = 1;
        } else if (work->unk4b8 == 1) {
            if (func_02017ea0(arg0) == 9) {
                arg0->unk10_8 = 0x67;
            }
        }
    } else if (work->unk4b4 == 9 && work->unk480_24) {
        arg0->unk10_8 = 0x13;
        func_02017ec0();
        work->unk494_5 = 1;
        if (!work->unk488_0) {
            work->unk494_19 = 0;
        }
        func_02019638(7, 1);
        func_02019638(8, 1);
        work->unk494_2 = 1;
    }
}
