
#ifndef BSP_MIL1553B_BC_H
#define BSP_MIL1553B_BC_H

#include "BSP_Mil1553B.h"

typedef enum {

   BSP_Mil1553BBc_StopOperationStopImmediate = 0,
   BSP_Mil1553BBc_StopOperationStopAfterCurrentMessage,
   BSP_Mil1553BBc_StopOperationStopAfterCurrentMinorFrame,
   BSP_Mil1553BBc_StopOperationStopAfterCurrentMajorFrame

} BSP_Mil1553BBc_StopOperationType;


typedef enum {

   BSP_Mil1553BBc_InstructionKindDelay = 0,
   BSP_Mil1553BBc_InstructionKindTransfer,
   BSP_Mil1553BBc_InstructionKindSyncWithoutDataWord,
   BSP_Mil1553BBc_InstructionKindSyncWithDataWord,

} BSP_Mil1553BBc_InstructionKindType;


typedef enum {

   BSP_Mil1553BBc_RetryPolicyNo = 0,
   BSP_Mil1553BBc_RetryPolicySame,
   BSP_Mil1553BBc_RetryPolicyAlternate,

} BSP_Mil1553BBc_RetryPolicyType;


typedef enum {

   BSP_Mil1553BBc_TransferChannelOne,
   BSP_Mil1553BBc_TransferChannelTwo

} BSP_Mil1553BBc_TransferChannelType;


typedef enum {

   BSP_Mil1553BBc_MessageKindBcToRt,
   BSP_Mil1553BBc_MessageKindRtToBc,

} BSP_Mil1553BBc_MessageKindType;


/* Bus Controller Function Definitions */

void
BSP_Mil1553BBc_CreateBc(BSP_Types_Uint32               BusIfcUnitHandle,
                        BSP_Mil1553BBc_RetryPolicyType RetryPolicy,
                        BSP_Types_Uint32               ResponseTimeoutMicroSeconds,
                        BSP_Types_Uint32               *BcHandle,
                        BSP_Types_Boolean              *Success);


void
BSP_Mil1553BBc_CreateMajorFrame(BSP_Types_Uint32  BcHandle,
                                BSP_Types_Uint32  MinorFramePeriodMicroSeconds,
                                BSP_Types_Uint32  *MajorFrameHandle,
                                BSP_Types_Boolean *Success);


void
BSP_Mil1553BBc_LoadMajorFrame(BSP_Types_Uint32  BcHandle,
                              BSP_Types_Uint32  MajorFrameHandle,
                              BSP_Types_Boolean *Success);


void
BSP_Mil1553BBc_StartOperation(BSP_Types_Uint32  BcHandle,
                              BSP_Types_Boolean *Success);


void
BSP_Mil1553BBc_StopOperation(BSP_Types_Uint32                  BcHandle,
                             BSP_Mil1553BBc_StopOperationType  StopOperation,
                             BSP_Types_Boolean                 *Success);


void
BSP_Mil1553BBc_TriggerMajorFrame(BSP_Types_Uint32  BcHandle,
                                 BSP_Types_Boolean *Success);


/* Bus Controller Minor Function Definitions */


void
BSP_Mil1553BBc_CreateMinorFrame(BSP_Types_Uint32  BcHandle,
                                BSP_Types_Uint32  *MinorFrameHandle,
                                BSP_Types_Boolean *Success);

void
BSP_Mil1553BBc_AddMinorFrame(BSP_Types_Uint32  MajorFrameHandle,
                             BSP_Types_Uint32  MinorFrameHandle,
                             BSP_Types_Boolean *Success);


/* Bus Controller Instruction Function Definitions */

void
BSP_Mil1553BBc_CreateInstruction(BSP_Types_Uint32                   MinorFrameHandle,
                                 BSP_Mil1553BBc_InstructionKindType InstructrionKind,
                                 BSP_Types_Uint32                   DelayTimeToNextInstructionMicroSeconds,
                                 BSP_Types_Uint32                   MessageHandle,
                                 BSP_Types_Uint32                   *InstructionHandle,
                                 BSP_Types_Boolean                  *Success);


void
BSP_Mil1553BBc_AddInstruction(BSP_Types_Uint32  MinorFrameHandle,
                              BSP_Types_Uint32  InstructionHandle,
                              BSP_Types_Boolean *Success);


/* Bus Controller Message Function Definitions */

void
BSP_Mil1553BBc_CreateMessage(BSP_Types_Uint32                   BcHandle,
                             BSP_Mil1553BBc_MessageKindType     MsgKind,
                             BSP_Types_Uint32                   RtAddress,
                             BSP_Types_Uint32                   RtSubAddress,
                             BSP_Types_Uint32                   WordCount,
                             BSP_Types_Boolean                  UseRetryPolicy,
                             BSP_Types_Uint32                   TimeToNextInstructionMicroSeconds,
                             BSP_Mil1553BBc_TransferChannelType TransferChannel,
                             BSP_Types_Uint32                   *MessageHandle,
                             BSP_Types_Boolean                  *Success);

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
                                 BSP_Types_Boolean                  *Success);


void
BSP_Mil1553BBc_SetMessageTransferChannel(BSP_Types_Uint32                   MessageHandle,
                                      BSP_Mil1553BBc_TransferChannelType    TransferChannel,
                                      BSP_Types_Boolean                     *Success);

void
BSP_Mil1553BBc_WriteMessageData(BSP_Types_Uint32  MessageHandle,
                                BSP_Types_Uint16  Data[BSP_MIL1553B_MAX_MSG_SIZE],
                                BSP_Types_Boolean *RespondedLastTraasnfer,
                                BSP_Types_Boolean *Success);


void
BSP_Mil1553BBc_ReadMessageData(BSP_Types_Uint32  MessageHandle,
                               BSP_Types_Uint16  Data[BSP_MIL1553B_MAX_MSG_SIZE],
                               BSP_Types_Boolean *RespondedLastTraasnfer,
                               BSP_Types_Boolean *Success);


void
BSP_Mil1553BBc_ReadMessageStatusWord(BSP_Types_Uint32 MessageHandle,
                                     BSP_Types_Uint16 *RtMessageStatusWord,
                                     BSP_Types_Uint16 *BcStatusWord,
                                     BSP_Types_Boolean *Success);

void
BSP_Mil1553BBc_ReadMessageRtRtStatusWord(BSP_Types_Uint32 MessageHandle,
                                         BSP_Types_Uint16 *RtMessageStatusWordRx,
                                         BSP_Types_Uint16 *RtMessageStatusWordTx,
                                         BSP_Types_Uint16 *BcStatusWord,
                                         BSP_Types_Boolean *Success);



#endif /* BSP_MIL1553B_BC_H */