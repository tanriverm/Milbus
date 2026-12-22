#include "BSP_Types.h"
#include "BSP_Mil1553BBc.h"
#include "BSP_Mil1553BInternal.h"
#include "BSP_Mil1553BBcFlexIo.h"
#include "BSP_MemoryOperations.h"
#include "BSP_CpuId.h"
#include "BSP_Constants.h"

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

   BSP_Types_Boolean              InUse;
   BSP_Types_Uint32               BusIfcUnitHandle;
   BSP_Mil1553BBc_RetryPolicyType RetryPolicy;
   BSP_Types_Uint32               ResponseTimeoutMicroSeconds;

} BSP_Mil1553BBc_BcContextType;


typedef struct {

   BSP_Types_Boolean InUse;
   BSP_Types_Uint32  BcHandle;
   BSP_Types_Uint32  MinorFramePeriodMicroSeconds;
   BSP_Types_Uint32  MinorFrameHandles[BSP_MIL1553B_MAX_NUMBER_OF_MINOR_FRAMES];
   BSP_Types_Uint32  NumberOfMinorFrames;

} BSP_Mil1553BBc_MajorFrameContextType;


typedef struct {

   BSP_Types_Boolean InUse;
   BSP_Types_Uint32  BcHandle;
   BSP_Types_Uint32  InstructionHandles[BSP_MIL1553B_MAX_NUMBER_OF_INSTRUCTIONS];
   BSP_Types_Uint32  NumberOfInstructions;

} BSP_Mil1553BBc_MinorFrameContextType;


typedef struct {

   BSP_Types_Boolean                 InUse;
   BSP_Types_Uint32                  MinorFrameHandle;
   BSP_Mil1553BBc_InstructionKindType InstructionKind;
   BSP_Types_Uint32                  DelayTimeToNextInstructionMicroSeconds;
   BSP_Types_Uint32                  MessageHandle;

} BSP_Mil1553BBc_InstructionContextType;


typedef struct {

   BSP_Types_Boolean                  InUse;
   BSP_Types_Uint32                   BcHandle;
   BSP_Types_Boolean                  IsRtToRt;
   BSP_Mil1553BBc_MessageKindType     MessageKind;
   BSP_Types_Uint32                   RtAddress;
   BSP_Types_Uint32                   RtSubAddress;
   BSP_Types_Uint32                   ReceiveRtAddress;
   BSP_Types_Uint32                   ReceiveRtSubAddress;
   BSP_Types_Uint32                   WordCount;
   BSP_Types_Boolean                  UseRetryPolicy;
   BSP_Types_Uint32                   TimeToNextInstructionMicroSeconds;
   BSP_Mil1553BBc_TransferChannelType TransferChannel;
   BSP_Types_Uint16                   Data[BSP_MIL1553B_MAX_MSG_SIZE];
   BSP_Types_Boolean                  RespondedLastTransfer;
   BSP_Types_Uint16                   RtMessageStatusWord;
   BSP_Types_Uint16                   RtMessageStatusWordRx;
   BSP_Types_Uint16                   RtMessageStatusWordTx;
   BSP_Types_Uint16                   BcStatusWord;

} BSP_Mil1553BBc_MessageContextType;


typedef struct {

   BSP_Mil1553B_HealthStatusType          HealthStatus;
   BSP_Mil1553BBc_BcContextType           Bcs[BSP_MIL1553B_MAX_NUMBER_OF_BCS];
   BSP_Mil1553BBc_MajorFrameContextType   MajorFrames[BSP_MIL1553B_MAX_NUMBER_OF_MAJOR_FRAMES];
   BSP_Mil1553BBc_MinorFrameContextType   MinorFrames[BSP_MIL1553B_MAX_NUMBER_OF_MINOR_FRAMES];
   BSP_Mil1553BBc_InstructionContextType  Instructions[BSP_MIL1553B_MAX_NUMBER_OF_INSTRUCTIONS];
   BSP_Mil1553BBc_MessageContextType      Messages[BSP_MIL1553B_MAX_NUMBER_OF_MESSAGES];

} BSP_Mil1553BBc_ContextType;


COMPILER_WARNING_DEFINITION_IN_HEADER_FILE
#include "BSP_Mil1553BConfigConstants.inc"
COMPILER_WARNING_END_DEFINITION_IN_HEADER_FILE

COMPILER_WARNING_DEFINITION_IN_HEADER_FILE
#include "BSP_Mil1553BIpi1553ConfigConstants.inc"
COMPILER_WARNING_END_DEFINITION_IN_HEADER_FILE


static BSP_Mil1553BBc_ContextType BSP_Mil1553BBc_Context;


static BSP_Types_Boolean
BSP_Mil1553BBc_IsBcHandleValid(BSP_Types_Uint32 BcHandle)
{
   BSP_Types_Boolean isValid = BSP_CONSTANTS_FALSE;

   if ((BcHandle < BSP_MIL1553B_MAX_NUMBER_OF_BCS) &&
       (BSP_Mil1553BBc_Context.Bcs[BcHandle].InUse == BSP_CONSTANTS_TRUE))
   {
      isValid = BSP_CONSTANTS_TRUE;
   }

   return isValid;
}


static BSP_Types_Boolean
BSP_Mil1553BBc_IsMajorFrameHandleValid(BSP_Types_Uint32 MajorFrameHandle)
{
   BSP_Types_Boolean isValid = BSP_CONSTANTS_FALSE;

   if ((MajorFrameHandle < BSP_MIL1553B_MAX_NUMBER_OF_MAJOR_FRAMES) &&
       (BSP_Mil1553BBc_Context.MajorFrames[MajorFrameHandle].InUse == BSP_CONSTANTS_TRUE))
   {
      isValid = BSP_CONSTANTS_TRUE;
   }

   return isValid;
}


static BSP_Types_Boolean
BSP_Mil1553BBc_IsMinorFrameHandleValid(BSP_Types_Uint32 MinorFrameHandle)
{
   BSP_Types_Boolean isValid = BSP_CONSTANTS_FALSE;

   if ((MinorFrameHandle < BSP_MIL1553B_MAX_NUMBER_OF_MINOR_FRAMES) &&
       (BSP_Mil1553BBc_Context.MinorFrames[MinorFrameHandle].InUse == BSP_CONSTANTS_TRUE))
   {
      isValid = BSP_CONSTANTS_TRUE;
   }

   return isValid;
}


static BSP_Types_Boolean
BSP_Mil1553BBc_IsInstructionHandleValid(BSP_Types_Uint32 InstructionHandle)
{
   BSP_Types_Boolean isValid = BSP_CONSTANTS_FALSE;

   if ((InstructionHandle < BSP_MIL1553B_MAX_NUMBER_OF_INSTRUCTIONS) &&
       (BSP_Mil1553BBc_Context.Instructions[InstructionHandle].InUse == BSP_CONSTANTS_TRUE))
   {
      isValid = BSP_CONSTANTS_TRUE;
   }

   return isValid;
}


static BSP_Types_Boolean
BSP_Mil1553BBc_IsMessageHandleValid(BSP_Types_Uint32 MessageHandle)
{
   BSP_Types_Boolean isValid = BSP_CONSTANTS_FALSE;

   if ((MessageHandle < BSP_MIL1553B_MAX_NUMBER_OF_MESSAGES) &&
       (BSP_Mil1553BBc_Context.Messages[MessageHandle].InUse == BSP_CONSTANTS_TRUE))
   {
      isValid = BSP_CONSTANTS_TRUE;
   }

   return isValid;
}


static BSP_Types_Uint32
BSP_Mil1553BBc_FindFreeBc(void)
{
   BSP_Types_Uint32 index;
   BSP_Types_Uint32 freeIndex = BSP_MIL1553B_INVALID_HANDLE;

   for (index = 0u; index < BSP_MIL1553B_MAX_NUMBER_OF_BCS; index++)
   {
      if (BSP_Mil1553BBc_Context.Bcs[index].InUse == BSP_CONSTANTS_FALSE)
      {
         freeIndex = index;
         break;
      }
   }

   return freeIndex;
}


static BSP_Types_Uint32
BSP_Mil1553BBc_FindFreeMajorFrame(void)
{
   BSP_Types_Uint32 index;
   BSP_Types_Uint32 freeIndex = BSP_MIL1553B_INVALID_HANDLE;

   for (index = 0u; index < BSP_MIL1553B_MAX_NUMBER_OF_MAJOR_FRAMES; index++)
   {
      if (BSP_Mil1553BBc_Context.MajorFrames[index].InUse == BSP_CONSTANTS_FALSE)
      {
         freeIndex = index;
         break;
      }
   }

   return freeIndex;
}


static BSP_Types_Uint32
BSP_Mil1553BBc_FindFreeMinorFrame(void)
{
   BSP_Types_Uint32 index;
   BSP_Types_Uint32 freeIndex = BSP_MIL1553B_INVALID_HANDLE;

   for (index = 0u; index < BSP_MIL1553B_MAX_NUMBER_OF_MINOR_FRAMES; index++)
   {
      if (BSP_Mil1553BBc_Context.MinorFrames[index].InUse == BSP_CONSTANTS_FALSE)
      {
         freeIndex = index;
         break;
      }
   }

   return freeIndex;
}


static BSP_Types_Uint32
BSP_Mil1553BBc_FindFreeInstruction(void)
{
   BSP_Types_Uint32 index;
   BSP_Types_Uint32 freeIndex = BSP_MIL1553B_INVALID_HANDLE;

   for (index = 0u; index < BSP_MIL1553B_MAX_NUMBER_OF_INSTRUCTIONS; index++)
   {
      if (BSP_Mil1553BBc_Context.Instructions[index].InUse == BSP_CONSTANTS_FALSE)
      {
         freeIndex = index;
         break;
      }
   }

   return freeIndex;
}


static BSP_Types_Uint32
BSP_Mil1553BBc_FindFreeMessage(void)
{
   BSP_Types_Uint32 index;
   BSP_Types_Uint32 freeIndex = BSP_MIL1553B_INVALID_MESSAGE_HANDLE;

   for (index = 0u; index < BSP_MIL1553B_MAX_NUMBER_OF_MESSAGES; index++)
   {
      if (BSP_Mil1553BBc_Context.Messages[index].InUse == BSP_CONSTANTS_FALSE)
      {
         freeIndex = index;
         break;
      }
   }

   return freeIndex;
}


static BSP_Types_Boolean
BSP_Mil1553BBc_GetBcModuleType(BSP_Types_Uint32         BcHandle,
                               BSP_Mil1553B_ModuleType *ModuleType)
{
   BSP_Types_Boolean success = BSP_CONSTANTS_FALSE;

   if (BSP_Mil1553BBc_IsBcHandleValid(BcHandle) == BSP_CONSTANTS_TRUE)
   {
      BSP_Mil1553BInternal_GetBusIfcUnitModuleType(
         BSP_Mil1553BBc_Context.Bcs[BcHandle].BusIfcUnitHandle, ModuleType, &success);
   }

   return success;
}


void
BSP_Mil1553BBc_Init(void)
{
   BSP_Types_Uint32 index;

   for (index = 0u; index < BSP_MIL1553B_MAX_NUMBER_OF_BCS; index++)
   {
      BSP_Mil1553BBc_Context.Bcs[index].InUse = BSP_CONSTANTS_FALSE;
   }

   for (index = 0u; index < BSP_MIL1553B_MAX_NUMBER_OF_MAJOR_FRAMES; index++)
   {
      BSP_Mil1553BBc_Context.MajorFrames[index].InUse = BSP_CONSTANTS_FALSE;
   }

   for (index = 0u; index < BSP_MIL1553B_MAX_NUMBER_OF_MINOR_FRAMES; index++)
   {
      BSP_Mil1553BBc_Context.MinorFrames[index].InUse = BSP_CONSTANTS_FALSE;
   }

   for (index = 0u; index < BSP_MIL1553B_MAX_NUMBER_OF_INSTRUCTIONS; index++)
   {
      BSP_Mil1553BBc_Context.Instructions[index].InUse = BSP_CONSTANTS_FALSE;
   }

   for (index = 0u; index < BSP_MIL1553B_MAX_NUMBER_OF_MESSAGES; index++)
   {
      BSP_Mil1553BBc_Context.Messages[index].InUse = BSP_CONSTANTS_FALSE;
   }

   BSP_Mil1553BBcFlexIo_Init();
}


void
BSP_Mil1553BInternal_Init(void)
{
   BSP_Mil1553B_Init();
   BSP_Mil1553BRt_Init();
   BSP_Mil1553BBc_Init();
}


void
BSP_Mil1553BBc_CreateBc(BSP_Types_Uint32                BusIfcUnitHandle,
                        BSP_Mil1553BBc_RetryPolicyType  RetryPolicy,
                        BSP_Types_Uint32                ResponseTimeoutMicroSeconds,
                        BSP_Types_Uint32                *BcHandle,
                        BSP_Types_Boolean               *Success)
{
   BSP_Mil1553B_ModuleType moduleType        = BSP_Mil1553B_ModuleUnknown;
   BSP_Types_Boolean       moduleTypeSuccess = BSP_CONSTANTS_FALSE;
   BSP_Types_Uint32        bcIndex;

   if (BcHandle != BSP_CONSTANTS_NULL)
   {
      *BcHandle = BSP_MIL1553B_INVALID_HANDLE;
   }

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if ((BcHandle == BSP_CONSTANTS_NULL) || (Success == BSP_CONSTANTS_NULL))
   {
      return;
   }

   BSP_Mil1553BInternal_GetBusIfcUnitModuleType(BusIfcUnitHandle, &moduleType, &moduleTypeSuccess);

   if (moduleTypeSuccess != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   bcIndex = BSP_Mil1553BBc_FindFreeBc();

   if (bcIndex == BSP_MIL1553B_INVALID_HANDLE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BBcFlexIo_CreateBc(
            BusIfcUnitHandle, RetryPolicy, ResponseTimeoutMicroSeconds, bcIndex, Success);

         if (*Success == BSP_CONSTANTS_TRUE)
         {
            BSP_Mil1553BBc_Context.Bcs[bcIndex].InUse                        = BSP_CONSTANTS_TRUE;
            BSP_Mil1553BBc_Context.Bcs[bcIndex].BusIfcUnitHandle             = BusIfcUnitHandle;
            BSP_Mil1553BBc_Context.Bcs[bcIndex].RetryPolicy                  = RetryPolicy;
            BSP_Mil1553BBc_Context.Bcs[bcIndex].ResponseTimeoutMicroSeconds  = ResponseTimeoutMicroSeconds;

            *BcHandle = bcIndex;
         }

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }
}


void
BSP_Mil1553BBc_CreateMajorFrame(BSP_Types_Uint32  BcHandle,
                                BSP_Types_Uint32  MinorFramePeriodMicroSeconds,
                                BSP_Types_Uint32  *MajorFrameHandle,
                                BSP_Types_Boolean *Success)
{
   BSP_Mil1553B_ModuleType moduleType = BSP_Mil1553B_ModuleUnknown;
   BSP_Types_Uint32        majorFrameIndex;

   if (MajorFrameHandle != BSP_CONSTANTS_NULL)
   {
      *MajorFrameHandle = BSP_MIL1553B_INVALID_HANDLE;
   }

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if ((MajorFrameHandle == BSP_CONSTANTS_NULL) || (Success == BSP_CONSTANTS_NULL))
   {
      return;
   }

   if (BSP_Mil1553BBc_GetBcModuleType(BcHandle, &moduleType) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   majorFrameIndex = BSP_Mil1553BBc_FindFreeMajorFrame();

   if (majorFrameIndex == BSP_MIL1553B_INVALID_HANDLE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BBcFlexIo_CreateMajorFrame(
            BcHandle, MinorFramePeriodMicroSeconds, majorFrameIndex, Success);

         if (*Success == BSP_CONSTANTS_TRUE)
         {
            BSP_Mil1553BBc_Context.MajorFrames[majorFrameIndex].InUse = BSP_CONSTANTS_TRUE;
            BSP_Mil1553BBc_Context.MajorFrames[majorFrameIndex].BcHandle = BcHandle;
            BSP_Mil1553BBc_Context.MajorFrames[majorFrameIndex].MinorFramePeriodMicroSeconds =
               MinorFramePeriodMicroSeconds;
            BSP_Mil1553BBc_Context.MajorFrames[majorFrameIndex].NumberOfMinorFrames = 0u;

            *MajorFrameHandle = majorFrameIndex;
         }

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }
}


void
BSP_Mil1553BBc_LoadMajorFrame(BSP_Types_Uint32  BcHandle,
                              BSP_Types_Uint32  MajorFrameHandle,
                              BSP_Types_Boolean *Success)
{
   BSP_Mil1553B_ModuleType moduleType = BSP_Mil1553B_ModuleUnknown;

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if (Success == BSP_CONSTANTS_NULL)
   {
      return;
   }

   if ((BSP_Mil1553BBc_IsMajorFrameHandleValid(MajorFrameHandle) != BSP_CONSTANTS_TRUE) ||
       (BSP_Mil1553BBc_Context.MajorFrames[MajorFrameHandle].BcHandle != BcHandle))
   {
      return;
   }

   if (BSP_Mil1553BBc_GetBcModuleType(BcHandle, &moduleType) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BBcFlexIo_LoadMajorFrame(BcHandle, MajorFrameHandle, Success);

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }
}


void
BSP_Mil1553BBc_StartOperation(BSP_Types_Uint32  BcHandle,
                              BSP_Types_Boolean *Success)
{
   BSP_Mil1553B_ModuleType moduleType = BSP_Mil1553B_ModuleUnknown;

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if (Success == BSP_CONSTANTS_NULL)
   {
      return;
   }

   if (BSP_Mil1553BBc_GetBcModuleType(BcHandle, &moduleType) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BBcFlexIo_StartOperation(BcHandle, Success);

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }
}


void
BSP_Mil1553BBc_StopOperation(BSP_Types_Uint32                 BcHandle,
                             BSP_Mil1553BBc_StopOperationType  StopOperation,
                             BSP_Types_Boolean                *Success)
{
   BSP_Mil1553B_ModuleType moduleType = BSP_Mil1553B_ModuleUnknown;

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if (Success == BSP_CONSTANTS_NULL)
   {
      return;
   }

   if (BSP_Mil1553BBc_GetBcModuleType(BcHandle, &moduleType) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BBcFlexIo_StopOperation(BcHandle, StopOperation, Success);

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }
}


void
BSP_Mil1553BBc_TriggerMajorFrame(BSP_Types_Uint32  BcHandle,
                                 BSP_Types_Boolean *Success)
{
   BSP_Mil1553B_ModuleType moduleType = BSP_Mil1553B_ModuleUnknown;

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if (Success == BSP_CONSTANTS_NULL)
   {
      return;
   }

   if (BSP_Mil1553BBc_GetBcModuleType(BcHandle, &moduleType) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BBcFlexIo_TriggerMajorFrame(BcHandle, Success);

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }
}


void
BSP_Mil1553BBc_CreateMinorFrame(BSP_Types_Uint32  BcHandle,
                                BSP_Types_Uint32  *MinorFrameHandle,
                                BSP_Types_Boolean *Success)
{
   BSP_Mil1553B_ModuleType moduleType = BSP_Mil1553B_ModuleUnknown;
   BSP_Types_Uint32        minorFrameIndex;

   if (MinorFrameHandle != BSP_CONSTANTS_NULL)
   {
      *MinorFrameHandle = BSP_MIL1553B_INVALID_HANDLE;
   }

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if ((MinorFrameHandle == BSP_CONSTANTS_NULL) || (Success == BSP_CONSTANTS_NULL))
   {
      return;
   }

   if (BSP_Mil1553BBc_GetBcModuleType(BcHandle, &moduleType) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   minorFrameIndex = BSP_Mil1553BBc_FindFreeMinorFrame();

   if (minorFrameIndex == BSP_MIL1553B_INVALID_HANDLE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BBcFlexIo_CreateMinorFrame(BcHandle, minorFrameIndex, Success);

         if (*Success == BSP_CONSTANTS_TRUE)
         {
            BSP_Mil1553BBc_Context.MinorFrames[minorFrameIndex].InUse        = BSP_CONSTANTS_TRUE;
            BSP_Mil1553BBc_Context.MinorFrames[minorFrameIndex].BcHandle     = BcHandle;
            BSP_Mil1553BBc_Context.MinorFrames[minorFrameIndex].NumberOfInstructions = 0u;

            *MinorFrameHandle = minorFrameIndex;
         }

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }
}


void
BSP_Mil1553BBc_AddMinorFrame(BSP_Types_Uint32  MajorFrameHandle,
                             BSP_Types_Uint32  MinorFrameHandle,
                             BSP_Types_Boolean *Success)
{
   BSP_Mil1553B_ModuleType moduleType = BSP_Mil1553B_ModuleUnknown;
   BSP_Types_Uint32        bcHandle;
   BSP_Types_Uint32        count;

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if (Success == BSP_CONSTANTS_NULL)
   {
      return;
   }

   if ((BSP_Mil1553BBc_IsMajorFrameHandleValid(MajorFrameHandle) != BSP_CONSTANTS_TRUE) ||
       (BSP_Mil1553BBc_IsMinorFrameHandleValid(MinorFrameHandle) != BSP_CONSTANTS_TRUE))
   {
      return;
   }

   if (BSP_Mil1553BBc_Context.MajorFrames[MajorFrameHandle].BcHandle !=
       BSP_Mil1553BBc_Context.MinorFrames[MinorFrameHandle].BcHandle)
   {
      return;
   }

   count = BSP_Mil1553BBc_Context.MajorFrames[MajorFrameHandle].NumberOfMinorFrames;

   if (count >= BSP_MIL1553B_MAX_NUMBER_OF_MINOR_FRAMES)
   {
      return;
   }

   bcHandle = BSP_Mil1553BBc_Context.MajorFrames[MajorFrameHandle].BcHandle;

   if (BSP_Mil1553BBc_GetBcModuleType(bcHandle, &moduleType) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BBcFlexIo_AddMinorFrame(MajorFrameHandle, MinorFrameHandle, Success);

         if (*Success == BSP_CONSTANTS_TRUE)
         {
            BSP_Mil1553BBc_Context.MajorFrames[MajorFrameHandle].MinorFrameHandles[count] = MinorFrameHandle;
            BSP_Mil1553BBc_Context.MajorFrames[MajorFrameHandle].NumberOfMinorFrames = count + 1u;
         }

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }
}


void
BSP_Mil1553BBc_CreateInstruction(BSP_Types_Uint32                  MinorFrameHandle,
                                 BSP_Mil1553BBc_InstructionKindType InstructionKind,
                                 BSP_Types_Uint32                  DelayTimeToNextInstructionMicroSeconds,
                                 BSP_Types_Uint32                  MessageHandle,
                                 BSP_Types_Uint32                  *InstructionHandle,
                                 BSP_Types_Boolean                 *Success)
{
   BSP_Mil1553B_ModuleType moduleType = BSP_Mil1553B_ModuleUnknown;
   BSP_Types_Uint32        instructionIndex;
   BSP_Types_Uint32        bcHandle;

   if (InstructionHandle != BSP_CONSTANTS_NULL)
   {
      *InstructionHandle = BSP_MIL1553B_INVALID_HANDLE;
   }

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if ((InstructionHandle == BSP_CONSTANTS_NULL) || (Success == BSP_CONSTANTS_NULL))
   {
      return;
   }

   if (BSP_Mil1553BBc_IsMinorFrameHandleValid(MinorFrameHandle) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   if ((InstructionKind == BSP_Mil1553BBc_InstructionKindTransfer) &&
       (BSP_Mil1553BBc_IsMessageHandleValid(MessageHandle) != BSP_CONSTANTS_TRUE))
   {
      return;
   }

   bcHandle = BSP_Mil1553BBc_Context.MinorFrames[MinorFrameHandle].BcHandle;

   if (BSP_Mil1553BBc_GetBcModuleType(bcHandle, &moduleType) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   instructionIndex = BSP_Mil1553BBc_FindFreeInstruction();

   if (instructionIndex == BSP_MIL1553B_INVALID_HANDLE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BBcFlexIo_CreateInstruction(
            MinorFrameHandle, InstructionKind, DelayTimeToNextInstructionMicroSeconds,
            MessageHandle, instructionIndex, Success);

         if (*Success == BSP_CONSTANTS_TRUE)
         {
            BSP_Mil1553BBc_Context.Instructions[instructionIndex].InUse = BSP_CONSTANTS_TRUE;
            BSP_Mil1553BBc_Context.Instructions[instructionIndex].MinorFrameHandle = MinorFrameHandle;
            BSP_Mil1553BBc_Context.Instructions[instructionIndex].InstructionKind = InstructionKind;
            BSP_Mil1553BBc_Context.Instructions[instructionIndex].DelayTimeToNextInstructionMicroSeconds =
               DelayTimeToNextInstructionMicroSeconds;
            BSP_Mil1553BBc_Context.Instructions[instructionIndex].MessageHandle = MessageHandle;

            *InstructionHandle = instructionIndex;
         }

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }
}


void
BSP_Mil1553BBc_AddInstruction(BSP_Types_Uint32  MinorFrameHandle,
                              BSP_Types_Uint32  InstructionHandle,
                              BSP_Types_Boolean *Success)
{
   BSP_Mil1553B_ModuleType moduleType = BSP_Mil1553B_ModuleUnknown;
   BSP_Types_Uint32        bcHandle;
   BSP_Types_Uint32        count;

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if (Success == BSP_CONSTANTS_NULL)
   {
      return;
   }

   if ((BSP_Mil1553BBc_IsMinorFrameHandleValid(MinorFrameHandle) != BSP_CONSTANTS_TRUE) ||
       (BSP_Mil1553BBc_IsInstructionHandleValid(InstructionHandle) != BSP_CONSTANTS_TRUE))
   {
      return;
   }

   if (BSP_Mil1553BBc_Context.Instructions[InstructionHandle].MinorFrameHandle != MinorFrameHandle)
   {
      return;
   }

   count = BSP_Mil1553BBc_Context.MinorFrames[MinorFrameHandle].NumberOfInstructions;

   if (count >= BSP_MIL1553B_MAX_NUMBER_OF_INSTRUCTIONS)
   {
      return;
   }

   bcHandle = BSP_Mil1553BBc_Context.MinorFrames[MinorFrameHandle].BcHandle;

   if (BSP_Mil1553BBc_GetBcModuleType(bcHandle, &moduleType) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BBcFlexIo_AddInstruction(MinorFrameHandle, InstructionHandle, Success);

         if (*Success == BSP_CONSTANTS_TRUE)
         {
            BSP_Mil1553BBc_Context.MinorFrames[MinorFrameHandle].InstructionHandles[count] = InstructionHandle;
            BSP_Mil1553BBc_Context.MinorFrames[MinorFrameHandle].NumberOfInstructions = count + 1u;
         }

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }
}


void
BSP_Mil1553BBc_CreateMessage(BSP_Types_Uint32                   BcHandle,
                             BSP_Mil1553BBc_MessageKindType     MessageKind,
                             BSP_Types_Uint32                   RtAddress,
                             BSP_Types_Uint32                   RtSubAddress,
                             BSP_Types_Uint32                   WordCount,
                             BSP_Types_Boolean                  UseRetryPolicy,
                             BSP_Types_Uint32                   TimeToNextInstructionMicroSeconds,
                             BSP_Mil1553BBc_TransferChannelType TransferChannel,
                             BSP_Types_Uint32                   *MessageHandle,
                             BSP_Types_Boolean                  *Success)
{
   BSP_Mil1553B_ModuleType moduleType = BSP_Mil1553B_ModuleUnknown;
   BSP_Types_Uint32        messageIndex;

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

   if (WordCount > BSP_MIL1553B_MAX_MSG_SIZE)
   {
      return;
   }

   if (BSP_Mil1553BBc_GetBcModuleType(BcHandle, &moduleType) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   messageIndex = BSP_Mil1553BBc_FindFreeMessage();

   if (messageIndex == BSP_MIL1553B_INVALID_MESSAGE_HANDLE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BBcFlexIo_CreateMessage(
            BcHandle, MessageKind, RtAddress, RtSubAddress, WordCount, UseRetryPolicy,
            TimeToNextInstructionMicroSeconds, TransferChannel, messageIndex, Success);

         if (*Success == BSP_CONSTANTS_TRUE)
         {
            BSP_Mil1553BBc_Context.Messages[messageIndex].InUse = BSP_CONSTANTS_TRUE;
            BSP_Mil1553BBc_Context.Messages[messageIndex].BcHandle = BcHandle;
            BSP_Mil1553BBc_Context.Messages[messageIndex].IsRtToRt = BSP_CONSTANTS_FALSE;
            BSP_Mil1553BBc_Context.Messages[messageIndex].MessageKind = MessageKind;
            BSP_Mil1553BBc_Context.Messages[messageIndex].RtAddress = RtAddress;
            BSP_Mil1553BBc_Context.Messages[messageIndex].RtSubAddress = RtSubAddress;
            BSP_Mil1553BBc_Context.Messages[messageIndex].ReceiveRtAddress = 0u;
            BSP_Mil1553BBc_Context.Messages[messageIndex].ReceiveRtSubAddress = 0u;
            BSP_Mil1553BBc_Context.Messages[messageIndex].WordCount = WordCount;
            BSP_Mil1553BBc_Context.Messages[messageIndex].UseRetryPolicy = UseRetryPolicy;
            BSP_Mil1553BBc_Context.Messages[messageIndex].TimeToNextInstructionMicroSeconds =
               TimeToNextInstructionMicroSeconds;
            BSP_Mil1553BBc_Context.Messages[messageIndex].TransferChannel = TransferChannel;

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
BSP_Mil1553BBc_CreateMessageRtRt(BSP_Types_Uint32                   BcHandle,
                                 BSP_Types_Uint32                   TransmitRtAddress,
                                 BSP_Types_Uint32                   TransmitRtSubAddress,
                                 BSP_Types_Uint32                   ReceiveRtAddress,
                                 BSP_Types_Uint32                   ReceiveRtSubAddress,
                                 BSP_Types_Uint32                   WordCount,
                                 BSP_Types_Boolean                  UseRetryPolicy,
                                 BSP_Types_Uint32                   TimeToNextInstructionMicroSeconds,
                                 BSP_Mil1553BBc_TransferChannelType TransferChannel,
                                 BSP_Types_Uint32                   *MessageHandle,
                                 BSP_Types_Boolean                  *Success)
{
   BSP_Mil1553B_ModuleType moduleType = BSP_Mil1553B_ModuleUnknown;
   BSP_Types_Uint32        messageIndex;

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

   if (WordCount > BSP_MIL1553B_MAX_MSG_SIZE)
   {
      return;
   }

   if (BSP_Mil1553BBc_GetBcModuleType(BcHandle, &moduleType) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   messageIndex = BSP_Mil1553BBc_FindFreeMessage();

   if (messageIndex == BSP_MIL1553B_INVALID_MESSAGE_HANDLE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BBcFlexIo_CreateMessageRtRt(
            BcHandle, TransmitRtAddress, TransmitRtSubAddress, ReceiveRtAddress,
            ReceiveRtSubAddress, WordCount, UseRetryPolicy,
            TimeToNextInstructionMicroSeconds, TransferChannel, messageIndex, Success);

         if (*Success == BSP_CONSTANTS_TRUE)
         {
            BSP_Mil1553BBc_Context.Messages[messageIndex].InUse = BSP_CONSTANTS_TRUE;
            BSP_Mil1553BBc_Context.Messages[messageIndex].BcHandle = BcHandle;
            BSP_Mil1553BBc_Context.Messages[messageIndex].IsRtToRt = BSP_CONSTANTS_TRUE;
            BSP_Mil1553BBc_Context.Messages[messageIndex].MessageKind = BSP_Mil1553BBc_MessageKindRtToBc;
            BSP_Mil1553BBc_Context.Messages[messageIndex].RtAddress = TransmitRtAddress;
            BSP_Mil1553BBc_Context.Messages[messageIndex].RtSubAddress = TransmitRtSubAddress;
            BSP_Mil1553BBc_Context.Messages[messageIndex].ReceiveRtAddress = ReceiveRtAddress;
            BSP_Mil1553BBc_Context.Messages[messageIndex].ReceiveRtSubAddress = ReceiveRtSubAddress;
            BSP_Mil1553BBc_Context.Messages[messageIndex].WordCount = WordCount;
            BSP_Mil1553BBc_Context.Messages[messageIndex].UseRetryPolicy = UseRetryPolicy;
            BSP_Mil1553BBc_Context.Messages[messageIndex].TimeToNextInstructionMicroSeconds =
               TimeToNextInstructionMicroSeconds;
            BSP_Mil1553BBc_Context.Messages[messageIndex].TransferChannel = TransferChannel;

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
BSP_Mil1553BBc_SetMessageTransferChannel(BSP_Types_Uint32                   MessageHandle,
                                         BSP_Mil1553BBc_TransferChannelType TransferChannel,
                                         BSP_Types_Boolean                 *Success)
{
   BSP_Mil1553B_ModuleType moduleType = BSP_Mil1553B_ModuleUnknown;
   BSP_Types_Uint32        bcHandle;

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if (Success == BSP_CONSTANTS_NULL)
   {
      return;
   }

   if (BSP_Mil1553BBc_IsMessageHandleValid(MessageHandle) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   bcHandle = BSP_Mil1553BBc_Context.Messages[MessageHandle].BcHandle;

   if (BSP_Mil1553BBc_GetBcModuleType(bcHandle, &moduleType) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BBcFlexIo_SetMessageTransferChannel(MessageHandle, TransferChannel, Success);

         if (*Success == BSP_CONSTANTS_TRUE)
         {
            BSP_Mil1553BBc_Context.Messages[MessageHandle].TransferChannel = TransferChannel;
         }

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }
}


void
BSP_Mil1553BBc_WriteMessageData(BSP_Types_Uint32  MessageHandle,
                                BSP_Types_Uint16  Data[BSP_MIL1553B_MAX_MSG_SIZE],
                                BSP_Types_Boolean *RespondedLastTransfer,
                                BSP_Types_Boolean *Success)
{
   BSP_Mil1553B_ModuleType moduleType = BSP_Mil1553B_ModuleUnknown;
   BSP_Types_Uint32        dataIndex;
   BSP_Types_Uint32        bcHandle;

   if (RespondedLastTransfer != BSP_CONSTANTS_NULL)
   {
      *RespondedLastTransfer = BSP_CONSTANTS_FALSE;
   }

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if ((Data == BSP_CONSTANTS_NULL) || (Success == BSP_CONSTANTS_NULL))
   {
      return;
   }

   if (BSP_Mil1553BBc_IsMessageHandleValid(MessageHandle) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   for (dataIndex = 0u; dataIndex < BSP_Mil1553BBc_Context.Messages[MessageHandle].WordCount; dataIndex++)
   {
      BSP_Mil1553BBc_Context.Messages[MessageHandle].Data[dataIndex] = Data[dataIndex];
   }

   bcHandle = BSP_Mil1553BBc_Context.Messages[MessageHandle].BcHandle;

   if (BSP_Mil1553BBc_GetBcModuleType(bcHandle, &moduleType) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BBcFlexIo_WriteMessageData(
            MessageHandle,
            BSP_Mil1553BBc_Context.Messages[MessageHandle].Data,
            &BSP_Mil1553BBc_Context.Messages[MessageHandle].RespondedLastTransfer,
            Success);

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }

   if (*Success == BSP_CONSTANTS_TRUE)
   {
      if (RespondedLastTransfer != BSP_CONSTANTS_NULL)
      {
         *RespondedLastTransfer = BSP_Mil1553BBc_Context.Messages[MessageHandle].RespondedLastTransfer;
      }
   }
}


void
BSP_Mil1553BBc_ReadMessageData(BSP_Types_Uint32  MessageHandle,
                               BSP_Types_Uint16  Data[BSP_MIL1553B_MAX_MSG_SIZE],
                               BSP_Types_Boolean *RespondedLastTransfer,
                               BSP_Types_Boolean *Success)
{
   BSP_Mil1553B_ModuleType moduleType = BSP_Mil1553B_ModuleUnknown;
   BSP_Types_Uint32        dataIndex;
   BSP_Types_Uint32        bcHandle;

   if (RespondedLastTransfer != BSP_CONSTANTS_NULL)
   {
      *RespondedLastTransfer = BSP_CONSTANTS_FALSE;
   }

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if ((Data == BSP_CONSTANTS_NULL) || (Success == BSP_CONSTANTS_NULL))
   {
      return;
   }

   if (BSP_Mil1553BBc_IsMessageHandleValid(MessageHandle) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   bcHandle = BSP_Mil1553BBc_Context.Messages[MessageHandle].BcHandle;

   if (BSP_Mil1553BBc_GetBcModuleType(bcHandle, &moduleType) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BBcFlexIo_ReadMessageData(
            MessageHandle,
            BSP_Mil1553BBc_Context.Messages[MessageHandle].Data,
            &BSP_Mil1553BBc_Context.Messages[MessageHandle].RespondedLastTransfer,
            Success);

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }

   if (*Success == BSP_CONSTANTS_TRUE)
   {
      for (dataIndex = 0u; dataIndex < BSP_Mil1553BBc_Context.Messages[MessageHandle].WordCount; dataIndex++)
      {
         Data[dataIndex] = BSP_Mil1553BBc_Context.Messages[MessageHandle].Data[dataIndex];
      }

      if (RespondedLastTransfer != BSP_CONSTANTS_NULL)
      {
         *RespondedLastTransfer = BSP_Mil1553BBc_Context.Messages[MessageHandle].RespondedLastTransfer;
      }
   }
}


void
BSP_Mil1553BBc_ReadMessageStatusWord(BSP_Types_Uint32  MessageHandle,
                                     BSP_Types_Uint16  *RtMessageStatusWord,
                                     BSP_Types_Uint16  *BcStatusWord,
                                     BSP_Types_Boolean *Success)
{
   BSP_Mil1553B_ModuleType moduleType = BSP_Mil1553B_ModuleUnknown;
   BSP_Types_Uint32        bcHandle;

   if (RtMessageStatusWord != BSP_CONSTANTS_NULL)
   {
      *RtMessageStatusWord = 0u;
   }

   if (BcStatusWord != BSP_CONSTANTS_NULL)
   {
      *BcStatusWord = 0u;
   }

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if ((RtMessageStatusWord == BSP_CONSTANTS_NULL) ||
       (BcStatusWord == BSP_CONSTANTS_NULL) ||
       (Success == BSP_CONSTANTS_NULL))
   {
      return;
   }

   if (BSP_Mil1553BBc_IsMessageHandleValid(MessageHandle) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   bcHandle = BSP_Mil1553BBc_Context.Messages[MessageHandle].BcHandle;

   if (BSP_Mil1553BBc_GetBcModuleType(bcHandle, &moduleType) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BBcFlexIo_ReadMessageStatusWord(
            MessageHandle,
            &BSP_Mil1553BBc_Context.Messages[MessageHandle].RtMessageStatusWord,
            &BSP_Mil1553BBc_Context.Messages[MessageHandle].BcStatusWord,
            Success);

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }

   if (*Success == BSP_CONSTANTS_TRUE)
   {
      *RtMessageStatusWord = BSP_Mil1553BBc_Context.Messages[MessageHandle].RtMessageStatusWord;
      *BcStatusWord        = BSP_Mil1553BBc_Context.Messages[MessageHandle].BcStatusWord;
   }
}


void
BSP_Mil1553BBc_ReadMessageRtRtStatusWord(BSP_Types_Uint32  MessageHandle,
                                         BSP_Types_Uint16  *RtMessageStatusWordRx,
                                         BSP_Types_Uint16  *RtMessageStatusWordTx,
                                         BSP_Types_Uint16  *BcStatusWord,
                                         BSP_Types_Boolean *Success)
{
   BSP_Mil1553B_ModuleType moduleType = BSP_Mil1553B_ModuleUnknown;
   BSP_Types_Uint32        bcHandle;

   if (RtMessageStatusWordRx != BSP_CONSTANTS_NULL)
   {
      *RtMessageStatusWordRx = 0u;
   }

   if (RtMessageStatusWordTx != BSP_CONSTANTS_NULL)
   {
      *RtMessageStatusWordTx = 0u;
   }

   if (BcStatusWord != BSP_CONSTANTS_NULL)
   {
      *BcStatusWord = 0u;
   }

   if (Success != BSP_CONSTANTS_NULL)
   {
      *Success = BSP_CONSTANTS_FALSE;
   }

   if ((RtMessageStatusWordRx == BSP_CONSTANTS_NULL) ||
       (RtMessageStatusWordTx == BSP_CONSTANTS_NULL) ||
       (BcStatusWord == BSP_CONSTANTS_NULL) ||
       (Success == BSP_CONSTANTS_NULL))
   {
      return;
   }

   if (BSP_Mil1553BBc_IsMessageHandleValid(MessageHandle) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   bcHandle = BSP_Mil1553BBc_Context.Messages[MessageHandle].BcHandle;

   if (BSP_Mil1553BBc_GetBcModuleType(bcHandle, &moduleType) != BSP_CONSTANTS_TRUE)
   {
      return;
   }

   switch (moduleType)
   {
      case BSP_Mil1553B_ModuleFlexIo:

         BSP_Mil1553BBcFlexIo_ReadMessageRtRtStatusWord(
            MessageHandle,
            &BSP_Mil1553BBc_Context.Messages[MessageHandle].RtMessageStatusWordRx,
            &BSP_Mil1553BBc_Context.Messages[MessageHandle].RtMessageStatusWordTx,
            &BSP_Mil1553BBc_Context.Messages[MessageHandle].BcStatusWord,
            Success);

         break;

      case BSP_Mil1553B_ModuleNotAssigned:

         break;

      default:

         break;
   }

   if (*Success == BSP_CONSTANTS_TRUE)
   {
      *RtMessageStatusWordRx = BSP_Mil1553BBc_Context.Messages[MessageHandle].RtMessageStatusWordRx;
      *RtMessageStatusWordTx = BSP_Mil1553BBc_Context.Messages[MessageHandle].RtMessageStatusWordTx;
      *BcStatusWord          = BSP_Mil1553BBc_Context.Messages[MessageHandle].BcStatusWord;
   }
}
