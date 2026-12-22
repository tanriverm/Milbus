#ifndef BSP_MIL1553B_INTERNAL_H
#define BSP_MIL1553B_INTERNAL_H

#include "BSP_Types.h"
#include "BSP_Mil1553B.h"
#include "BSP_Mil1553BRt.h"
#include "BSP_Mil1553BBc.h"

/* Internal sentinel used for non-message handles. Message handles use the
   public BSP_MIL1553B_INVALID_MESSAGE_HANDLE definition. */
#define BSP_MIL1553B_INVALID_HANDLE        (0xDEADBEEFu)


/* Module discriminator used by the Layer 1 dispatcher. */
typedef enum {

   BSP_Mil1553B_ModuleNotAssigned = 0,
   BSP_Mil1553B_ModuleFlexIo,
   BSP_Mil1553B_ModuleUnknown

} BSP_Mil1553B_ModuleType;


/* Initialisation chain. BSP_Mil1553BInternal_Init() is called once by
   BSP_Bootstrap and initialises Layer 1, Layer 2 and Layer 3 in turn. */
void
BSP_Mil1553BInternal_Init(void);

void
BSP_Mil1553B_Init(void);

void
BSP_Mil1553BRt_Init(void);

void
BSP_Mil1553BBc_Init(void);


/* Returns the module type configured for an allocated bus interface unit.
   Used by the RT and BC dispatchers. */
void
BSP_Mil1553BInternal_GetBusIfcUnitModuleType(BSP_Types_Uint32         BusIfcUnitHandle,
                                             BSP_Mil1553B_ModuleType *ModuleType,
                                             BSP_Types_Boolean       *Success);


#endif /* BSP_MIL1553B_INTERNAL_H */
