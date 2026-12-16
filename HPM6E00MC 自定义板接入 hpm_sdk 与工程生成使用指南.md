HPM6E00MC 自定义板接入 hpm_sdk 与工程生成使用指南  
适用：自研双电机驱动板 hpm6e00mc（SoC：HPM6E80，双核 RISC-V 600MHz）。更新日期：2026-10-19。 在线版：https://www.kdocs.cn/l/cvoCnueA8Ymp （金山文档·嵌入式硬件开发知识库）  
## 1.板级文件组成与存放位置

板级支持包（BSP）共 6 个文件，文件夹名、yaml 文件名、BOARD 名三者必须完全一致：  

| 文件 | 作用 |
| --- | --- |
| hpm6e00mc.yaml | 板级配置：SoC 型号、openocd 配置、板载 RAM/Flash 大小、feature 列表 |
| board.c / board.h | 板级初始化（时钟/PMP/LED/GPIO/ADC/CAN/EtherCAT）与硬件资源宏定义 |
| pinmux.c / pinmux.h | 引脚复用配置（PWM/QEI/ADC/CAN/ESC/LED 等） |
| CMakeLists.txt | 把板级源码编入 SDK 的构建脚本 |

当前机器上的两份副本（内容保持一致）：  
- 仓库副本（随本仓库分发）：本仓库 board/hpm6e00mc/（改板级文件以这份为准，再同步到下面两处）
- 主副本（改这里）：C:\Users\21954\Desktop\hpm6e00mc\
- 编译用副本：D:\sdk_env\hpm_sdk\boards\hpm6e00mc\
- ⚠️ 改了主副本后必须同步到 sdk_env 里，否则编译不生效。  
- 新电脑从零搭建环境的完整流程（环境准备 → 装 BSP → 编译烧录）另见《docs/Software_Usage_zh.md》。
## 2.接入 SDK 的方式

方式 A：拷入 SDK 的 boards 目录（当前采用）  
整个 hpm6e00mc 文件夹已放在 D:\sdk_env\hpm_sdk\boards\ 下面。这样做的效果：  
- start_gui.exe 的 SDK Boards 下拉框会自动列出 hpm6e00mc，不需要勾选 Enable User Board Path；
- openocd 配置由 yaml 自动关联（openocd-soc: hpm6e80-dual-core + openocd-probe: ft2232，对应 boards/openocd/hpm6e00_all_in_one.cfg），不用手写 .cfg；
- 换 SDK 版本时需要重新拷贝一次。
## 3.用 start_gui.exe 生成工程（主要工作流）

双击 D:\sdk_env\start_gui.exe，按以下顺序操作：  
1. SDK ENV：确认路径为 D:\sdk_env（工具链、cmake、ninja、python、openocd 自动配好，一般不用动；点 Advanced 可细看各工具路径）。
2. Board：SDK Boards 下拉框选 hpm6e00mc（方式 A 拷入后自动出现；右侧 ? 按钮可直接打开板级文档）。
3. Sample：SDK Samples 下拉框选例程——列表已按本板 yaml 的 feature 自动筛选（电机类选 motor_ctrl 下的 bldc_block / bldc_hfi / foc 等；EtherCAT 例程在 ethercat 下）。双核工程默认隐藏 core1 项目，需要时点右侧复选按钮。
4. Build Type：默认 ram（跑片上 RAM）；要在 16M QSPI Flash 上 XIP 运行选 flash_xip。
5. Build Path：默认生成在 ${sample}/${board}_${build_type}。⚠️ Windows 有 250 字符路径限制，路径太长会编译报错——建议勾选 Use Same Parent Directory，统一放到短路径（如 D:\projs），文件夹名自动按 ${sample}_${board}_${build_type} 生成，可手改。
6. 点 Generate 生成工程。成功后 Open with IDE 按钮高亮，右侧箭头选 Segger Embedded Studio（SES） 或 IAR，点按钮直接拉起工程。
7. 也可以不打开 IDE，直接点 Compile 在 GUI 里完成编译；产物在 Build Path 目录的 output.elf / .hex / .bin。
GUI 里的实用功能：  
- GDB Server（左下角）：一键启动 OpenOCD，配置会记住（换板后需重配一次）；
- Flash 烧写：GUI 提供快速烧写按钮（只支持 flash 镜像，ram 镜像不能直接烧）；
- Build Path 控制台：打开一个已配好环境变量的命令行，可直接在生成目录里手动执行编译命令；
- Localize SDK for App：把工程用到的 SDK 文件抽取到独立目录，便于归档/迁移。
常见坑（GUI 同样适用）：  
- 提示找不到 FTDI 调试器 → 重装 tools\FTTDI_InstallDriver.exe（换 USB 口后常要重装）；
- SES 无法调试 → 任务管理器杀掉残留 openocd 进程，启动模式拨到"在系统编程/串行启动"后按 RESET 再试；
- 编译报路径超长 → 按 D:\sdk_env 这种"靠近根目录、层级短"的方式摆放，并缩短 Build Path。
## 4.自己的应用工程

用 start_gui（推荐）：把应用工程文件夹建好（含 CMakeLists.txt + src），GUI 里勾选 Enable User Application Path，选择该文件夹——工具会搜索当前及所有子文件夹，凡 CMakeLists.txt 调用了 hpm-sdk 的目录都会识别为可构建工程，后面流程同第 3 节。  
工程模板（任意目录，CMakeLists.txt + src）：  

```cmake
cmake_minimum_required(VERSION 3.13)
find_package(hpm-sdk REQUIRED HINTS $ENV{HPM_SDK_BASE})
project(my_app)
sdk_app_src(src/main.c)
generate_ide_projects()
```

EtherCAT/SSC 应用同样流程。  
## 5.板级宏与电机映射

SDK 电机例程（bldc_block/bldc_hfi/foc 等）用无编号通用宏（BOARD_BLDCPWM、BOARD_BLDC_QEIV2_BASE 等），board.h 已在「BLDC1 QEI」段之后加入通用宏别名块，统一映射到 Motor0（BLDC0）：  
- 覆盖范围：PWM 实例与 6 个半桥输出脚、CMP 索引、ADC 采样通道、DMA、TRGM 触发矩阵、QEIV2、PID 参数全套。
- 想让例程默认控制电机 1：把别名块里的 BLDC0 全部替换为 BLDC1 即可（块头有中文注释标明位置）。
- 直接用编号宏（BOARD_BLDC1_PWM 等）可单独操作指定电机。
## 6.已知问题与注意事项（按优先级）

1. CAN0 引脚：原理图与 pinmux.c 不一致（2026-10-19 网表核对发现）：原理图 CAN0_TXD/RXD 接在 PC00/PC01（球 A6/B6），pinmux.c 却配的是 PF00/PF01（球 T13/N12，原理图上悬空）——按现配置烧固件 CAN 不通。板子已定的话，把 init_can_pins() 改为 IOC_PAD_PC00 + IOC_PC00_FUNC_CTL_MCAN0_TXD、IOC_PAD_PC01 + IOC_PC01_FUNC_CTL_MCAN0_RXD（宏已确认存在）。注意 PC00/PC01 上还有 UART0，别撞车。
2. PE06（ESC0_EVTO_0 / EtherCAT SYNC0）原理图悬空：pinmux 配了但板上没这根线；SYNC0 要输出的话需改版。
3. ADC 通道口径不一致：board.h 里 BOARD_BLDC0_ADC_CH_U=14/V=10/W=11（从 EVK 抄的），与 pinmux.c 注释（M0：IU=ADC0.09、IBUS=ADC0.10、IV=ADC0.01）对不上。bldc_block 不用 ADC 不受影响，但跑 FOC/HFI 前必须按原理图核对并统一。
4. board_init_console 未实现：板级只实现了 board.h 声明的一部分函数，board_init_console/board_init_uart/board_init_i2c/board_init_spi_pins/board_init_sdram_pins 等缺失。bldc_block 不调用所以能编译，但 printf 串口无引脚初始化，运行时看不到打印；用到对应外设的例程会链接失败。
5. SDRAM：yaml 声明 32M SDRAM + board_sdram feature，但 pinmux.c 没有 board_init_sdram_pins()。板上确有 SDRAM 则需补引脚初始化，没有则从 yaml 删除 on-board-ram 与 board_sdram。
6. EtherCAT OUT2 宏：BOARD_ECAT_OUT2_GPIO 引用的 BOARD_R_GPIO_CTRL 未定义，跑 EtherCAT 例程前需映射到真实输出引脚。
7. yaml feature 精简：列表里 audio/enet/tsw 等沿用 EVK 配置，板上没有的硬件建议删掉；用 EEPROM 初始化 EtherCAT 的话补 - board_eeprom_i2c。
## 7.验证记录

- 2026-10-19：用 sdk_env 自带 GCC（13.2.0）对 bldc_block.c、board.c、pinmux.c 做语法编译，全部通过；bldc_block 编译报的 48 个「undeclared」宏错误已由第 5 节别名块消除。
- 2026-10-19：解析 AD 原理图网表，与 pinmux.c 的 89 条引脚配置逐条核对：86 条一致，3 条不一致（见第 6 节第 1、2 条），详见《XQ_MotorDriver_引脚核对报告》。
