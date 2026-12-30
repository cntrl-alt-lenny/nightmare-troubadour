#ifndef GAME_GEOMETRY_COMMANDS_H_
#define GAME_GEOMETRY_COMMANDS_H_

enum { TEX_COMMAND };  /* Index of the packed command word. */

extern unsigned int gG3dPrjmapTexParamCommand[];
extern unsigned int gG3dEnvmapTexParamCommand[];
extern unsigned int gG3dEnvMapTexImageParam[1];
extern unsigned int gG3dPrjMapTexImageParam[1];

/* On the DS the address just past the command is the address of the separate argument. */
static inline unsigned int *TexImageArgument(unsigned int *command) {
    unsigned int address = (unsigned int)(command + 1);
    return (unsigned int *)address;
}

#endif
