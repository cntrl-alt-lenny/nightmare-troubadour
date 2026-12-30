typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 unk0_14 : 8;
    u32 index : 7;
    u32 unk0_29 : 3;
} Ov020CardWord;

typedef struct {
    Ov020CardWord card;
    u32 pad4;
    int unk8;
    int unkC;
    u32 pad10;
} Unk_021ca8b8;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} UnkPlayer;

typedef struct {
    int unk0;
    u8 pad4[0x7c8];
} Unk_Player;

typedef struct {
    u32 count;
    u8 pad4[0x7c8];
} UnkCount;

/* One player's cards; the rows of the two players are 0x7cc bytes apart. */
typedef struct {
    Ov020CardWord cards[0x7cc / 4];
} UnkPlayerCards;

typedef struct {
    u8 pad0[0x9dc];
    int unk9DC;
} Unk_0228204c;

typedef struct {
    int player;
    u8 pad4[8];
    u32 count;
} Ov020CardList;

typedef struct {
    u16 unk0;
    u16 unk2_0 : 4;
    u16 unk2_4 : 12;
    u16 unk4;
    u16 unk6;
} Ov020Node;

extern const u8 data_ov020_0227dd20[];
extern const u8 data_ov020_0227dd28[];
extern const char data_ov020_0227dd34[];
extern const u8 data_ov020_0227dd38[];
extern const u8 data_ov020_0227dd40[];
extern const u8 data_ov020_0227dd48[];
extern const u8 data_ov020_0227dd4c[];
extern const u8 data_ov020_0227dd54[];
extern const u8 data_ov020_0227dd5c[];
extern const u8 data_ov020_0227dd68[];
extern const u8 data_ov020_0227dd74[];
extern const u8 data_ov020_0227dd80[];
extern const u8 data_ov020_0227dd8c[];
extern const u8 data_ov020_0227dd98[];
extern const u8 data_ov020_0227dda4[];
extern const u8 data_ov020_0227ddac[];
extern const u8 data_ov020_0227ddb8[];
extern const u8 data_ov020_0227ddc8[];
extern const u8 data_ov020_0227ddd4[];
extern const u8 data_ov020_0227dddc[];
extern const u8 data_ov020_0227dde8[];
extern const u8 data_ov020_0227ddf4[];
extern const u8 data_ov020_0227de00[];
extern const u8 data_ov020_0227de08[];

extern UnkPlayer data_ov020_0228104c[];
extern UnkCount data_ov020_02281058[];
extern Unk_Player data_ov020_0228105c[];
extern Unk_Player data_ov020_02281060[];
extern Unk_Player data_ov020_02281064[];
extern Unk_Player data_ov020_02281068[];
extern UnkPlayerCards data_ov020_022812e4[];
extern UnkPlayerCards data_ov020_02281424[];
extern UnkPlayerCards data_ov020_02281460[];
extern UnkPlayerCards data_ov020_022815dc[];
extern Unk_0228204c data_ov020_0228204c;
extern Ov020Node data_ov020_022821f4[];
extern Ov020CardList gOv020_CardList;

extern int strncmp(const unsigned char *left, const unsigned char *right, unsigned int count);
extern int sscanf(const char *src, const char *format, ...);
extern Ov020CardWord func_ov020_021b95f8(int player, int id);
extern Unk_021ca8b8 *func_ov020_021ca8b8(int player, int slot);

int func_ov020_021b8d84(const char *line) {
    switch (line[0]) {
    case '[':
        if (strncmp((const u8 *)line, data_ov020_0227dd20, 5) == 0) {
            return 1;
        }
        break;
    case 'P':
        if (strncmp((const u8 *)line, data_ov020_0227dd28, 8) == 0) {
            int player = line[8] - '0';
            int value;

            sscanf(&line[10], data_ov020_0227dd34, &value);
            data_ov020_0228104c[player & 1].unk0 = value;
        } else if (strncmp((const u8 *)line, data_ov020_0227dd38, 5) == 0) {
            switch (line[6]) {
            case 'D':
                data_ov020_0228204c.unk9DC = 1;
                break;
            case 'S':
                data_ov020_0228204c.unk9DC = 2;
                break;
            case 'M':
                data_ov020_0228204c.unk9DC = 3;
                break;
            case 'B':
                data_ov020_0228204c.unk9DC = 4;
                break;
            case 'E':
                data_ov020_0228204c.unk9DC = 6;
                break;
            }
        }
        break;
    case 'C':
        if (strncmp((const u8 *)line, data_ov020_0227dd40, 6) == 0) {
            switch (line[6]) {
            case 'H': {
                int player = line[10] - '0';

                if (line[11] != '=') {
                    int id;

                    sscanf(&line[16], data_ov020_0227dd34, &id);
                    data_ov020_022812e4[player & 1].cards[data_ov020_0228105c[player & 1].unk0] =
                            func_ov020_021b95f8(player, id);
                    data_ov020_0228105c[player & 1].unk0++;
                    data_ov020_02281058[player & 1].count++;
                }
                break;
            }
            case 'D': {
                int player = line[10] - '0';

                if (line[11] != '=') {
                    int id;

                    sscanf(&line[16], data_ov020_0227dd34, &id);
                    data_ov020_022812e4[player & 1].cards[data_ov020_0228105c[player & 1].unk0] =
                            func_ov020_021b95f8(player, id);
                    data_ov020_0228105c[player & 1].unk0++;
                }
                break;
            }
            case 'F': {
                int player = line[12] - '0';

                if (line[13] != '=') {
                    int id;

                    sscanf(&line[18], data_ov020_0227dd34, &id);
                    data_ov020_02281424[player & 1].cards[data_ov020_02281064[player & 1].unk0] =
                            func_ov020_021b95f8(player, id);
                    data_ov020_02281064[player & 1].unk0++;
                }
                break;
            }
            case 'E': {
                int player = line[13] - '0';

                if (line[14] != '=') {
                    int id;

                    sscanf(&line[19], data_ov020_0227dd34, &id);
                    data_ov020_022815dc[player & 1].cards[data_ov020_02281068[player & 1].unk0] =
                            func_ov020_021b95f8(player, id);
                    data_ov020_02281068[player & 1].unk0++;
                }
                break;
            }
            case 'G':
                if (line[7] == 'r') {
                    int player = line[11] - '0';

                    if (line[12] != '=') {
                        int id;

                        sscanf(&line[17], data_ov020_0227dd34, &id);
                        data_ov020_02281460[player & 1].cards[data_ov020_02281060[player & 1].unk0] =
                                func_ov020_021b95f8(player, id);
                        data_ov020_02281060[player & 1].unk0++;
                    }
                } else {
                    int player = line[10] - '0';
                    int slot;

                    sscanf(&line[12], data_ov020_0227dd34, &slot);
                    if (strncmp((const u8 *)&line[15], data_ov020_0227dd48, 1) == 0) {
                        Unk_021ca8b8 *entry = func_ov020_021ca8b8(player, slot);
                        int id;

                        sscanf(&line[16], data_ov020_0227dd34, &id);
                        entry->card.id = id;
                    } else if (strncmp((const u8 *)&line[15], data_ov020_0227dd4c, 5) == 0) {
                        Unk_021ca8b8 *entry = func_ov020_021ca8b8(player, slot);
                        int value;

                        sscanf(&line[21], data_ov020_0227dd34, &value);
                        entry->unkC = value;
                    } else if (strncmp((const u8 *)&line[15], data_ov020_0227dd54, 5) == 0) {
                        Unk_021ca8b8 *entry = func_ov020_021ca8b8(player, slot);
                        int value;

                        sscanf(&line[21], data_ov020_0227dd34, &value);
                        entry->unk8 = value;
                    }
                }
                break;
            }
        }
        break;
    case 'E':
        if (strncmp((const u8 *)line, data_ov020_0227dd5c, 8) == 0 && line[8] != '=') {
            Ov020Node *node;
            int index;

            sscanf(&line[8], data_ov020_0227dd34, &index);
            node = &data_ov020_022821f4[index + 1];
            gOv020_CardList.count =
                    gOv020_CardList.count > index + 1 ? gOv020_CardList.count : index + 1;
            if (strncmp((const u8 *)&line[12], data_ov020_0227dd68, 9) == 0) {
                int value;

                sscanf(&line[22], data_ov020_0227dd34, &value);
                node->unk0 = (u8)value | ((u8)(node->unk0 >> 8) << 8);
            } else if (strncmp((const u8 *)&line[12], data_ov020_0227dd74, 9) == 0) {
                int value;

                sscanf(&line[22], data_ov020_0227dd34, &value);
                node->unk0 = (u8)node->unk0 | ((u8)value << 8);
            } else if (strncmp((const u8 *)&line[12], data_ov020_0227dd80, 9) == 0) {
                int value;

                sscanf(&line[22], data_ov020_0227dd34, &value);
                node->unk0 = value;
            } else if (strncmp((const u8 *)&line[12], data_ov020_0227dd8c, 9) == 0) {
                int value;

                sscanf(&line[22], data_ov020_0227dd34, &value);
                node->unk4 = (u8)value | ((u8)(node->unk4 >> 8) << 8);
            } else if (strncmp((const u8 *)&line[12], data_ov020_0227dd98, 9) == 0) {
                int value;

                sscanf(&line[22], data_ov020_0227dd34, &value);
                node->unk4 = (u8)node->unk4 | ((u8)value << 8);
            } else if (strncmp((const u8 *)&line[12], data_ov020_0227dda4, 4) == 0) {
                if (strncmp((const u8 *)&line[17], data_ov020_0227ddac, 10) == 0) {
                    node->unk2_0 = 1;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227ddb8, 12) == 0) {
                    node->unk2_0 = 2;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227ddc8, 8) == 0) {
                    node->unk2_0 = 3;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227ddd4, 7) == 0) {
                    node->unk2_0 = 5;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227dddc, 9) == 0) {
                    node->unk2_0 = 6;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227dde8, 10) == 0) {
                    node->unk2_0 = 7;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227ddf4, 9) == 0) {
                    node->unk2_0 = 10;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227de00, 5) == 0) {
                    node->unk2_0 = 11;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227de08, 8) == 0) {
                    node->unk2_0 = 13;
                }
            }
        }
        break;
    }
    return 0;
}
