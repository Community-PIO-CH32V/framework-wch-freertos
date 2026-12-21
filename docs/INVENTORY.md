# FreeRTOS: inventory

Each series is WCH's port from the chip's EVT package (`github.com/openwch/<chip>`) plus the
patches below. See `docs/MAINTAINING.md` for how this is kept up to date.

| Series | WCH release | Package | Upstream commit | Mirrors | Files | Patches |
|---|---|---|---|---|---|---|
| ch32l10x | **V2.1** | CH32L103EVT.ZIP | openwch/ch32l103 `bcef80d` | `FreeRTOS/FreeRTOS` | 38 | 2 |
| ch32v00Xx | **V2.2** (of the CH32X035) | CH32X035EVT.ZIP | openwch/ch32x035 `63c94c3` | `FreeRTOS/FreeRTOS_Core/FreeRTOS` | 38 | 3 |
| ch32v10x | **V2.8** | CH32V103EVT.ZIP | openwch/ch32v103 `2c29cbd` | `FreeRTOS/FreeRTOS/FreeRTOS` | 38 | 2 |
| ch32v20x | **V2.5** | CH32V20xEVT.ZIP | openwch/ch32v20x `284c257` | `FreeRTOS/FreeRTOS_Core/FreeRTOS` | 38 | 2 |
| ch32v30x | **V3.2** | CH32V307EVT.ZIP | openwch/ch32v307 `39c03f8` | `FreeRTOS/FreeRTOS_Core/FreeRTOS` | 38 | 2 |
| ch32v4x7 | **V1.5** | CH32V407EVT.ZIP | openwch/ch32v407_ch32v467 `136144c` | `CPU/OS/FreeRTOS/FreeRTOS_Core/FreeRTOS` (without `.gitmodules`) | 37 | 1 |
| ch32x035 | **V2.2** | CH32X035EVT.ZIP | openwch/ch32x035 `63c94c3` | `FreeRTOS/FreeRTOS_Core/FreeRTOS` | 38 | 2 |
| ch32x3x5 | **V1.2** | CH32X315EVT.ZIP | openwch/ch32x315 `d1f25a1` | `CPU/OS/FreeRTOS/FreeRTOS` | 42 | 2 |
| ch585 | **V1.9** | CH585EVT.ZIP | openwch/ch585 `bd4cc37` | `FreeRTOS/FreeRTOS` (without `FreeRTOSConfig.h`, `portable/FreeRTOSConfig.h`, `portable/MemMang/heap_1.c`, `portable/MemMang/heap_2.c`, `portable/MemMang/heap_3.c`, `portable/MemMang/heap_5.c`)<br>`FreeRTOS/Startup/Startup_CH585_FreeRTOS.S` | 31 | 0 |
| ch58x | **V2.4** | CH583EVT.ZIP | openwch/ch583 `bd508ad` | `FreeRTOS/FreeRTOS` (without `FreeRTOSConfig.h`, `portable/FreeRTOSConfig.h`, `portable/MemMang/heap_1.c`, `portable/MemMang/heap_2.c`, `portable/MemMang/heap_3.c`, `portable/MemMang/heap_5.c`)<br>`FreeRTOS/Startup/startup_CH583.S` | 32 | 0 |
| ch59x | **V1.9** | CH592EVT.ZIP | openwch/ch592 `d839fa1` | `FreeRTOS/FreeRTOS` (without `FreeRTOSConfig.h`, `portable/FreeRTOSConfig.h`, `portable/MemMang/heap_1.c`, `portable/MemMang/heap_2.c`, `portable/MemMang/heap_3.c`, `portable/MemMang/heap_5.c`)<br>`FreeRTOS/Startup/Startup_CH592_FreeRTOS.S` | 31 | 0 |
| ch643 | **V2.2** | CH643EVT.ZIP | openwch/ch643 `6460fed` | `FreeRTOS/FreeRTOS_Core/FreeRTOS` (without `.gitmodules`) | 37 | 2 |
| ch32h417 | **V1.8** | CH32H417EVT.ZIP | openwch/ch32h417 `44155a4` | `CPU/OS/FreeRTOS/FreeRTOS_Core/V3F/FreeRTOS` (without `.gitattributes`)<br>`CPU/OS/FreeRTOS/FreeRTOS_Core/V5F/FreeRTOS` (without `.gitattributes`) | 82 | 2 |

## Updates

| Series | From | To | Notes |
|---|---|---|---|
| ch32l10x | V1.2 | V2.1 |  |
| ch32v10x | V2.3 | V2.8 |  |
| ch32v20x | 2023-02-01 | V2.5 |  |
| ch32v30x | 2023-05-26 | V3.2 |  |
| ch32v4x7 | V1.3 | V1.5 |  |
| ch32x035 | V1.3 | V2.2 |  |
| ch32v00Xx | – | V2.2 (CH32X035) | new: WCH has no FreeRTOS for the CH32V00X, this is the CH32X035 port with an RV32E context |
| ch585 | V1.6 | V1.9 | FreeRTOS 10.5.1 → 11.3.0 |
| ch58x | V1.6 | V2.4 | FreeRTOS 10.4.6 → 10.5.1 |
| ch59x | V1.6 | V1.9 | FreeRTOS 10.5.1 → 11.3.0 |
| ch643 | – | V2.2 | new |
| ch32h417 | – | V1.8 | new: one port per core, `_v3f` and `_v5f` |

## Our changes

* **ch32l10x** `0001-Run-interrupt-handlers-on-the-interrupt-stack-withou.patch`: Run interrupt handlers on the interrupt stack without inline switches.
* **ch32v00Xx** `0001-Run-interrupt-handlers-on-the-interrupt-stack-withou.patch`: Run interrupt handlers on the interrupt stack without inline switches.
* **ch32v10x** `0001-Run-interrupt-handlers-on-the-interrupt-stack-withou.patch`: Run interrupt handlers on the interrupt stack without inline switches.
* **ch32v20x** `0001-Run-interrupt-handlers-on-the-interrupt-stack-withou.patch`: Run interrupt handlers on the interrupt stack without inline switches.
* **ch32v30x** `0001-Run-interrupt-handlers-on-the-interrupt-stack-withou.patch`: Run interrupt handlers on the interrupt stack without inline switches.
* **ch32v4x7** `0001-Run-interrupt-handlers-on-the-interrupt-stack-withou.patch`: Run interrupt handlers on the interrupt stack without inline switches.
* **ch32x035** `0001-Run-interrupt-handlers-on-the-interrupt-stack-withou.patch`: Run interrupt handlers on the interrupt stack without inline switches.
* **ch32x3x5** `0001-Run-interrupt-handlers-on-the-interrupt-stack-withou.patch`: Run interrupt handlers on the interrupt stack without inline switches.
* **ch643** `0001-Run-interrupt-handlers-on-the-interrupt-stack-withou.patch`: Run interrupt handlers on the interrupt stack without inline switches.
* **ch32h417** `0001-Run-interrupt-handlers-on-the-interrupt-stack-withou.patch`: Run interrupt handlers on the interrupt stack without inline switches.
* **ch32l10x** `0002-Save-the-FPU-registers-when-the-compiler-targets-the.patch`: Save the FPU registers when the compiler targets the FPU (ARCH_FPU / configENABLE_FPU from __riscv_flen).
* **ch32v00Xx** `0002-RV32E-context-for-the-QingKe-V2C.patch`: Save only x1 and x5-x15 (`__riscv_32e`, as in the FreeRTOS kernel's own RISC-V port), 8-byte stack alignment, smaller interrupt stack reserve.
* **ch32v00Xx** `0003-heap_4.c-empty-when-only-static-allocation-is-used.patch`: heap_4.c is empty with `configSUPPORT_DYNAMIC_ALLOCATION` 0 instead of an `#error`.
* **ch32v10x** `0002-Save-the-FPU-registers-when-the-compiler-targets-the.patch`: Save the FPU registers when the compiler targets the FPU (ARCH_FPU / configENABLE_FPU from __riscv_flen).
* **ch32v20x** `0002-Save-the-FPU-registers-when-the-compiler-targets-the.patch`: Save the FPU registers when the compiler targets the FPU (ARCH_FPU / configENABLE_FPU from __riscv_flen).
* **ch32v30x** `0002-Save-the-FPU-registers-when-the-compiler-targets-the.patch`: Save the FPU registers when the compiler targets the FPU (ARCH_FPU / configENABLE_FPU from __riscv_flen).
* **ch32x035** `0002-Save-the-FPU-registers-when-the-compiler-targets-the.patch`: Save the FPU registers when the compiler targets the FPU (ARCH_FPU / configENABLE_FPU from __riscv_flen).
* **ch32x3x5** `0002-Save-the-FPU-registers-when-the-compiler-targets-the.patch`: Save the FPU registers when the compiler targets the FPU (ARCH_FPU / configENABLE_FPU from __riscv_flen).
* **ch643** `0002-Save-the-FPU-registers-when-the-compiler-targets-the.patch`: Save the FPU registers when the compiler targets the FPU (ARCH_FPU / configENABLE_FPU from __riscv_flen).
* **ch32h417** `0002-Save-the-FPU-registers-when-the-compiler-targets-the.patch`: Save the FPU registers when the compiler targets the FPU (ARCH_FPU / configENABLE_FPU from __riscv_flen).
