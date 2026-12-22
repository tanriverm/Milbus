#ifndef BSP_MIL1553B_FLEX_IO_H
#define BSP_MIL1553B_FLEX_IO_H

#include "BSP_Types.h"
#include "BSP_Mil1553B.h"


void
BSP_Mil1553BFlexIo_Init(void);


void
BSP_Mil1553BFlexIo_OpenBusIfcUnit(BSP_Types_Uint32  Channel,
                                  BSP_Types_Uint32  BusIfcUnitHandle,
                                  BSP_Types_Boolean *Success);


void
BSP_Mil1553BFlexIo_FinaliseBusIfcUnitConfiguration(BSP_Types_Uint32  BusIfcUnitHandle,
                                                    BSP_Types_Boolean *Success);


void
BSP_Mil1553BFlexIo_ConfigureSyncTimer(BSP_Types_Uint32                     BusIfcUnitHandle,
                                      BSP_Mil1553B_SyncTimerResolutionType SyncTimerResolution,
                                      BSP_Types_Boolean                    *Success);


void
BSP_Mil1553BFlexIo_GetSyncTimerValue(BSP_Types_Uint32  BusIfcUnitHandle,
                                     BSP_Types_Uint32  *SyncTimerValue,
                                     BSP_Types_Boolean *Success);


void
BSP_Mil1553BFlexIo_SetSyncTimerValue(BSP_Types_Uint32  BusIfcUnitHandle,
                                     BSP_Types_Uint32  SyncTimerValue,
                                     BSP_Types_Boolean *Success);


const BSP_Mil1553B_HealthStatusType *
BSP_Mil1553BFlexIo_GetHealthStatus(void);


#endif /* BSP_MIL1553B_FLEX_IO_H */
