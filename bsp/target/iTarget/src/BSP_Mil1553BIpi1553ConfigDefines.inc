#ifndef BSP_MIL1553BI1553_CONFIG_DEFINES_INC
#define BSP_MIL1553BI1553_CONFIG_DEFINES_INC

/* Static capacities used by every layer of the MIL-STD-1553B driver.
   These are board/target configuration values; adjust to the target. */
#define BSP_MIL1553B_MAX_NUMBER_OF_CHANNELS          (2u)
#define BSP_MIL1553B_MAX_NUMBER_OF_RTS               (32u)
#define BSP_MIL1553B_MAX_NUMBER_OF_BCS               (2u)
#define BSP_MIL1553B_MAX_NUMBER_OF_MAJOR_FRAMES      (4u)
#define BSP_MIL1553B_MAX_NUMBER_OF_MINOR_FRAMES      (32u)
#define BSP_MIL1553B_MAX_NUMBER_OF_INSTRUCTIONS      (128u)
#define BSP_MIL1553B_MAX_NUMBER_OF_MESSAGES          (BSP_MIL1553B_MAX_MSG_HANDLE + 1u)

#endif /* BSP_MIL1553BI1553_CONFIG_DEFINES_INC */
