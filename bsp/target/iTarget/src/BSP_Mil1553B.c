#include "BSP_Types.h"
#include "BSP_Mil1553B.h"
#include "BSP_Mil1553BInternal.h"
#include "BSP_Mil1553BFlexIo.h"
#include "BSP_MemoryOperations.h"
#include "BSP_CpuId.h"
#include "BSP_Constants.h"

COMPILER_WARNING_DEFINITION_IN_HEADER_FILE
#include "BSP_Mil1553BConfigDefines.inc"
COMPILER_WARNING_END_DEFINITION_IN_HEADER_FILE

COMPILER_WARNING_DEFINITION_IN_HEADER_FILE
#include "BSP_Mil1553BIpi1553ConfigDefines.inc"
COMPILER_WARNING_END_DEFINITION_IN_HEADER_FILE


typedef struct {

   BSP_Mil1553B_ModuleType ModuleType;

} BSP_Mil1553B_ChannelConfigType;


typedef struct {

   BSP_Types_Uint32                NumberOfMil1553BChannels;
   BSP_Mil1553B_ChannelConfigType  Mil1553BChannelsConfig[BSP_MIL1553B_MAX_NUMBER_OF_CHANNELS];

} BSP_Mil1553B_ConfigType;


typedef struct {

   BSP_Types_Boolean InUse;
   BSP_Types_Uint32  Channel;

} BSP_Mil1553B_BusIfcUnitContextType;


typedef struct {

   BSP_Mil1553B_HealthStatusType      HealthStatus;
   BSP_Mil1553B_BusIfcUnitContextType BusIfcUnitContexts[BSP_MIL1553B_MAX_NUMBER_OF_CHANNELS];

} BSP_Mil1553B_ContextType;


COMPILER_WARNING_DEFINITION_IN_HEADER_FILE
#include "BSP_Mil1553BConfigConstants.inc"
COMPILER_WARNING_END_DEFINITION_IN_HEADER_FILE


static BSP_Mil1553B_ContextType BSP_Mil1553B_Context;


static BSP_Types_Boolean
BSP_Mil1553B_IsCpuIdValid(BSP_Types_Uint32 CpuId)
{
   BSP_Types_Boolean isValid = BSP_CONSTANTS_FALSE;

   if (CpuId < BSP_MAX_NUMBER_OF_CPUS)
   {
      isValid = BSP_CONSTANTS_TRUE;
   }

   return isValid;
}


static BSP_Types_Boolean
BSP_Mil1553B_IsChannelValidForCpu(BSP_Types_Uint32 CpuId,
                                  BSP_Types_Uint32 Channel)
{
   BSP_Types_Boolean isValid = BSP_CONSTANTS_FALSE;

   if ((BSP_Mil1553B_IsCpuIdValid(CpuId) == BSP_CONSTANTS_TRUE) &&
       (Channel < BSP_Mil1553B_Config[CpuId].NumberOfMil1553BChannels))
   {
      isValid = BSP_CONSTANTS_TRUE;
   }

   return isValid;
}


static BSP_Types_Boolean
BSP_Mil1553B_IsBusIfcUnitHandleValid(BSP_Types_Uint32 BusIfcUnitHandle)
{
   BSP_Types_Boolean isValid = BSP_CONSTANTS_FALSE;

   if ((BusIfcUnitHandle < BSP_MIL1553B_MAX_NUMBER_OF_CHANNELS) &&
       (BSP_Mil1553B_Context.BusIfcUnitContexts[BusIfcUnitHandle].InUse == BSP_CONSTANTS_TRUE))
   {
      isValid = BSP_CONSTANTS_TRUE;
   }

   return isValid;
}


static BSP_Mil1553B_ModuleType
BSP_Mil1553B_GetModuleType(BSP_Types_Uint32 BusIfcUnitHandle)
{
   BSP_Types_Uint32        cpuId = BSP_CpuId_GetCpuId();
   BSP_Mil1553B_ModuleType moduleType = BSP_Mil1553B_ModuleNotAssigned;

   if (BSP_Mil1553B_IsChannelValidForCpu(
          cpuId, BSP_Mil1553B_Context.BusIfcUnitContexts[BusIfcUnitHandle].Channel) == BSP_CONSTANTS_TRUE)
   {
      moduleType = BSP_Mil1553B_Config[cpuId].Mil1553BChannelsConfig[
                      BSP_Mil1553B_Context.BusIfcUnitContexts[BusIfcUnitHandle].Channel].ModuleType;
   }

   return moduleType;
}


void
BSP_Mil1553B_Init(void)
{
   BSP_Types_Uint32 index;

   for (index = 0u; index < BSP_MIL1553B_MAX_NUMBER_OF_CHANNELS; index++)
   {
      BSP_Mil1553B_Context.BusIfcUnitContexts[index].InUse   = BSP_CONSTANTS_FALSE;
      BSP_Mil1553B_Context.BusIfcUnitContexts[index].Channel = 0u;
   }

   BSP_Mil1553B_Context.HealthStatus.HealthStatus                  = 0u;
   BSP_Mil1553B_Context.HealthStatus.TransferChannelOneHealthStatus = 0u;
   BSP_Mil1553B_Context.HealthStatus.TransferChannelTwoHealthStatus = 0u;

   BSP_Mil1553BFlexIo_Init();
}


BSP_Types_Uint32
BSP_Mil1553B_GetNumberOfChannels(void)
{
   BSP_Types_Uint32 cpuId = BSP_CpuId_GetCpuId();
   BSP_Types_Uint32 numberOfChannels = 0u;

   if (BSP_Mil1553B_IsCpuIdValid(cpuId) == BSP_CONSTANTS_TRUE)
   {
      numberOfChannels = BSP_Mil1553B_Config[cpuId].NumberOfMil1553BChannels;
   }

   return numberOfChannels;
}


void
BSP_Mil1553B_GetBusIfcUnitByChannel(BSP_Types_Uint32  Channel,
                                    BSP_Types_Uint32  *BusIfcUnitHandle,
                                    BSP_Types_Boolean *Success)
{
   BSP_Types_Uint32        cpuId;
   BSP_Types_Boolean       layerSuccess;
   BSP_Mil1553B_ModuleType moduleType = BSP_Mil1553B_ModuleNotAssigned;

   if (BusIfcUnitHandle != BSP_CONSTANTS_NULL)
   {
      *BusIfcUnitHandle = BSP_MIL1553B_INVALID_HANDLE;
   }

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if ((BusIfcUnitHandle == BSP_CONSTANTS_NULL) || (Success == BSP_CONSTANTS_NULL))
   {
      return;
   }

   cpuId = BSP_CpuId_GetCpuId();

   if (BSP_Mil1553B_IsChannelValidForCpu(cpuId, Channel) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   if (BSP_Mil1553B_IsBusIfcUnitHandleValid(Channel) == BSP_CONSTANTS_TRUE)
   {
      *BusIfcUnitHandle = Channel;
      *Success          = BSP_CONSTANTS_TRUE;
      return;
   }

   moduleType = BSP_Mil1553B_Config[cpuId].Mil1553BChannelsConfig[Channel].ModuleType;

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         layerSuccess = BSP_CONSTANTS_FALSE;

         BSP_Mil1553BFlexIo_OpenBusIfcUnit(Channel, Channel, &layerSuccess);

         if (layerSuccess == BSP_CONSTANTS_TRUE)
         {
            BSP_Mil1553B_Context.BusIfcUnitContexts[Channel].InUse   = BSP_CONSTANTS_TRUE;
            BSP_Mil1553B_Context.BusIfcUnitContexts[Channel].Channel = Channel;

            *BusIfcUnitHandle = Channel;
            *Success          = BSP_CONSTANTS_TRUE;
         }

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }
}


void
BSP_Mil1553B_FinaliseBusIfcUnitConfiguration(BSP_Types_Uint32  BusIfcUnitHandle,
                                             BSP_Types_Boolean *Success)
{
   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if ((Success == BSP_CONSTANTS_NULL) ||
       (BSP_Mil1553B_IsBusIfcUnitHandleValid(BusIfcUnitHandle) != BSP_CONSTANTS_TRUE))
   {
      return;
   }

   switch (BSP_Mil1553B_GetModuleType(BusIfcUnitHandle))
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BFlexIo_FinaliseBusIfcUnitConfiguration(BusIfcUnitHandle, Success);

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }
}


void
BSP_Mil1553B_ConfigureSyncTimer(BSP_Types_Uint32                     BusIfcUnitHandle,
                                BSP_Mil1553B_SyncTimerResolutionType SyncTimerResolution,
                                BSP_Types_Boolean                    *Success)
{
   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if ((Success == BSP_CONSTANTS_NULL) ||
       (BSP_Mil1553B_IsBusIfcUnitHandleValid(BusIfcUnitHandle) != BSP_CONSTANTS_TRUE))
   {
      return;
   }

   switch (BSP_Mil1553B_GetModuleType(BusIfcUnitHandle))
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BFlexIo_ConfigureSyncTimer(BusIfcUnitHandle, SyncTimerResolution, Success);

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }
}


void
BSP_Mil1553B_GetSyncTimerValue(BSP_Types_Uint32  BusIfcUnitHandle,
                               BSP_Types_Uint32  *SyncTimerValue,
                               BSP_Types_Boolean *Success)
{
   if (SyncTimerValue != BSP_CONSTANTS_NULL)
   {
      *SyncTimerValue = 0u;
   }

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if ((SyncTimerValue == BSP_CONSTANTS_NULL) ||
       (Success == BSP_CONSTANTS_NULL) ||
       (BSP_Mil1553B_IsBusIfcUnitHandleValid(BusIfcUnitHandle) != BSP_CONSTANTS_TRUE))
   {
      return;
   }

   switch (BSP_Mil1553B_GetModuleType(BusIfcUnitHandle))
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BFlexIo_GetSyncTimerValue(BusIfcUnitHandle, SyncTimerValue, Success);

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }
}


void
BSP_Mil1553B_SetSyncTimerValue(BSP_Types_Uint32  BusIfcUnitHandle,
                               BSP_Types_Uint32  SyncTimerValue,
                               BSP_Types_Boolean *Success)
{
   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if ((Success == BSP_CONSTANTS_NULL) ||
       (BSP_Mil1553B_IsBusIfcUnitHandleValid(BusIfcUnitHandle) != BSP_CONSTANTS_TRUE))
   {
      return;
   }

   switch (BSP_Mil1553B_GetModuleType(BusIfcUnitHandle))
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BFlexIo_SetSyncTimerValue(BusIfcUnitHandle, SyncTimerValue, Success);

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }
}


const BSP_Mil1553B_HealthStatusType *
BSP_Mil1553B_GetHealthStatus(void)
{
   BSP_Types_Uint32        cpuId   = BSP_CpuId_GetCpuId();
   BSP_Types_Uint32        channel;
   BSP_Mil1553B_ModuleType moduleType = BSP_Mil1553B_ModuleNotAssigned;

   if (BSP_Mil1553B_IsCpuIdValid(cpuId) == BSP_CONSTANTS_TRUE)
   {
      for (channel = 0u; channel < BSP_Mil1553B_Config[cpuId].NumberOfMil1553BChannels; channel++)
      {
         moduleType = BSP_Mil1553B_Config[cpuId].Mil1553BChannelsConfig[channel].ModuleType;

         switch (moduleType)
         {
            case BSP_Mil1553B_ModuleFlexIo:

               return BSP_Mil1553BFlexIo_GetHealthStatus();

            case BSP_Mil1553B_ModuleNotAssigned:

            default:

               break;
         }
      }
   }

   return &BSP_Mil1553B_Context.HealthStatus;
}


void
BSP_Mil1553BInternal_GetBusIfcUnitModuleType(BSP_Types_Uint32         BusIfcUnitHandle,
                                             BSP_Mil1553B_ModuleType *ModuleType,
                                             BSP_Types_Boolean       *Success)
{
   BSP_Types_Uint32 cpuId;

   if (ModuleType != BSP_CONSTANTS_NULL)
   {
      *ModuleType = BSP_Mil1553B_ModuleNotAssigned;
   }

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if ((ModuleType == BSP_CONSTANTS_NULL) ||
       (Success == BSP_CONSTANTS_NULL) ||
       (BSP_Mil1553B_IsBusIfcUnitHandleValid(BusIfcUnitHandle) != BSP_CONSTANTS_TRUE))
   {
      return;
   }

   cpuId = BSP_CpuId_GetCpuId();

   if (BSP_Mil1553B_IsChannelValidForCpu(
          cpuId, BSP_Mil1553B_Context.BusIfcUnitContexts[BusIfcUnitHandle].Channel) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   *ModuleType = BSP_Mil1553B_GetModuleType(BusIfcUnitHandle);
   *Success    = BSP_CONSTANTS_TRUE;
}
