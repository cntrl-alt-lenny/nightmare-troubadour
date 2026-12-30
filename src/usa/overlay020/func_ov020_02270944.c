#include "../game/ov020_shared.h"

typedef struct {
    char pad0[0x10];
    int unk10;
} Ov020View;

extern Ov020_02276474 *func_ov020_022708c0(void *unused, int id, int allowFallback);
extern int sprintf(char *dst, const char *fmt, ...);
extern char *strcat(char *dst, const char *src);

extern const int data_ov020_0227d18c[3];
extern const int data_ov020_0227d198[4];
extern const int data_ov020_0227d1a8[4];
extern const char data_ov020_0227d2bc[];
extern const char data_ov020_0227d2c0[];
extern const char data_ov020_0227d2c4[];
extern const char data_ov020_0227d2cc[];
extern const char data_ov020_0227d2d0[];
extern const char data_ov020_0227d2d4[];
extern const char data_ov020_0227d2dc[];
extern const char data_ov020_0227d2e0[];
extern const char data_ov020_0227d2e4[];
extern const char data_ov020_0227d2ec[];
extern const char data_ov020_0227d2f0[];
extern const char data_ov020_0227d2f8[];

int func_ov020_02270944(Ov020View *view, int cardId, int arg2, int arg3, char *dst) {
    char name[8];
    int first;
    Ov020_02276474 *entry;
    int result = -1;

    entry = func_ov020_022708c0(view, cardId, 1);
    if (arg2 == 0 && (entry->flags & 1)) {
        first = 1;
    } else {
        first = 0;
    }
    if (arg2 != 0 || first != 0) {
        if (arg3 != 0) {
            if (entry->flags & 4) {
                if (view->unk10 % 40 == 0) {
                    sprintf(name, data_ov020_0227d2bc);
                    result = 0x100;
                }
            } else if (entry->flags & 0x10) {
                if (view->unk10 % 40 == 0) {
                    sprintf(name, data_ov020_0227d2c0);
                    result = view->unk10 / 40 % 2 + 0x100;
                }
            } else {
                int count = entry->unk2;

                if (count == 3) {
                    int frame = -1;

                    switch (cardId) {
                    case 0x12ac:
                        if (view->unk10 % 30 == 0) {
                            frame = data_ov020_0227d18c[view->unk10 / 30 % 3];
                        }
                        break;
                    case 0x161c:
                        if (view->unk10 % 10 == 0) {
                            frame = data_ov020_0227d18c[view->unk10 / 10 % 3];
                        }
                        break;
                    case 0x13e7:
                        if (view->unk10 % 20 == 0) {
                            frame = data_ov020_0227d1a8[view->unk10 / 20 % 4];
                        }
                        break;
                    default:
                        if (view->unk10 % 20 == 0) {
                            frame = data_ov020_0227d198[view->unk10 / 20 % 4];
                        }
                        break;
                    }
                    if (frame >= 0) {
                        if (first != 0 && (entry->flags & 2)) {
                            frame = 0;
                        }
                        sprintf(name, data_ov020_0227d2c4, frame + 1);
                        if (frame == 0 && (entry->flags & 2)) {
                            strcat(name, data_ov020_0227d2cc);
                        }
                        result = 0;
                    }
                } else if (view->unk10 % 40 == 0) {
                    int frame = view->unk10 / 40 % count;

                    if (first != 0 && (entry->flags & 2)) {
                        frame = 0;
                    }
                    sprintf(name, data_ov020_0227d2c4, (count == 1) ? frame : frame + 1);
                    if (frame == 0 && (entry->flags & 2)) {
                        strcat(name, data_ov020_0227d2cc);
                    }
                    result = 0;
                }
            }
        } else {
            int flags = entry->flags;

            if (flags & 4) {
                if (view->unk10 % 40 == 0) {
                    sprintf(name, data_ov020_0227d2bc);
                    result = 0x101;
                }
            } else if (flags & 0x20) {
                if (view->unk10 % 40 == 0) {
                    sprintf(name, data_ov020_0227d2d0);
                    result = view->unk10 / 40 % 2 + 0x100;
                }
            } else {
                int count = entry->unk3;

                if (count == 3) {
                    int frame = -1;

                    switch (cardId) {
                    case 0x12ac:
                        if (view->unk10 % 30 == 0) {
                            frame = data_ov020_0227d18c[view->unk10 / 30 % 3];
                        }
                        break;
                    case 0x161c:
                        if (view->unk10 % 10 == 0) {
                            frame = data_ov020_0227d18c[view->unk10 / 10 % 3];
                        }
                        break;
                    case 0x13e7:
                        if (view->unk10 % 20 == 0) {
                            frame = data_ov020_0227d1a8[view->unk10 / 20 % 4];
                        }
                        break;
                    default:
                        if (view->unk10 % 20 == 0) {
                            frame = data_ov020_0227d198[view->unk10 / 20 % 4];
                        }
                        break;
                    }
                    if (frame >= 0) {
                        if (first != 0 && (flags & 2)) {
                            frame = 0;
                        }
                        sprintf(name, data_ov020_0227d2d4, frame + 1);
                        if (frame == 0 && (entry->flags & 2)) {
                            strcat(name, data_ov020_0227d2cc);
                        }
                        result = 0;
                    }
                } else if (view->unk10 % 40 == 0) {
                    int frame = view->unk10 / 40 % count;

                    if (first != 0 && (flags & 2)) {
                        frame = 0;
                    }
                    sprintf(name, data_ov020_0227d2d4, (count == 1) ? frame : frame + 1);
                    if (frame == 0 && (entry->flags & 2)) {
                        strcat(name, data_ov020_0227d2cc);
                    }
                    result = 0;
                }
            }
        }
    } else {
        if (arg3 != 0) {
            if (entry->flags & 8) {
                if (view->unk10 % 40 == 0) {
                    sprintf(name, data_ov020_0227d2dc);
                    result = 0x100;
                }
            } else if (entry->flags & 0x40) {
                if (view->unk10 % 40 == 0) {
                    sprintf(name, data_ov020_0227d2e0);
                    result = view->unk10 / 40 % 2 + 0x100;
                }
            } else {
                int count = entry->unk4;

                if (count == 3) {
                    if (view->unk10 % 20 == 0) {
                        sprintf(name, data_ov020_0227d2e4, data_ov020_0227d198[view->unk10 / 20 % 4] + 1);
                        result = 0;
                    }
                } else if (view->unk10 % 40 == 0) {
                    int frame = view->unk10 / 40 % count;

                    sprintf(name, data_ov020_0227d2e4, (count == 1) ? frame : frame + 1);
                    result = 0;
                }
            }
        } else {
            if (entry->flags & 8) {
                if (view->unk10 % 40 == 0) {
                    sprintf(name, data_ov020_0227d2dc);
                    result = 0x101;
                }
            } else if (entry->flags & 0x80) {
                if (view->unk10 % 40 == 0) {
                    sprintf(name, data_ov020_0227d2ec);
                    result = view->unk10 / 40 % 2 + 0x100;
                }
            } else {
                int count = entry->unk5;

                if (count == 3) {
                    if (view->unk10 % 20 == 0) {
                        sprintf(name, data_ov020_0227d2f0, data_ov020_0227d198[view->unk10 / 20 % 4] + 1);
                        result = 0;
                    }
                } else if (view->unk10 % 40 == 0) {
                    int frame = view->unk10 / 40 % count;

                    sprintf(name, data_ov020_0227d2f0, (count == 1) ? frame : frame + 1);
                    result = 0;
                }
            }
        }
    }
    if (result >= 0) {
        sprintf(dst, data_ov020_0227d2f8, entry->id, name);
    }
    return result;
}
