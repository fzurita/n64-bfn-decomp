#ifndef BFN_N64_HW_H
#define BFN_N64_HW_H

/*
 * Standard N64 R4300 MIPS memory-segment constants and RCP hardware MMIO
 * register addresses (KSEG0/KSEG1, SP, DPC, VI, AI, PI, SI, LEO, PIF).
 */

/* MIPS R4300 virtual memory segments & physical address mask */
#define KSEG0            0x80000000
#define KSEG1            0xA0000000
#define KSEG2            0xC0000000
#define KSEG0_U          0x80000000U
#define KSEG1_U          0xA0000000U
#define KSEG2_U          0xC0000000U
#define PHYS_ADDR_MASK   0x1FFFFFFF

/* RSP DMEM / IMEM and SP Control Registers */
#define SP_DMEM_START    0x04000000
#define SP_IMEM_START    0x04001000
#define SP_BASE_REG      0x04040000
#define SP_STATUS_REG    (SP_BASE_REG + 0x10)
#define SP_PC_REG        0x04080000

#define SP_MEM_ADDR_K1   0xA4040000U
#define SP_DRAM_ADDR_K1  0xA4040004U
#define SP_RD_LEN_K1     0xA4040008U
#define SP_WR_LEN_K1     0xA404000CU
#define SP_STATUS_K1     0xA4040010U

/* RDP Command (DPC) Registers */
#define DPC_BASE_REG     0x04100000
#define DPC_STATUS_REG   (DPC_BASE_REG + 0x0C)
#define DPC_CLOCK_REG    (DPC_BASE_REG + 0x10)
#define DPC_BUFBUSY_REG  (DPC_BASE_REG + 0x14)
#define DPC_PIPEBUSY_REG (DPC_BASE_REG + 0x18)
#define DPC_TMEM_REG     (DPC_BASE_REG + 0x1C)

/* Video Interface (VI) Registers */
#define VI_BASE_REG      0x04400000
#define VI_CONTROL_REG   (VI_BASE_REG + 0x00)
#define VI_ORIGIN_REG    (VI_BASE_REG + 0x04)
#define VI_WIDTH_REG     (VI_BASE_REG + 0x08)
#define VI_INTR_REG      (VI_BASE_REG + 0x0C)
#define VI_CURRENT_REG   (VI_BASE_REG + 0x10)
#define VI_BURST_REG     (VI_BASE_REG + 0x14)
#define VI_V_SYNC_REG    (VI_BASE_REG + 0x18)
#define VI_H_SYNC_REG    (VI_BASE_REG + 0x1C)
#define VI_LEAP_REG      (VI_BASE_REG + 0x20)
#define VI_H_START_REG   (VI_BASE_REG + 0x24)
#define VI_V_START_REG   (VI_BASE_REG + 0x28)
#define VI_V_BURST_REG   (VI_BASE_REG + 0x2C)
#define VI_X_SCALE_REG   (VI_BASE_REG + 0x30)
#define VI_Y_SCALE_REG   (VI_BASE_REG + 0x34)
#define VI_CURRENT_K1    0xA4400010U

/* Audio Interface (AI) Registers */
#define AI_BASE_REG      0x04500000
#define AI_CONTROL_REG   (AI_BASE_REG + 0x08)
#define AI_STATUS_REG    (AI_BASE_REG + 0x0C)
#define AI_DACRATE_REG   (AI_BASE_REG + 0x10)
#define AI_BITRATE_REG   (AI_BASE_REG + 0x14)
#define AI_DRAM_ADDR_K1  0xA4500000U
#define AI_LEN_K1        0xA4500004U

/* Peripheral Interface (PI) Registers */
#define PI_BASE_REG         0x04600000
#define PI_DRAM_ADDR_REG    (PI_BASE_REG + 0x00)
#define PI_CART_ADDR_REG    (PI_BASE_REG + 0x04)
#define PI_RD_LEN_REG       (PI_BASE_REG + 0x08)
#define PI_WR_LEN_REG       (PI_BASE_REG + 0x0C)
#define PI_STATUS_REG       (PI_BASE_REG + 0x10)
#define PI_BSD_DOM1_LAT_REG (PI_BASE_REG + 0x14)
#define PI_BSD_DOM1_PWD_REG (PI_BASE_REG + 0x18)
#define PI_BSD_DOM1_PGS_REG (PI_BASE_REG + 0x1C)
#define PI_BSD_DOM1_RLS_REG (PI_BASE_REG + 0x20)
#define PI_BSD_DOM2_LAT_REG (PI_BASE_REG + 0x24)
#define PI_BSD_DOM2_PWD_REG (PI_BASE_REG + 0x28)
#define PI_BSD_DOM2_PGS_REG (PI_BASE_REG + 0x2C)
#define PI_BSD_DOM2_RLS_REG (PI_BASE_REG + 0x30)
#define PI_STATUS_K1        0xA4600010U

/* Serial Interface (SI) Registers */
#define SI_BASE_REG          0x04800000
#define SI_STATUS_REG        (SI_BASE_REG + 0x18)
#define SI_DRAM_ADDR_K1      0xA4800000U
#define SI_PIF_ADDR_RD64B_K1 0xA4800004U
#define SI_PIF_ADDR_WR64B_K1 0xA4800010U

/* 64DD (LEO) & Cartridge ROM & PIF RAM Physical Addresses */
#define LEO_BASE_REG     0x05000000
#define LEO_C2_BUFF      (LEO_BASE_REG + 0x000)
#define LEO_SECTOR_BUFF  (LEO_BASE_REG + 0x400)
#define LEO_STATUS_REG   (LEO_BASE_REG + 0x508)
#define LEO_BM_CTL_REG   (LEO_BASE_REG + 0x510)

#define CART_ROM_BASE    0x10000000

#define PIF_RAM_START    0x1FC007C0
#define PIF_RAM_CTRL_REG 0x1FC007FC
#define PIF_RAM_END      0x1FC007FF

/* Memory-mapped RCP I/O register access (KSEG1 uncached) */
#define IO_READ(addr)        (*(vu32 *)((u32)(addr) | KSEG1))
#define IO_WRITE(addr, data) (*(vu32 *)((u32)(addr) | KSEG1) = (u32)(data))

#endif /* BFN_N64_HW_H */
