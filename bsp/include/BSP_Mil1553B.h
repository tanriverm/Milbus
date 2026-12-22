
#ifndef BSP_MIL1553B_H
#define BSP_MIL1553B_H

#define BSP_MIL1553B_MAX_MSG_SIZE                  32
#define BSP_MIL1553B_MAX_MSG_HANDLE                255
#define BSP_MIL1553B_INVALID_MESSAGE_HANDLE 0xDEADDEAF


typedef enum {

   BSP_Mil1553B_SyncTimerResolutionTimerOff,
   BSP_Mil1553B_SyncTimerResolution2us,
   BSP_Mil1553B_SyncTimerResolution4us,
   BSP_Mil1553B_SyncTimerResolution8us,
   BSP_Mil1553B_SyncTimerResolution16us,
   BSP_Mil1553B_SyncTimerResolution32us,
   BSP_Mil1553B_SyncTimerResolution64us

} BSP_Mil1553B_SyncTimerResolutionType;


typedef struct {

   BSP_Types_Uint32 HealthStatus;
   BSP_Types_Uint32 TransferChannelOneHealthStatus;
   BSP_Types_Uint32 TransferChannelTwoHealthStatus;

} BSP_Mil1553B_HealthStatusType;


BSP_Types_Uint32
BSP_Mil1553B_GetNumberOfChannels();

void
BSP_Mil1553B_GetBusIfcUnitByChannel(BSP_Types_Uint32  Channel,
                                    BSP_Types_Uint32  *BusIfcUnitHandle,
                                    BSP_Types_Boolean *Success);

void
BSP_Mil1553B_FinaliseBusIfcUnitConfiguration(BSP_Types_Uint32  BusIfcUnitHandle,
                                             BSP_Types_Boolean *Success);

void
BSP_Mil1553B_ConfigureSyncTimer(BSP_Types_Uint32                     BusIfcUnitHandle,
                                BSP_Mil1553B_SyncTimerResolutionType SyncTimerResolution,
                                BSP_Types_Boolean                    *Success);

void
BSP_Mil1553B_GetSyncTimerValue(BSP_Types_Uint32  BusIfcUnitHandle,
                               BSP_Types_Uint32  *SyncTimerValue,
                               BSP_Types_Boolean *Success);


void
BSP_Mil1553B_SetSyncTimerValue(BSP_Types_Uint32  BusIfcUnitHandle,
                               BSP_Types_Uint32  SyncTimerValue,
                               BSP_Types_Boolean *Success);

const BSP_Mil1553B_HealthStatusType *
BSP_Mil1553B_GetHealthStatus(void);


#endif /* BSP_MIL1553B_H */