typedef struct {
    short id;
    unsigned char unk2;
    unsigned char unk3;
    unsigned char unk4;
    unsigned char unk5;
    unsigned short flags;
} Unk_0206afd0;

typedef struct {
    char pad0[0x10];
    int unk10;
} Ov020View;

extern Unk_0206afd0 *func_ov020_02272c34(void *unused, int id, int allowFallback);
extern int sprintf(char *dst, const char *fmt, ...);
extern unsigned char *strcat(unsigned char *dst, const unsigned char *src);

extern const int data_ov020_0227f564[3];
extern const int data_ov020_0227f570[4];
extern const int data_ov020_0227f580[4];
extern const char data_ov020_0227f694[];
extern const char data_ov020_0227f698[];
extern const char data_ov020_0227f69c[];
extern const unsigned char data_ov020_0227f6a4[];
extern const char data_ov020_0227f6a8[];
extern const char data_ov020_0227f6ac[];
extern const char data_ov020_0227f6b4[];
extern const char data_ov020_0227f6b8[];
extern const char data_ov020_0227f6bc[];
extern const char data_ov020_0227f6c4[];
extern const char data_ov020_0227f6c8[];
extern const char data_ov020_0227f6d0[];

int func_ov020_02272cb8(Ov020View *view, int cardId, int arg2, int arg3, char *dst) {
    char name[8];
    int first;
    Unk_0206afd0 *entry;
    int result = -1;

    entry = func_ov020_02272c34(view, cardId, 1);
    if (arg2 == 0 && (entry->flags & 1)) {
        first = 1;
    } else {
        first = 0;
    }
    if (arg2 != 0 || first != 0) {
        if (arg3 != 0) {
            if (entry->flags & 4) {
                if (view->unk10 % 40 == 0) {
                    sprintf(name, data_ov020_0227f694);
                    result = 0x100;
                }
            } else if (entry->flags & 0x10) {
                if (view->unk10 % 40 == 0) {
                    sprintf(name, data_ov020_0227f698);
                    result = view->unk10 / 40 % 2 + 0x100;
                }
            } else {
                int count = entry->unk2;

                if (count == 3) {
                    int frame = -1;

                    switch (cardId) {
                    case 0x12ac:
                        if (view->unk10 % 30 == 0) {
                            frame = data_ov020_0227f564[view->unk10 / 30 % 3];
                        }
                        break;
                    case 0x161c:
                        if (view->unk10 % 10 == 0) {
                            frame = data_ov020_0227f564[view->unk10 / 10 % 3];
                        }
                        break;
                    case 0x13e7:
                        if (view->unk10 % 20 == 0) {
                            frame = data_ov020_0227f580[view->unk10 / 20 % 4];
                        }
                        break;
                    default:
                        if (view->unk10 % 20 == 0) {
                            frame = data_ov020_0227f570[view->unk10 / 20 % 4];
                        }
                        break;
                    }
                    if (frame >= 0) {
                        if (first != 0 && (entry->flags & 2)) {
                            frame = 0;
                        }
                        sprintf(name, data_ov020_0227f69c, frame + 1);
                        if (frame == 0 && (entry->flags & 2)) {
                            strcat((unsigned char *)name, data_ov020_0227f6a4);
                        }
                        result = 0;
                    }
                } else if (view->unk10 % 40 == 0) {
                    int frame = view->unk10 / 40 % count;

                    if (first != 0 && (entry->flags & 2)) {
                        frame = 0;
                    }
                    sprintf(name, data_ov020_0227f69c, (count == 1) ? frame : frame + 1);
                    if (frame == 0 && (entry->flags & 2)) {
                        strcat((unsigned char *)name, data_ov020_0227f6a4);
                    }
                    result = 0;
                }
            }
        } else {
            int flags = entry->flags;

            if (flags & 4) {
                if (view->unk10 % 40 == 0) {
                    sprintf(name, data_ov020_0227f694);
                    result = 0x101;
                }
            } else if (flags & 0x20) {
                if (view->unk10 % 40 == 0) {
                    sprintf(name, data_ov020_0227f6a8);
                    result = view->unk10 / 40 % 2 + 0x100;
                }
            } else {
                int count = entry->unk3;

                if (count == 3) {
                    int frame = -1;

                    switch (cardId) {
                    case 0x12ac:
                        if (view->unk10 % 30 == 0) {
                            frame = data_ov020_0227f564[view->unk10 / 30 % 3];
                        }
                        break;
                    case 0x161c:
                        if (view->unk10 % 10 == 0) {
                            frame = data_ov020_0227f564[view->unk10 / 10 % 3];
                        }
                        break;
                    case 0x13e7:
                        if (view->unk10 % 20 == 0) {
                            frame = data_ov020_0227f580[view->unk10 / 20 % 4];
                        }
                        break;
                    default:
                        if (view->unk10 % 20 == 0) {
                            frame = data_ov020_0227f570[view->unk10 / 20 % 4];
                        }
                        break;
                    }
                    if (frame >= 0) {
                        if (first != 0 && (flags & 2)) {
                            frame = 0;
                        }
                        sprintf(name, data_ov020_0227f6ac, frame + 1);
                        if (frame == 0 && (entry->flags & 2)) {
                            strcat((unsigned char *)name, data_ov020_0227f6a4);
                        }
                        result = 0;
                    }
                } else if (view->unk10 % 40 == 0) {
                    int frame = view->unk10 / 40 % count;

                    if (first != 0 && (flags & 2)) {
                        frame = 0;
                    }
                    sprintf(name, data_ov020_0227f6ac, (count == 1) ? frame : frame + 1);
                    if (frame == 0 && (entry->flags & 2)) {
                        strcat((unsigned char *)name, data_ov020_0227f6a4);
                    }
                    result = 0;
                }
            }
        }
    } else {
        if (arg3 != 0) {
            if (entry->flags & 8) {
                if (view->unk10 % 40 == 0) {
                    sprintf(name, data_ov020_0227f6b4);
                    result = 0x100;
                }
            } else if (entry->flags & 0x40) {
                if (view->unk10 % 40 == 0) {
                    sprintf(name, data_ov020_0227f6b8);
                    result = view->unk10 / 40 % 2 + 0x100;
                }
            } else {
                int count = entry->unk4;

                if (count == 3) {
                    if (view->unk10 % 20 == 0) {
                        sprintf(name, data_ov020_0227f6bc, data_ov020_0227f570[view->unk10 / 20 % 4] + 1);
                        result = 0;
                    }
                } else if (view->unk10 % 40 == 0) {
                    int frame = view->unk10 / 40 % count;

                    sprintf(name, data_ov020_0227f6bc, (count == 1) ? frame : frame + 1);
                    result = 0;
                }
            }
        } else {
            if (entry->flags & 8) {
                if (view->unk10 % 40 == 0) {
                    sprintf(name, data_ov020_0227f6b4);
                    result = 0x101;
                }
            } else if (entry->flags & 0x80) {
                if (view->unk10 % 40 == 0) {
                    sprintf(name, data_ov020_0227f6c4);
                    result = view->unk10 / 40 % 2 + 0x100;
                }
            } else {
                int count = entry->unk5;

                if (count == 3) {
                    if (view->unk10 % 20 == 0) {
                        sprintf(name, data_ov020_0227f6c8, data_ov020_0227f570[view->unk10 / 20 % 4] + 1);
                        result = 0;
                    }
                } else if (view->unk10 % 40 == 0) {
                    int frame = view->unk10 / 40 % count;

                    sprintf(name, data_ov020_0227f6c8, (count == 1) ? frame : frame + 1);
                    result = 0;
                }
            }
        }
    }
    if (result >= 0) {
        sprintf(dst, data_ov020_0227f6d0, entry->id, name);
    }
    return result;
}
