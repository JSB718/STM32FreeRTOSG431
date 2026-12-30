# STM32FreeRTOSG431

STM32G431 上使用 FreeRTOS 的内核源码仓库。

## 内容

本仓库包含 **FreeRTOS Kernel V11.1.0** 的部分内核源码（ARM CM4F 端口）：

```
FreeRTOS/
├── include/            内核头文件
├── Source/             内核源文件（tasks.c、queue.c、list.c 等）
└── Portable/
    ├── ARM_CM4F/       Cortex-M4F 端口（port.c、portmacro.h）
    └── MemMang/        堆管理实现（heap_4.c）
FreeRTOSConfig.h        FreeRTOS 配置文件（STM32G431 示例配置）
```

FreeRTOS 源码取自官方发布包 FreeRTOSv202411.00，未做修改；`FreeRTOSConfig.h` 为本工程在 STM32G431 上的配置文件。

## 使用说明

- 目标内核：STM32G431（Cortex-M4F）
- 端口文件：`FreeRTOS/Portable/ARM_CM4F` 下的 `port.c` 与 `portmacro.h`
- 堆实现：`FreeRTOS/Portable/MemMang/heap_4.c`
- 在 Keil MDK 工程中添加 `Source/` 下的 `.c` 文件与端口文件，并把 `FreeRTOS/include` 加入头文件路径即可。
- `FreeRTOSConfig.h` 可以放在工程的任意目录中，只需保证在 Keil 的 **Options for Target → C/C++ → Include Paths** 里添加该文件所在目录的路径，否则编译时会找不到 `FreeRTOSConfig.h`。
- `FreeRTOSConfig.h` 中已启用 `vPortSVCHandler → SVC_Handler`、`xPortPendSVHandler → PendSV_Handler`、`xPortSysTickHandler → SysTick_Handler` 三个映射宏；不要同时在 `stm32g4xx_it.c` 中保留同名的 `SVC_Handler`、`PendSV_Handler`、`SysTick_Handler` 空实现，否则会产生重复符号，或由空函数接管中断导致 HardFault。

## 许可

本仓库采用 MIT 许可，详见 [LICENSE](LICENSE)。

其中的 FreeRTOS 内核源码（V11.1.0）版权归 Amazon.com, Inc. 或其关联公司所有，
同样遵循 MIT 许可，原始版权与许可声明保留在各源文件头部。

- 官网：https://www.FreeRTOS.org
- 仓库：https://github.com/FreeRTOS
