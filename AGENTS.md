# Project Rules & MIL-STD-1553B Driver Blueprint (TMS570LC4357)

## Target Platform & Embedded C Standards
- **MCU:** TI Hercules TMS570LC4357 (ARM Cortex-R5F, Big-Endian BE32).
- **Language:** Embedded C (MISRA-C friendly, static memory allocation only—never use `malloc` or `free`).
- **Hardware Memory Access:** Use `volatile` register structs and `#define BSP_CPU_ACCESS_FLEX_IO_*_REG` pointer macros from `BSP_CpuAccessFlexIo.h`. Insert `__dsb()` Data Synchronization Barriers where required on the Cortex-R5F.

## Directory Layout Rules
- `bsp/include/` — Public API headers (`BSP_Mil1553B.h`, `BSP_Mil1553BRt.h`, `BSP_Mil1553BBc.h`). **LOCKED: Never modify existing public function signatures, types, or filenames.**
- `bsp/target/iTarget/src/include/` — Internal headers (`BSP_CpuAccessFlexIo.h`, `BSP_Mil1553BInternal.h`, `BSP_Mil1553B*FlexIo.h`, `BSP_Mil1553B*Ipi1553.h`).
- `bsp/target/iTarget/src/` — Flat target source directory containing all `.c` and `.inc` files for all 3 layers.

## Strict `.inc` and `.h` File Rules
- **NEVER** put `typedef`, `struct`, or `enum` definitions inside `.inc` files.
- `*ConfigDefines.inc` files must contain **ONLY** `#define` macros and include guards. Do NOT put raw hardware addresses or offsets in `.inc` files (those belong exclusively in `BSP_CpuAccessFlexIo.h`).
- `*ConfigConstants.inc` files contain ONLY `static const` lookup tables and target-hardware configuration structures.
- **NEVER** `#include` any `.inc` file inside a `.h` header file. `.inc` files may only be `#include`d inside `.c` files.

## 3-Layer Driver Architecture

### Layer 1: Generic Layer with Module Dispatcher
- **Header (`src/include/`):** `BSP_Mil1553BInternal.h`
- **Sources (`src/`):** `BSP_Mil1553BConfigDefines.inc`, `BSP_Mil1553BConfigConstants.inc`, `BSP_Mil1553B.c`, `BSP_Mil1553BRt.c`, `BSP_Mil1553BBc.c`
- **Behavior:** Tracks handle allocations (`0..N-1`) in static `Context` tables, fetches `CpuId = BSP_CpuId_GetCpuId()` locally, and dispatches via `switch (ChannelConfig->ModuleType)` with explicit `case BSP_Mil1553B_ModuleNotAssigned:` handling to Layer 2 (`BSP_Mil1553B*FlexIo`).

### Layer 2: FlexIO FPGA Hardware-Specific Layer / FlexIO Protocol Wrapper (`BSP_Mil1553BFlexIo.c`, `BSP_Mil1553BRtFlexIo.c`, `BSP_Mil1553BBcFlexIo.c` + `BSP_Mil1553BFlexIoConfigDefines.inc`, `BSP_Mil1553BFlexIoConfigConstants.inc`):**
  - Bridges generic 1553 operations to the FPGA FlexIO interface and HSID memory-mapped registers (`BSP_CpuAccessFlexIo.h`), dispatching core protocol operations to Layer 3 (`*Ipi1553`).

### Layer 3: Ipi1553 IP Core Layer (`BSP_Mil1553BIpi1553.c`, `BSP_Mil1553BRtIpi1553.c`, `BSP_Mil1553BBcIpi1553.c` + `BSP_Mil1553BIpi1553ConfigDefines.inc`, `BSP_Mil1553BIpi1553ConfigConstants.inc`):**
  - Lowest software layer. Bus Controller Mode Function, Remote Terminal Function, Address Map for registers. More information will be provided from the IPI-1553 documentation when it comes to implementation of this layer.
  - **Hardware Architecture Note:** The IPI-1553 IP core accesses command descriptors, control blocks, and data words in external SRAM (`SRAM_INT`, managed by the FlexIO FPGA) via a **Wishbone master interface**. The driver writes descriptors/payloads into `SRAM_INT` over EMIF and configures the `MIL_1553` registers with the corresponding Wishbone SRAM offsets.


## Execution Discipline
- Implement strictly **one layer or file group at a time** and stop for user review before proceeding. for example:
Implement strictly one step at a time and stop for review after each step:
1. **Step 1:** Verify/create Layer 1 files (`BSP_Mil1553B*`).
2. **Step 2:** Complete Layer 2 files (`BSP_Mil1553B*FlexIo`).
3. **Step 3:** Implement Layer 3 files (`BSP_Mil1553B*Ipi1553`).



