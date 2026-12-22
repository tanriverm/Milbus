
#ifndef BSP_MIL1553B_RT_H
#define BSP_MIL1553B_RT_H

#include "BSP_Mil1553B.h"


typedef enum {

   BSP_Mil1553BRt_MessageDirectionReceive,
   BSP_Mil1553BRt_MessageDirectionTransmit

} BSP_Mil1553BRt_MessageDirectionType;


void
BSP_Mil1553BRt_CreateRt(BSP_Types_Uint32 BusIfcUnitHandle,
                        BSP_Types_Uint32 RtAddress,
                        BSP_Types_Uint32 *RtHandle,
                        BSP_Types_Boolean *Success);

void
BSP_Mil1553BRt_ActivateRts(BSP_Types_Uint32 BusIfcUnitHandle,
                           BSP_Types_Boolean *Success);

void
BSP_Mil1553BRt_DeactivateRts(BSP_Types_Uint32 BusIfcUnitHandle,
                             BSP_Types_Boolean *Success);

void
BSP_Mil1553BRt_CreateMessage(BSP_Types_Uint32 RtHandle,
                             BSP_Mil1553BRt_MessageDirectionType Direction,
                             BSP_Types_Uint32 SubAddress,
                             BSP_Types_Uint32 WordCount,
                             BSP_Types_Uint32 *MessageHandle,
                             BSP_Types_Boolean *Success);

void
BSP_Mil1553BRt_WriteMessageData(BSP_Types_Uint32 MessageHandle,
                                BSP_Types_Uint16 Data[BSP_MIL1553B_MAX_MSG_SIZE],
                                BSP_Types_Uint32 *NumberOfTransmissionsSinceLastWrite,
                                BSP_Types_Boolean *Success);

void
BSP_Mil1553BRt_ReadMessageData(BSP_Types_Uint32 MessageHandle,
                               BSP_Types_Uint16 Data[BSP_MIL1553B_MAX_MSG_SIZE],
                               BSP_Types_Uint32 *NumberOfReceptionsSinceLastRead,
                               BSP_Types_Boolean *Success);

void
BSP_Mil1553BRt_ReadMessageStatus(BSP_Types_Uint32 MessageHandle,
                                 BSP_Types_Uint16 *RtMessageStatusWord,
                                 BSP_Types_Uint16 *RtStatusWord,
                                 BSP_Types_Boolean *Success);


#endif /* BSP_MIL1553B_RT_H */