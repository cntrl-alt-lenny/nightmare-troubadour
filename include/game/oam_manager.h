#ifndef GAME_OAM_MANAGER_H_
#define GAME_OAM_MANAGER_H_

typedef struct {
    unsigned short from, to, current;
} OamArea;

typedef struct {
    int index;
    OamArea sprites, matrices;
    unsigned short unk10, unk12;
    int copyWholeRange;
} OamManager;

#endif
