#ifndef BSP_MIL1553B_CONFIG_CONSTANTS_INC
#define BSP_MIL1553B_CONFIG_CONSTANTS_INC

static BSP_Mil1553B_ConfigType const BSP_Mil1553B_Config[BSP_MAX_NUMBER_OF_CPUS] =
{
   
   [BSP_CPU_ID_C1] = {
   
      .NumberOfMil1553BChannels = BSP_MIL1553B_MAX_NUMBER_OF_CHANNELS,
      
      .Mil1553BChannelsConfig = {
      
         [0u] = {
         
            .ModuleType = BSP_Mil1553B_ModuleFlexIo
         
         },
         
         [1u] = {
         
            .ModuleType = BSP_Mil1553B_ModuleFlexIo
         
         }
      
      }
   
   }
   
};

#endif /* BSP_MIL1553B_CONFIG_CONSTANTS_INC */
