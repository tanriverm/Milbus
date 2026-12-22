#include "BSP_Types.h"
#include "BSP_Mil1553BRt.h"
#include "BSP_Mil1553BInternal.h"
#include "BSP_Mil1553BRtFlexIo.h"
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
   BSP_Types_Uint32  BusIfcUnitHandle;
   BSP_Types_Uint32  RtAddress;

} BSP_Mil1553BRt_RtContextType;


typedef struct {

   BSP_Types_Boolean                  InUse;
   BSP_Types_Uint32                   RtHandle;
   BSP_Mil1553BRt_MessageDirectionType Direction;
   BSP_Types_Uint32                   SubAddress;
   BSP_Types_Uint32                   WordCount;
   BSP_Types_Uint16                   Data[BSP_MIL1553B_MAX_MSG_SIZE];
   BSP_Types_Uint32                   NumberOfTransmissionsSinceLastWrite;
   BSP_Types_Uint32                   NumberOfReceptionsSinceLastRead;
   BSP_Types_Uint16                   RtMessageStatusWord;
   BSP_Types_Uint16                   RtStatusWord;

} BSP_Mil1553BRt_MessageContextType;


typedef struct {

   BSP_Mil1553B_HealthStatusType   HealthStatus;
   BSP_Mil1553BRt_RtContextType    Rts[BSP_MIL1553B_MAX_NUMBER_OF_RTS];
   BSP_Mil1553BRt_MessageContextType Messages[BSP_MIL1553B_MAX_NUMBER_OF_MESSAGES];

} BSP_Mil1553BRt_ContextType;


COMPILER_WARNING_DEFINITION_IN_HEADER_FILE
#include "BSP_Mil1553BConfigConstants.inc"
COMPILER_WARNING_END_DEFINITION_IN_HEADER_FILE


static BSP_Mil1553BRt_ContextType BSP_Mil1553BRt_Context;


static BSP_Types_Boolean
BSP_Mil1553BRt_IsRtHandleValid(BSP_Types_Uint32 RtHandle)
{
   BSP_Types_Boolean isValid = BSP_CONSTANTS_FALSE;

   if ((RtHandle < BSP_MIL1553B_MAX_NUMBER_OF_RTS) &&
       (BSP_Mil1553BRt_Context.Rts[RtHandle].InUse == BSP_CONSTANTS_TRUE))
   {
      isValid = BSP_CONSTANTS_TRUE;
   }

   return isValid;
}


static BSP_Types_Boolean
BSP_Mil1553BRt_IsMessageHandleValid(BSP_Types_Uint32 MessageHandle)
{
   BSP_Types_Boolean isValid = BSP_CONSTANTS_FALSE;

   if ((MessageHandle < BSP_MIL1553B_MAX_NUMBER_OF_MESSAGES) &&
       (BSP_Mil1553BRt_Context.Messages[MessageHandle].InUse == BSP_CONSTANTS_TRUE))
   {
      isValid = BSP_CONSTANTS_TRUE;
   }

   return isValid;
}


static BSP_Types_Uint32
BSP_Mil1553BRt_FindFreeRt(void)
{
   BSP_Types_Uint32 index;
   BSP_Types_Uint32 freeIndex = BSP_MIL1553B_INVALID_HANDLE;

   for (index = 0u; index < BSP_MIL1553B_MAX_NUMBER_OF_RTS; index++)
   {
      if (BSP_Mil1553BRt_Context.Rts[index].InUse == BSP_CONSTANTS_FALSE)
      {
         freeIndex = index;
         break;
      }
   }

   return freeIndex;
}


static BSP_Types_Uint32
BSP_Mil1553BRt_FindFreeMessage(void)
{
   BSP_Types_Uint32 index;
   BSP_Types_Uint32 freeIndex = BSP_MIL1553B_INVALID_MESSAGE_HANDLE;

   for (index = 0u; index < BSP_MIL1553B_MAX_NUMBER_OF_MESSAGES; index++)
   {
      if (BSP_Mil1553BRt_Context.Messages[index].InUse == BSP_CONSTANTS_FALSE)
      {
         freeIndex = index;
         break;
      }
   }

   return freeIndex;
}


void
BSP_Mil1553BRt_Init(void)
{
   BSP_Types_Uint32 index;

   for (index = 0u; index < BSP_MIL1553B_MAX_NUMBER_OF_RTS; index++)
   {
      BSP_Mil1553BRt_Context.Rts[index].InUse           = BSP_CONSTANTS_FALSE;
      BSP_Mil1553BRt_Context.Rts[index].BusIfcUnitHandle = BSP_MIL1553B_INVALID_HANDLE;
      BSP_Mil1553BRt_Context.Rts[index].RtAddress        = 0u;
   }

   for (index = 0u; index < BSP_MIL1553B_MAX_NUMBER_OF_MESSAGES; index++)
   {
      BSP_Mil1553BRt_Context.Messages[index].InUse = BSP_CONSTANTS_FALSE;
   }

   BSP_Mil1553BRtFlexIo_Init();
}


void
BSP_Mil1553BRt_CreateRt(BSP_Types_Uint32  BusIfcUnitHandle,
                        BSP_Types_Uint32  RtAddress,
                        BSP_Types_Uint32  *RtHandle,
                        BSP_Types_Boolean *Success)
{
   BSP_Mil1553B_ModuleType moduleType        = BSP_Mil1553B_ModuleUnknown;
   BSP_Types_Boolean       moduleTypeSuccess = BSP_CONSTANTS_FALSE;
   BSP_Types_Uint32        rtIndex;

   if (RtHandle != BSP_CONSTANTS_NULL)
   {
      *RtHandle = BSP_MIL1553B_INVALID_HANDLE;
   }

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if ((RtHandle == BSP_CONSTANTS_NULL) || (Success == BSP_CONSTANTS_NULL))
   {
      return;
   }

   BSP_Mil1553BInternal_GetBusIfcUnitModuleType(BusIfcUnitHandle, &moduleType, &moduleTypeSuccess);

   if (moduleTypeSuccess != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   rtIndex = BSP_Mil1553BRt_FindFreeRt();

   if (rtIndex == BSP_MIL1553B_INVALID_HANDLE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BRtFlexIo_CreateRt(BusIfcUnitHandle, RtAddress, rtIndex, Success);

         if (*Success == BSP_CONSTANTS_TRUE)
         {
            BSP_Mil1553BRt_Context.Rts[rtIndex].InUse            = BSP_CONSTANTS_TRUE;
            BSP_Mil1553BRt_Context.Rts[rtIndex].BusIfcUnitHandle = BusIfcUnitHandle;
            BSP_Mil1553BRt_Context.Rts[rtIndex].RtAddress        = RtAddress;

            *RtHandle = rtIndex;
         }

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }
}


void
BSP_Mil1553BRt_ActivateRts(BSP_Types_Uint32  BusIfcUnitHandle,
                           BSP_Types_Boolean *Success)
{
   BSP_Mil1553B_ModuleType moduleType        = BSP_Mil1553B_ModuleUnknown;
   BSP_Types_Boolean       moduleTypeSuccess = BSP_CONSTANTS_FALSE;

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if (Success == BSP_CONSTANTS_NULL)
   {
      return;
   }

   BSP_Mil1553BInternal_GetBusIfcUnitModuleType(BusIfcUnitHandle, &moduleType, &moduleTypeSuccess);

   if (moduleTypeSuccess != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BRtFlexIo_ActivateRts(BusIfcUnitHandle, Success);

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }
}


void
BSP_Mil1553BRt_DeactivateRts(BSP_Types_Uint32  BusIfcUnitHandle,
                             BSP_Types_Boolean *Success)
{
   BSP_Mil1553B_ModuleType moduleType        = BSP_Mil1553B_ModuleUnknown;
   BSP_Types_Boolean       moduleTypeSuccess = BSP_CONSTANTS_FALSE;

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if (Success == BSP_CONSTANTS_NULL)
   {
      return;
   }

   BSP_Mil1553BInternal_GetBusIfcUnitModuleType(BusIfcUnitHandle, &moduleType, &moduleTypeSuccess);

   if (moduleTypeSuccess != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BRtFlexIo_DeactivateRts(BusIfcUnitHandle, Success);

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }
}


void
BSP_Mil1553BRt_CreateMessage(BSP_Types_Uint32                   RtHandle,
                             BSP_Mil1553BRt_MessageDirectionType Direction,
                             BSP_Types_Uint32                   SubAddress,
                             BSP_Types_Uint32                   WordCount,
                             BSP_Types_Uint32                   *MessageHandle,
                             BSP_Types_Boolean                  *Success)
{
   BSP_Mil1553B_ModuleType moduleType        = BSP_Mil1553B_ModuleUnknown;
   BSP_Types_Boolean       moduleTypeSuccess = BSP_CONSTANTS_FALSE;
   BSP_Types_Uint32        messageIndex;
   BSP_Types_Uint32        dataIndex;

   if (MessageHandle != BSP_CONSTANTS_NULL)
   {
      *MessageHandle = BSP_MIL1553B_INVALID_MESSAGE_HANDLE;
   }

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if ((MessageHandle == BSP_CONSTANTS_NULL) || (Success == BSP_CONSTANTS_NULL))
   {
      return;
   }

   if ((BSP_Mil1553BRt_IsRtHandleValid(RtHandle) != BSP_CONSTANTS_TRUE) ||
       (WordCount > BSP_MIL1553B_MAX_MSG_SIZE))
   {
      return;
   }

   BSP_Mil1553BInternal_GetBusIfcUnitModuleType(
      BSP_Mil1553BRt_Context.Rts[RtHandle].BusIfcUnitHandle, &moduleType, &moduleTypeSuccess);

   if (moduleTypeSuccess != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   messageIndex = BSP_Mil1553BRt_FindFreeMessage();

   if (messageIndex == BSP_MIL1553B_INVALID_MESSAGE_HANDLE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BRtFlexIo_CreateMessage(RtHandle, Direction, SubAddress, WordCount, messageIndex, Success);

         if (*Success == BSP_CONSTANTS_TRUE)
         {
            BSP_Mil1553BRt_Context.Messages[messageIndex].InUse    = BSP_CONSTANTS_TRUE;
            BSP_Mil1553BRt_Context.Messages[messageIndex].RtHandle = RtHandle;
            BSP_Mil1553BRt_Context.Messages[messageIndex].Direction = Direction;
            BSP_Mil1553BRt_Context.Messages[messageIndex].SubAddress = SubAddress;
            BSP_Mil1553BRt_Context.Messages[messageIndex].WordCount  = WordCount;
            BSP_Mil1553BRt_Context.Messages[messageIndex].NumberOfTransmissionsSinceLastWrite = 0u;
            BSP_Mil1553BRt_Context.Messages[messageIndex].NumberOfReceptionsSinceLastRead    = 0u;
            BSP_Mil1553BRt_Context.Messages[messageIndex].RtMessageStatusWord = 0u;
            BSP_Mil1553BRt_Context.Messages[messageIndex].RtStatusWord        = 0u;

            for (dataIndex = 0u; dataIndex < BSP_MIL1553B_MAX_MSG_SIZE; dataIndex++)
            {
               BSP_Mil1553BRt_Context.Messages[messageIndex].Data[dataIndex] = 0u;
            }

            *MessageHandle = messageIndex;
         }

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }
}


void
BSP_Mil1553BRt_WriteMessageData(BSP_Types_Uint32  MessageHandle,
                                BSP_Types_Uint16  Data[BSP_MIL1553B_MAX_MSG_SIZE],
                                BSP_Types_Uint32  *NumberOfTransmissionsSinceLastWrite,
                                BSP_Types_Boolean *Success)
{
   BSP_Mil1553B_ModuleType moduleType        = BSP_Mil1553B_ModuleUnknown;
   BSP_Types_Boolean       moduleTypeSuccess = BSP_CONSTANTS_FALSE;
   BSP_Types_Uint32        dataIndex;

   if (NumberOfTransmissionsSinceLastWrite != BSP_CONSTANTS_NULL)
   {
      *NumberOfTransmissionsSinceLastWrite = 0u;
   }

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if ((Data == BSP_CONSTANTS_NULL) || (Success == BSP_CONSTANTS_NULL))
   {
      return;
   }

   if (BSP_Mil1553BRt_IsMessageHandleValid(MessageHandle) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   for (dataIndex = 0u; dataIndex < BSP_Mil1553BRt_Context.Messages[MessageHandle].WordCount; dataIndex++)
   {
      BSP_Mil1553BRt_Context.Messages[MessageHandle].Data[dataIndex] = Data[dataIndex];
   }

   BSP_Mil1553BInternal_GetBusIfcUnitModuleType(
      BSP_Mil1553BRt_Context.Rts[BSP_Mil1553BRt_Context.Messages[MessageHandle].RtHandle].BusIfcUnitHandle,
      &moduleType, &moduleTypeSuccess);

   if (moduleTypeSuccess != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BRtFlexIo_WriteMessageData(
            MessageHandle,
            BSP_Mil1553BRt_Context.Messages[MessageHandle].Data,
            &BSP_Mil1553BRt_Context.Messages[MessageHandle].NumberOfTransmissionsSinceLastWrite,
            Success);

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }

   if ((*Success == BSP_CONSTANTS_TRUE) && (NumberOfTransmissionsSinceLastWrite != BSP_CONSTANTS_NULL))
   {
      *NumberOfTransmissionsSinceLastWrite =
         BSP_Mil1553BRt_Context.Messages[MessageHandle].NumberOfTransmissionsSinceLastWrite;
   }
}


void
BSP_Mil1553BRt_ReadMessageData(BSP_Types_Uint32  MessageHandle,
                               BSP_Types_Uint16  Data[BSP_MIL1553B_MAX_MSG_SIZE],
                               BSP_Types_Uint32  *NumberOfReceptionsSinceLastRead,
                               BSP_Types_Boolean *Success)
{
   BSP_Mil1553B_ModuleType moduleType        = BSP_Mil1553B_ModuleUnknown;
   BSP_Types_Boolean       moduleTypeSuccess = BSP_CONSTANTS_FALSE;
   BSP_Types_Uint32        dataIndex;

   if (NumberOfReceptionsSinceLastRead != BSP_CONSTANTS_NULL)
   {
      *NumberOfReceptionsSinceLastRead = 0u;
   }

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if ((Data == BSP_CONSTANTS_NULL) || (Success == BSP_CONSTANTS_NULL))
   {
      return;
   }

   if (BSP_Mil1553BRt_IsMessageHandleValid(MessageHandle) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   BSP_Mil1553BInternal_GetBusIfcUnitModuleType(
      BSP_Mil1553BRt_Context.Rts[BSP_Mil1553BRt_Context.Messages[MessageHandle].RtHandle].BusIfcUnitHandle,
      &moduleType, &moduleTypeSuccess);

   if (moduleTypeSuccess != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BRtFlexIo_ReadMessageData(
            MessageHandle,
            BSP_Mil1553BRt_Context.Messages[MessageHandle].Data,
            &BSP_Mil1553BRt_Context.Messages[MessageHandle].NumberOfReceptionsSinceLastRead,
            Success);

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }

   if (*Success == BSP_CONSTANTS_TRUE)
   {
      for (dataIndex = 0u; dataIndex < BSP_Mil1553BRt_Context.Messages[MessageHandle].WordCount; dataIndex++)
      {
         Data[dataIndex] = BSP_Mil1553BRt_Context.Messages[MessageHandle].Data[dataIndex];
      }

      if (NumberOfReceptionsSinceLastRead != BSP_CONSTANTS_NULL)
      {
         *NumberOfReceptionsSinceLastRead =
            BSP_Mil1553BRt_Context.Messages[MessageHandle].NumberOfReceptionsSinceLastRead;
      }
   }
}


void
BSP_Mil1553BRt_ReadMessageStatus(BSP_Types_Uint32  MessageHandle,
                                 BSP_Types_Uint16  *RtMessageStatusWord,
                                 BSP_Types_Uint16  *RtStatusWord,
                                 BSP_Types_Boolean *Success)
{
   BSP_Mil1553B_ModuleType moduleType        = BSP_Mil1553B_ModuleUnknown;
   BSP_Types_Boolean       moduleTypeSuccess = BSP_CONSTANTS_FALSE;

   if (RtMessageStatusWord != BSP_CONSTANTS_NULL)
   {
      *RtMessageStatusWord = 0u;
   }

   if (RtStatusWord != BSP_CONSTANTS_NULL)
   {
      *RtStatusWord = 0u;
   }

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if ((RtMessageStatusWord == BSP_CONSTANTS_NULL) ||
       (RtStatusWord == BSP_CONSTANTS_NULL) ||
       (Success == BSP_CONSTANTS_NULL))
   {
      return;
   }

   if (BSP_Mil1553BRt_IsMessageHandleValid(MessageHandle) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   BSP_Mil1553BInternal_GetBusIfcUnitModuleType(
      BSP_Mil1553BRt_Context.Rts[BSP_Mil1553BRt_Context.Messages[MessageHandle].RtHandle].BusIfcUnitHandle,
      &moduleType, &moduleTypeSuccess);

   if (moduleTypeSuccess != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BRtFlexIo_ReadMessageStatus(
            MessageHandle,
            &BSP_Mil1553BRt_Context.Messages[MessageHandle].RtMessageStatusWord,
            &BSP_Mil1553BRt_Context.Messages[MessageHandle].RtStatusWord,
            Success);

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }

   if (*Success == BSP_CONSTANTS_TRUE)
   {
      *RtMessageStatusWord = BSP_Mil1553BRt_Context.Messages[MessageHandle].RtMessageStatusWord;
      *RtStatusWord        = BSP_Mil1553BRt_Context.Messages[MessageHandle].RtStatusWord;
   }
}
