#ifndef BSP_MIL1553B_BC_FLEX_IO_H
#define BSP_MIL1553B_BC_FLEX_IO_H

#include "BSP_Types.h"
#include "BSP_Mil1553B.h"
#include "BSP_Mil1553BBc.h"


void
BSP_Mil1553BBcFlexIo_Init(void);


void
BSP_Mil1553BBcFlexIo_CreateBc(BSP_Types_Uint32                BusIfcUnitHandle,
                              BSP_Mil1553BBc_RetryPolicyType  RetryPolicy,
                              BSP_Types_Uint32                ResponseTimeoutMicroSeconds,
                              BSP_Types_Uint32                BcHandle,
                              BSP_Types_Boolean               *Success);


void
BSP_Mil1553BBcFlexIo_CreateMajorFrame(BSP_Types_Uint32  BcHandle,
                                      BSP_Types_Uint32  MinorFramePeriodMicroSeconds,
                                      BSP_Types_Uint32  MajorFrameHandle,
                                      BSP_Types_Boolean *Success);


void
BSP_Mil1553BBcFlexIo_LoadMajorFrame(BSP_Types_Uint32  BcHandle,
                                    BSP_Types_Uint32  MajorFrameHandle,
                                    BSP_Types_Boolean *Success);


void
BSP_Mil1553BBcFlexIo_StartOperation(BSP_Types_Uint32  BcHandle,
                                    BSP_Types_Boolean *Success);


void
BSP_Mil1553BBcFlexIo_StopOperation(BSP_Types_Uint32                 BcHandle,
                                   BSP_Mil1553BBc_StopOperationType  StopOperation,
                                   BSP_Types_Boolean                *Success);


void
BSP_Mil1553BBcFlexIo_TriggerMajorFrame(BSP_Types_Uint32  BcHandle,
                                       BSP_Types_Boolean *Success);


void
BSP_Mil1553BBcFlexIo_CreateMinorFrame(BSP_Types_Uint32  BcHandle,
                                      BSP_Types_Uint32  MinorFrameHandle,
                                      BSP_Types_Boolean *Success);


void
BSP_Mil1553BBcFlexIo_AddMinorFrame(BSP_Types_Uint32  MajorFrameHandle,
                                   BSP_Types_Uint32  MinorFrameHandle,
                                   BSP_Types_Boolean *Success);


void
BSP_Mil1553BBcFlexIo_CreateInstruction(BSP_Types_Uint32                  MinorFrameHandle,
                                       BSP_Mil1553BBc_InstructionKindType InstructionKind,
                                       BSP_Types_Uint32                  DelayTimeToNextInstructionMicroSeconds,
                                       BSP_Types_Uint32                  MessageHandle,
                                       BSP_Types_Uint32                  InstructionHandle,
                                       BSP_Types_Boolean                 *Success);


void
BSP_Mil1553BBcFlexIo_AddInstruction(BSP_Types_Uint32  MinorFrameHandle,
                                    BSP_Types_Uint32  InstructionHandle,
                                    BSP_Types_Boolean *Success);


void
BSP_Mil1553BBcFlexIo_CreateMessage(BSP_Types_Uint32                   BcHandle,
                                   BSP_Mil1553BBc_MessageKindType     MessageKind,
                                   BSP_Types_Uint32                   RtAddress,
                                   BSP_Types_Uint32                   RtSubAddress,
                                   BSP_Types_Uint32                   WordCount,
                                   BSP_Types_Boolean                  UseRetryPolicy,
                                   BSP_Types_Uint32                   TimeToNextInstructionMicroSeconds,
                                   BSP_Mil1553BBc_TransferChannelType TransferChannel,
                                   BSP_Types_Uint32                   MessageHandle,
                                   BSP_Types_Boolean                  *Success);


void
BSP_Mil1553BBcFlexIo_CreateMessageRtRt(BSP_Types_Uint32                   BcHandle,
                                       BSP_Types_Uint32                   TransmitRtAddress,
                                       BSP_Types_Uint32                   TransmitRtSubAddress,
                                       BSP_Types_Uint32                   ReceiveRtAddress,
                                       BSP_Types_Uint32                   ReceiveRtSubAddress,
                                       BSP_Types_Uint32                   WordCount,
                                       BSP_Types_Boolean                  UseRetryPolicy,
                                       BSP_Types_Uint32                   TimeToNextInstructionMicroSeconds,
                                       BSP_Mil1553BBc_TransferChannelType TransferChannel,
                                       BSP_Types_Uint32                   MessageHandle,
                                       BSP_Types_Boolean                  *Success);


void
BSP_Mil1553BBcFlexIo_SetMessageTransferChannel(BSP_Types_Uint32                   MessageHandle,
                                               BSP_Mil1553BBc_TransferChannelType TransferChannel,
                                               BSP_Types_Boolean                 *Success);


void
BSP_Mil1553BBcFlexIo_WriteMessageData(BSP_Types_Uint32  MessageHandle,
                                      BSP_Types_Uint16  Data[BSP_MIL1553B_MAX_MSG_SIZE],
                                      BSP_Types_Boolean *RespondedLastTransfer,
                                      BSP_Types_Boolean *Success);


void
BSP_Mil1553BBcFlexIo_ReadMessageData(BSP_Types_Uint32  MessageHandle,
                                     BSP_Types_Uint16  Data[BSP_MIL1553B_MAX_MSG_SIZE],
                                     BSP_Types_Boolean *RespondedLastTransfer,
                                     BSP_Types_Boolean *Success);


void
BSP_Mil1553BBcFlexIo_ReadMessageStatusWord(BSP_Types_Uint32  MessageHandle,
                                           BSP_Types_Uint16  *RtMessageStatusWord,
                                           BSP_Types_Uint16  *BcStatusWord,
                                           BSP_Types_Boolean *Success);


void
BSP_Mil1553BBcFlexIo_ReadMessageRtRtStatusWord(BSP_Types_Uint32  MessageHandle,
                                               BSP_Types_Uint16  *RtMessageStatusWordRx,
                                               BSP_Types_Uint16  *RtMessageStatusWordTx,
                                               BSP_Types_Uint16  *BcStatusWord,
                                               BSP_Types_Boolean *Success);


#endif /* BSP_MIL1553B_BC_FLEX_IO_H */
