#include "../game/ov020_duel.h"
#include "../game/ov020_list.h"
#include "../game/ov020_player_fields.h"
#include "../game/ov020_turn_view.h"

/* One player's cards; the rows of the two players are 0x7cc bytes apart. */
typedef struct {
    Ov020CardWord cards[80];
    char pad140[sizeof(Ov020Player) - 80 * sizeof(Ov020CardWord)];
} Ov020DeckRow;

typedef struct {
    Ov020CardWord cards[15];
    char pad3c[sizeof(Ov020Player) - 15 * sizeof(Ov020CardWord)];
} Ov020ExtraRow;

typedef struct {
    Ov020CardWord cards[95];
    char pad17c[sizeof(Ov020Player) - 95 * sizeof(Ov020CardWord)];
} Ov020GraveOrRemovedRow;

extern const u8 data_ov020_0227b980[];
extern const u8 data_ov020_0227b988[];
extern const char data_ov020_0227b994[];
extern const u8 data_ov020_0227b998[];
extern const u8 data_ov020_0227b9a0[];
extern const u8 data_ov020_0227b9a8[];
extern const u8 data_ov020_0227b9ac[];
extern const u8 data_ov020_0227b9b4[];
extern const u8 data_ov020_0227b9bc[];
extern const u8 data_ov020_0227b9c8[];
extern const u8 data_ov020_0227b9d4[];
extern const u8 data_ov020_0227b9e0[];
extern const u8 data_ov020_0227b9ec[];
extern const u8 data_ov020_0227b9f8[];
extern const u8 data_ov020_0227ba04[];
extern const u8 data_ov020_0227ba0c[];
extern const u8 data_ov020_0227ba18[];
extern const u8 data_ov020_0227ba28[];
extern const u8 data_ov020_0227ba34[];
extern const u8 data_ov020_0227ba3c[];
extern const u8 data_ov020_0227ba48[];
extern const u8 data_ov020_0227ba54[];
extern const u8 data_ov020_0227ba60[];
extern const u8 data_ov020_0227ba68[];
extern Ov020DeckRow data_ov020_0227ef04[];
extern Ov020ExtraRow data_ov020_0227f044[];
extern Ov020GraveOrRemovedRow data_ov020_0227f080[];
extern Ov020GraveOrRemovedRow data_ov020_0227f1fc[];

extern int strncmp(const unsigned char *left, const unsigned char *right, unsigned int count);
extern int sscanf(const char *src, const char *format, ...);
extern Ov020CardWord func_ov020_021b7558(int player, int id);

int func_ov020_021b6ce4(const char *line) {
    switch (line[0]) {
    case '[':
        if (strncmp((const u8 *)line, data_ov020_0227b980, 5) == 0) {
            return 1;
        }
        break;
    case 'P':
        if (strncmp((const u8 *)line, data_ov020_0227b988, 8) == 0) {
            int player = line[8] - '0';
            int value;

            sscanf(&line[10], data_ov020_0227b994, &value);
            gOv020_Duel.players[player & 1].lifePoints = value;
        } else if (strncmp((const u8 *)line, data_ov020_0227b998, 5) == 0) {
            switch (line[6]) {
            case 'D':
                data_ov020_0227fc6c.turnStep = 1;
                break;
            case 'S':
                data_ov020_0227fc6c.turnStep = 2;
                break;
            case 'M':
                data_ov020_0227fc6c.turnStep = 3;
                break;
            case 'B':
                data_ov020_0227fc6c.turnStep = 4;
                break;
            case 'E':
                data_ov020_0227fc6c.turnStep = 6;
                break;
            }
        }
        break;
    case 'C':
        if (strncmp((const u8 *)line, data_ov020_0227b9a0, 6) == 0) {
            switch (line[6]) {
            case 'H': {
                int player = line[10] - '0';

                if (line[11] != '=') {
                    int id;

                    sscanf(&line[16], data_ov020_0227b994, &id);
                    data_ov020_0227ef04[player & 1].cards[gOv020_Duel_DeckCount[player & 1].value] =
                            func_ov020_021b7558(player, id);
                    gOv020_Duel_DeckCount[player & 1].value++;
                    gOv020_HandCounts[player & 1].value++;
                }
                break;
            }
            case 'D': {
                int player = line[10] - '0';

                if (line[11] != '=') {
                    int id;

                    sscanf(&line[16], data_ov020_0227b994, &id);
                    data_ov020_0227ef04[player & 1].cards[gOv020_Duel_DeckCount[player & 1].value] =
                            func_ov020_021b7558(player, id);
                    gOv020_Duel_DeckCount[player & 1].value++;
                }
                break;
            }
            case 'F': {
                int player = line[12] - '0';

                if (line[13] != '=') {
                    int id;

                    sscanf(&line[18], data_ov020_0227b994, &id);
                    data_ov020_0227f044[player & 1].cards[gOv020_ExtraCounts[player & 1].value] =
                            func_ov020_021b7558(player, id);
                    gOv020_ExtraCounts[player & 1].value++;
                }
                break;
            }
            case 'E': {
                int player = line[13] - '0';

                if (line[14] != '=') {
                    int id;

                    sscanf(&line[19], data_ov020_0227b994, &id);
                    data_ov020_0227f1fc[player & 1].cards[gOv020_RemovedCounts[player & 1].value] =
                            func_ov020_021b7558(player, id);
                    gOv020_RemovedCounts[player & 1].value++;
                }
                break;
            }
            case 'G':
                if (line[7] == 'r') {
                    int player = line[11] - '0';

                    if (line[12] != '=') {
                        int id;

                        sscanf(&line[17], data_ov020_0227b994, &id);
                        data_ov020_0227f080[player & 1].cards[gOv020_Duel_GraveCount[player & 1].value] =
                                func_ov020_021b7558(player, id);
                        gOv020_Duel_GraveCount[player & 1].value++;
                    }
                } else {
                    int player = line[10] - '0';
                    int slot;

                    sscanf(&line[12], data_ov020_0227b994, &slot);
                    if (strncmp((const u8 *)&line[15], data_ov020_0227b9a8, 1) == 0) {
                        Ov020Slot *entry = Ov020_GetSlot(player, slot);
                        int id;

                        sscanf(&line[16], data_ov020_0227b994, &id);
                        entry->card.id = id;
                    } else if (strncmp((const u8 *)&line[15], data_ov020_0227b9ac, 5) == 0) {
                        Ov020Slot *entry = Ov020_GetSlot(player, slot);
                        int value;

                        sscanf(&line[21], data_ov020_0227b994, &value);
                        entry->faceUp = value;
                    } else if (strncmp((const u8 *)&line[15], data_ov020_0227b9b4, 5) == 0) {
                        Ov020Slot *entry = Ov020_GetSlot(player, slot);
                        int value;

                        sscanf(&line[21], data_ov020_0227b994, &value);
                        entry->battlePosition = value;
                    }
                }
                break;
            }
        }
        break;
    case 'E':
        if (strncmp((const u8 *)line, data_ov020_0227b9bc, 8) == 0 && line[8] != '=') {
            Ov020Node *node;
            int index;

            sscanf(&line[8], data_ov020_0227b994, &index);
            node = &data_ov020_0227fe14[index + 1];
            gOv020_CardList.count =
                    gOv020_CardList.count > index + 1 ? gOv020_CardList.count : index + 1;
            if (strncmp((const u8 *)&line[12], data_ov020_0227b9c8, 9) == 0) {
                int value;

                sscanf(&line[22], data_ov020_0227b994, &value);
                node->pair = (u8)value | ((u8)(node->pair >> 8) << 8);
            } else if (strncmp((const u8 *)&line[12], data_ov020_0227b9d4, 9) == 0) {
                int value;

                sscanf(&line[22], data_ov020_0227b994, &value);
                node->pair = (u8)node->pair | ((u8)value << 8);
            } else if (strncmp((const u8 *)&line[12], data_ov020_0227b9e0, 9) == 0) {
                int value;

                sscanf(&line[22], data_ov020_0227b994, &value);
                node->pair = value;
            } else if (strncmp((const u8 *)&line[12], data_ov020_0227b9ec, 9) == 0) {
                int value;

                sscanf(&line[22], data_ov020_0227b994, &value);
                node->value = (u8)value | ((u8)(node->value >> 8) << 8);
            } else if (strncmp((const u8 *)&line[12], data_ov020_0227b9f8, 9) == 0) {
                int value;

                sscanf(&line[22], data_ov020_0227b994, &value);
                node->value = (u8)node->value | ((u8)value << 8);
            } else if (strncmp((const u8 *)&line[12], data_ov020_0227ba04, 4) == 0) {
                if (strncmp((const u8 *)&line[17], data_ov020_0227ba0c, 10) == 0) {
                    node->kind = 1;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227ba18, 12) == 0) {
                    node->kind = 2;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227ba28, 8) == 0) {
                    node->kind = 3;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227ba34, 7) == 0) {
                    node->kind = 5;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227ba3c, 9) == 0) {
                    node->kind = 6;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227ba48, 10) == 0) {
                    node->kind = 7;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227ba54, 9) == 0) {
                    node->kind = 10;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227ba60, 5) == 0) {
                    node->kind = 11;
                } else if (strncmp((const u8 *)&line[17], data_ov020_0227ba68, 8) == 0) {
                    node->kind = 13;
                }
            }
        }
        break;
    }
    return 0;
}
