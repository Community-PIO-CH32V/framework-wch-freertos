# FreeRTOS: inventory

Each series is WCH's port from the chip's EVT package (`github.com/openwch/<chip>`) plus the
patches below. See `docs/MAINTAINING.md` for how this is kept up to date.

| Series | WCH release | Package | Upstream commit | Mirrors | Files | Patches |
|---|---|---|---|---|---|---|
| ch32l10x | **V1.2** | CH32L103EVT.ZIP | openwch/ch32l103 `264ec45` | `FreeRTOS/FreeRTOS` | 38 | 0 |
| ch32v10x | **V2.3** | CH32V103EVT.ZIP | openwch/ch32v103 `14b5f06` | `FreeRTOS/FreeRTOS/FreeRTOS` | 38 | 0 |
| ch32v20x | **2023-02-01** | CH32V20xEVT.ZIP | openwch/ch32v20x `b79c6ac` | `FreeRTOS/FreeRTOS` | 38 | 0 |
| ch32v30x | **2023-05-26** | CH32V307EVT.ZIP | openwch/ch32v307 `7ec2dd5` | `FreeRTOS/FreeRTOS/FreeRTOS` | 38 | 0 |
| ch32v4x7 | **V1.3** | CH32V407EVT.ZIP | openwch/ch32v407_ch32v467 `3229683` | `CPU/OS/FreeRTOS/FreeRTOS_Core/FreeRTOS` (without `.gitmodules`) | 37 | 0 |
| ch32x035 | **V1.3** | CH32X035EVT.ZIP | openwch/ch32x035 `a518ec0` | `FreeRTOS/FreeRTOS` | 38 | 0 |
| ch32x3x5 | **V1.2** | CH32X315EVT.ZIP | openwch/ch32x315 `d1f25a1` | `CPU/OS/FreeRTOS/FreeRTOS` | 42 | 0 |
| ch585 | **V1.6** | CH585EVT.ZIP | openwch/ch585 `3ce6015` | `FreeRTOS/FreeRTOS` (without `portable/MemMang/heap_1.c`, `portable/MemMang/heap_2.c`, `portable/MemMang/heap_3.c`, `portable/MemMang/heap_5.c`)<br>`FreeRTOS/Startup/Startup_CH585_FreeRTOS.S` | 32 | 0 |
| ch58x | **V1.6** | CH583EVT.ZIP | openwch/ch583 `182b128` | `FreeRTOS/FreeRTOS` (without `portable/FreeRTOSConfig.h`)<br>`FreeRTOS/Startup/startup_CH583.S` | 32 | 0 |
| ch59x | **V1.6** | CH592EVT.ZIP | openwch/ch592 `83967eb` | `FreeRTOS/FreeRTOS` (without `FreeRTOSConfig.h`, `portable/MemMang/heap_1.c`, `portable/MemMang/heap_2.c`, `portable/MemMang/heap_3.c`, `portable/MemMang/heap_5.c`)<br>`FreeRTOS/Startup/startup_CH592.S` | 31 | 0 |

## Our changes

None: every series is WCH's code as released.
