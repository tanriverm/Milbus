
#ifndef BSP_CPU_ACCESS_FLEX_IO_H
#define BSP_CPU_ACCESS_FLEX_IO_H

#include "BSP_Types.h"

/* Flex Io FPGA Memory Map according to iTarget Hardware Software Interface Document */

/* 
   0x64800000  -  0x64BFFFFF  FlexIo FPGA (CS3)
   0x64840000  -  0x648401FF  IPI-1553, IP Core Address Map
   0x64840200  -  0x6484023F  SRAM Registers
   0x64A00000  -  0x64A7FFFF  SRAM Interface (partially used by IPI-1553)
*/


typedef volatile struct {

   BSP_Types_Uint32 CommonControlStatusRegister;      /* Byte Adress: 0x18 */
   BSP_Types_Uint32 CommonTimerControlRegister;       /* Byte Adress: 0x1C */
   ...
   BSP_Types_Uint32 BCModeControlStatusRegister;      /* Byte Adress: 0x40 */
   ...
   BSP_Types_Uint32 RTModeControlRegister;            /* Byte Adress: 0x60 */
   ...

} BSP_CpuAccessFlexIo_Mil1553BRegistersType;


#define BSP_CPU_ACCESS_FLEX_IO_MIL1553B_REG      ((BSP_CpuAccessFlexIo_Mil1553BRegistersType *) 0x64840000u)

#endif /* BSP_CPU_ACCESS_FLEX_IO_H */