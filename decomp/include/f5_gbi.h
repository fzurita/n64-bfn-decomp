#ifndef BFN_F5_GBI_H
#define BFN_F5_GBI_H

/*
 * N64 RDP / Fast3D and Factor 5 Naboo microcode display-list opcodes
 * (high byte of Gfx command word w0).
 */

/* Factor 5 custom RSP microcode opcodes */
#define F5_G_VTX_DMA          0x01000000U
#define F5_G_TRI_BATCH        0x05000000U
#define F5_G_DL               0x06000000U
#define F5_G_CHUNK_LINK       0xB5000000U

/* Standard N64 GBI RSP opcodes */
#define G_CLEARGEOMETRYMODE   0xB6000000U
#define G_SETGEOMETRYMODE     0xB7000000U
#define G_ENDDL               0xB8000000U
#define G_SETOTHERMODE_L      0xB9000000U
#define G_SETOTHERMODE_H      0xBA000000U
#define G_TEXTURE             0xBB000000U
#define G_MOVEWORD            0xBC000000U
#define G_MOVEMEM             0xBD000000U
#define G_LOAD_UCODE          0xBE000000U
#define G_TRI1                0xBF000000U

/* Standard N64 GBI RDP opcodes */
#define G_TEXRECT             0xE4000000U
#define G_TEXRECTFLIP         0xE5000000U
#define G_RDPLOADSYNC         0xE6000000U
#define G_RDPPIPESYNC         0xE7000000U
#define G_RDPTILESYNC         0xE8000000U
#define G_RDPFULLSYNC         0xE9000000U
#define G_SETKEYGB            0xEA000000U
#define G_SETKEYR             0xEB000000U
#define G_SETCONVERT          0xEC000000U
#define G_SETSCISSOR          0xED000000U
#define G_SETPRIMDEPTH        0xEE000000U
#define G_RDPSETOTHERMODE     0xEF000000U
#define G_LOADTLUT            0xF0000000U
#define G_SETTILESIZE         0xF2000000U
#define G_LOADBLOCK           0xF3000000U
#define G_LOADTILE            0xF4000000U
#define G_SETTILE             0xF5000000U
#define G_FILLRECT            0xF6000000U
#define G_SETFILLCOLOR        0xF7000000U
#define G_SETFOGCOLOR         0xF8000000U
#define G_SETBLENDCOLOR       0xF9000000U
#define G_SETPRIMCOLOR        0xFA000000U
#define G_SETENVCOLOR         0xFB000000U
#define G_SETCOMBINE          0xFC000000U
#define G_SETTIMG             0xFD000000U
#define G_SETZIMG             0xFE000000U
#define G_SETCIMG             0xFF000000U

/* Compose an opcode with its 24-bit inline argument field */
#define F5_GBI_CMD(op, args24) ((op) | (args24))

/* Frequently emitted Factor 5 packed othermode / moveword / primcolor headers */
#define F5_G_OTHERMODE_RENDER   F5_GBI_CMD(G_SETOTHERMODE_H, 0x04001CU) /* 0xBA04001C */
#define F5_G_OTHERMODE_CYCLE    F5_GBI_CMD(G_SETOTHERMODE_H, 0x000A01U) /* 0xBA000A01 */
#define F5_G_OTHERMODE_TEXFILT  F5_GBI_CMD(G_SETOTHERMODE_H, 0x001001U) /* 0xBA001001 */
#define F5_G_OTHERMODE_ALPHA    F5_GBI_CMD(G_SETOTHERMODE_H, 0x041E01U) /* 0xBA041E01 */
#define F5_G_OTHERMODE_PERSP    F5_GBI_CMD(G_SETOTHERMODE_H, 0x000C00U) /* 0xBA000C00 */
#define F5_G_OTHERMODE_TLUT     F5_GBI_CMD(G_SETOTHERMODE_H, 0x001201U) /* 0xBA001201 */
#define F5_G_OTHERMODE_DETAIL   F5_GBI_CMD(G_SETOTHERMODE_H, 0x000D01U) /* 0xBA000D01 */
#define F5_G_SETPRIMCOLOR_LOD   F5_GBI_CMD(G_SETPRIMCOLOR,   0x008800U) /* 0xFA008800 */

#endif /* BFN_F5_GBI_H */
