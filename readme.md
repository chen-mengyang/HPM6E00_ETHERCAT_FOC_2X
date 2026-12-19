# 快速上手

本仓库已经内置完整的 `sdk_env` 开发环境（`hpm_sdk`、RISC-V 工具链、CMake/Ninja、OpenOCD 与 `start_gui.exe`），板级支持包（BSP）也已放进 `hpm_sdk/boards/hpm6e00mc/`。克隆本仓库后即可生成、编译、烧录和调试，不需要另外下载 SDK，也不需要再复制 BSP。

> 适用板卡：HPM6E00_FOC_BLDC_2X / `hpm6e00mc`（MCU：HPM6E80xVMx，双核 RISC-V 600 MHz，48 V 双电机驱动 + EtherCAT 从站）
>
> 硬件购买地址：[shop69319031.taobao.com](https://shop69319031.taobao.com)  
> 开源硬件地址：目前暂未开放，淘宝购买硬件后联系店家索要。
>
> 建议使用店主的 FT2232HL 下载器（注：J-Link 下载器必须使用 V12 以上正版，盗版会下载失败）：
>
> ![FT2232HL 下载器](doc/img/ft2232_module.jpg)
>
> 开发板实物：
>
> ![开发板实物](doc/img/board_photo.jpg)

---

## 一、准备开发环境

1. 安装 [Git](https://git-scm.com/)。
2. 克隆本仓库：

   ```bash
   git clone https://github.com/chen-mengyang/HPM6E00_ETHERCAT_FOC_2X.git
   ```

3. 安装 FT2232 驱动。双击 `tools/FTDI_InstallDriver.exe` 安装；如果设备管理器里 `USB Serial Converter A` 仍是 `FTDIBUS`，需要用 Zadig 把该通道替换为 `WinUSB` 或 `libusbK`，然后重新插拔 FT2232。

   ![FTDI 驱动安装](doc/img/ftdi_install.png)

   > OpenOCD 的 `ftdi` 适配器需要 libusb/WinUSB 类驱动，普通 FTDI VCP 驱动会导致 `LIBUSB_ERROR_NOT_FOUND`。详细接线图见《使用FT2232作为先楫烧录器的使用步骤.md》。

4. 检查板级配置已就位：

   ```text
   hpm_sdk/boards/hpm6e00mc/hpm6e00mc.yaml
   hpm_sdk/boards/hpm6e00mc/hpm6e00mc.cfg
   hpm_sdk/boards/openocd/boards/hpm6e00mc.cfg
   hpm_sdk/boards/openocd/soc/hpm6e80-dual-core.cfg
   hpm_sdk/boards/openocd/probes/ft2232.cfg
   ```

---

## 二、开发板上电

1. 接 48 V 电源到母线端（端子/接插件型号 TBD，母线采样网络 `V_48V`），注意极性。
2. EtherCAT 网线接 P0（IN），级联下一级从站接 P1（OUT）。
3. 接电机三相 U/V/W + HALL 到电机接口 ×2；U/V 两相带采样，W 相靠软件重构。
4. 过程数据 IO：输入 `IN0=PE25`、`IN1=PE24`；输出 `OUT0=PE23`、`OUT1/OUT2=PE20`。
5. 板上**没有调试串口**，不要配置 UART 打印；运行验证靠 EtherCAT 主站（如 TwinCAT）、LED 状态或调试器单步。
6. 烧录/调试：FT2232 调试器接调试口；flash 镜像用 `flash_xip`，RAM 镜像只能调试不能直接烧写。

---

## 三、新建工程、编译、烧录与调试

### 1. 用 start_gui.exe 生成工程

双击仓库根目录的 `start_gui.exe` 打开图形化工程生成器。

![start_gui](doc/img/start_gui.png)

1. `SDK Boards` 选择 **hpm6e00mc**。仓库已内置板级配置，列表中应能直接看到该板卡。
2. `SDK Samples` 选择要跑的例程。电机类在 `motor_ctrl` 下（`bldc_block` / `bldc_hfi` / `foc` 等），EtherCAT 例程在 `ethercat` 下。
3. `HPM Build Type` 选择 **flash_xip** 才能烧写到 16 MB QSPI Flash；`ram` 只能用于调试。
4. `Build Path` 建议使用短路径（如 `D:\projs`），避免 Windows 250 字符路径限制导致编译失败。
5. 点击 **Generate** 生成工程。
6. 生成完成后，点击 **Compile** 直接编译，或点击 **Open with IDE** 用 Segger Embedded Studio / IAR 打开工程后编译。

编译产物位于生成目录的 `output/` 下，主要文件为 `output.elf`、`output.hex` 和 `output.bin`。

### 2. 烧录与调试

板卡默认下载器为 **FT2232HL**。生成的工程已经自动带上 OpenOCD 配置：

```text
probe:  boards/openocd/probes/ft2232.cfg
soc:    boards/openocd/soc/hpm6e80-dual-core.cfg
board:  boards/openocd/boards/hpm6e00mc.cfg
```

因此不需要再手工改 `.emProject`。

- **Segger Embedded Studio**：打开生成的工程后，直接点击 Download/Debug。
- **IAR / 其他 IDE**：使用工程自带的 OpenOCD/GDB Server 配置下载调试。
- **start_gui**：也可以用界面里的 GDB Server 快捷入口启动 OpenOCD，或使用 FLASH 镜像烧写按钮（仅限 `flash_xip` 镜像）。
- **运行验证**：本板没有调试串口。烧录 `ecat_io` 后用 EtherCAT 主站扫描从站，观察过程数据 IO 和 LED 状态。

> 如果换用其他调试器，编辑 `hpm_sdk/boards/hpm6e00mc/hpm6e00mc.yaml` 的 `openocd-probe:` 字段。可选值对应 `hpm_sdk/boards/openocd/probes/` 下的文件：`ft2232`（默认）、`ft232`、`cmsis_dap`、`jlink`。

---

## 四、已在本板验证过的例程

| 例程 | 路径 | 状态 / 说明 |
| --- | --- | --- |
| bldc_block | `hpm_sdk/samples/motor_ctrl/bldc_block` | 语法编译通过；不使用 ADC，无已知阻塞 |
| ecat_io | `hpm_sdk/samples/ethercat/ecat_io` | 2026-11-12 在 SES 编译通过；过程数据 IO 已映射 IN0/1=PE25/PE24、OUT0/1/2=PE23/PE20/PE20 |
| bldc_foc / bldc_hfi 等 | `hpm_sdk/samples/motor_ctrl/...` | 跑之前必须先核对 ADC 通道口径等已知问题 |

跑电机例程注意：

- 使用 `board.h` 的无编号通用宏（`BOARD_BLDCPWM`、`BOARD_BLDC_QEIV2_BASE` 等），已统一映射到 Motor0（BLDC0）；想让例程默认控制电机 1，把别名块里 `BLDC0` 全部替换为 `BLDC1`。
- 电流采样：M0 全在 ADC0（IU=CH9 / IV=CH1 / IBUS=CH10），M1 全在 ADC1（IU=CH5 / IV=CH4 / IBUS=CH0）；W 相无采样电阻，电流靠软件重构。

EtherCAT 调试建议：主站用 TwinCAT，先烧 `ecat_io`，扫描从站进入 OP 后观察过程数据位（IN/OUT）变化。

---

## 五、常见问题

### 1. OpenOCD 报 `LIBUSB_ERROR_NOT_FOUND`

说明 FT2232 驱动不对。运行 `tools/FTDI_InstallDriver.exe`；如果 `USB Serial Converter A` 仍是 `FTDIBUS`，用 Zadig 替换为 `WinUSB` 或 `libusbK`，然后重新插拔 FT2232。

### 2. SES 提示 `Unable to connect to localhost:3333`

说明 OpenOCD GDB Server 没有启动。先看 SES Output 窗口左上角 `Show` 切到 `GDB Server` 的报错。常见处理：

- 确认 FT2232 驱动已按上一条处理；
- 重新打开 Segger Embedded Studio；
- 在任务管理器中结束残留的 `openocd.exe` 进程；
- 重新插拔 FT2232 后再试。

### 3. printf 没有输出

本板没有调试串口，属预期行为。PC00/PC01 与 UART0 复用但未接收发器，不要当作调试串口配置。

### 4. 编译报路径超长

Build Path 用短路径（如 `D:\projs`），sdk_env 也尽量靠近根目录、层级短地摆放。

### 5. start_gui 里看不到 `hpm6e00mc`

确认仓库克隆完整，`hpm_sdk/boards/hpm6e00mc/hpm6e00mc.yaml` 存在且与文件夹同名。该板级包已随仓库提供，不需要手工复制。

### 6. openocd 连不上目标板

- 确认下载器为 FT2232HL，接线参考《使用FT2232作为先楫烧录器的使用步骤.md》；
- 默认配置使用 FT2232 Channel A。如果接在 Channel B，需要在 `hpm_sdk/boards/openocd/probes/ft2232.cfg` 加 `ftdi_channel 1`；
- `flash_xip` 镜像才能烧写，`ram` 镜像只能调试。

### 7. 跑 FOC / HFI / EtherCAT 前必读

见《HPM6E00MC 自定义板接入 hpm_sdk 与工程生成使用指南》第 6 节“已知问题”：ADC 通道口径不一致、`board_init_console` 等板级函数缺失、SDRAM feature 与 pinmux 不一致、EtherCAT OUT2 宏未定义等。

### 8. 引脚与外设映射

全部定义集中在 `hpm_sdk/boards/hpm6e00mc/board.h`（含注释）。板卡引脚分配见本文末尾“设计细节”。

---

## 六、设计细节

### 6.1 硬件接口

#### 供电要求

| 项目 | 规格 |
| --- | --- |
| 供电电压 | 48V（2026-11-12 确认，母线采样网络名 `V_48V`） |
| 电流 | TBD |
| 接插件型号 | TBD |
| 母线电压采样 | ADC2_CH0 / PF27 电阻分压 |

#### 对外接口总览

| 接口 | 类型 | 端子/引脚 | 电气规格 | 说明 |
| --- | --- | --- | --- | --- |
| EtherCAT | 2×RJ45（P0 入 / P1 出） | MCU 侧 2×RMII + MDIO/MDC（PA30/31）+ REFCLK（PA09） | 100M 全双工 | PHY 复位 PA10；LINK_ACT 走 ESC CTR3/CTR0；EEPROM 挂 I2C1（PA12/13） |
| CAN0 | TBD（收发器在通信页，端子 TBD） | PC00(TXD) / PC01(RXD) | TBD | 硬件接 PC00/PC01，软件已同步；PC00/PC01 复用 UART0，调试串口勿再配到这两脚 |
| 电机接口 ×2 | 三相 U/V/W + HALL | 端子 TBD | 48V 母线驱动 | U/V 两相电流采样 + 母线 IBUS；W 相无采样电阻，电流靠软件重构 |
| 过程数据 IO | 2 入 + 3 出 | IN0=PE25、IN1=PE24；OUT0=PE23、OUT1=OUT2=PE20 | TBD | 对应 EtherCAT 过程数据位 |
| 调试口 | 板上无调试串口 | 无 | — | 全原理图未接任何 UART 收发器，printf 无输出；烧录/调试走 FT2232 |
| 制动 | 制动电阻控制 | PB08（GPTMR4_COMP_1） | TBD | PWM 占空比控制 |
| LED | RUN / ERR / LINK_ACT / SYS | PE00 / PB24 / PA15 / PA11 | — | RUN、ERR 由软件点灯（两脚均只支持 ESC0_CTR_4，无法分别硬件驱动） |

> 电流采样通道映射（跑电机例程请用本板宏映射，勿沿用其它板卡）：M0 全在 ADC0：IU=CH9 / IV=CH1 / IBUS=CH10；M1 全在 ADC1：IU=CH5 / IV=CH4 / IBUS=CH0；母线电压采样 ADC2_CH0（PF27）。

#### 接线步骤

1. 接 48V 电源（端子 TBD，母线采样网络 `V_48V`）；电流、接插件型号 TBD。
2. EtherCAT 网线接 P0（IN），级联下一级从站接 P1（OUT）。
3. 接电机三相 U/V/W + HALL 到电机接口 ×2（端子 TBD）：U/V 带采样，W 相靠软件重构。
4. 过程数据 IO：输入 IN0=PE25、IN1=PE24；输出 OUT0=PE23、OUT1/OUT2=PE20。
5. （可选）CAN0 接 PC00(TXD) / PC01(RXD)，注意与 UART0 复用，勿配置为调试串口。
6. 烧录/调试：FT2232 调试器，板上无调试串口。

#### 指示与保护

- LED_RUN（PE00）/ LED_ERR（PB24）：软件驱动（读 ESC 状态后点亮），ESC 硬件直驱已关闭。
- LINK_ACT：EtherCAT 链路活动指示，由 ESC CTR 信号直接驱动。
- 其它 LED：SYS=PA11。
- 保护：TBD（过流/过压/过温保护行为定型后补；ADC 已备温度与母线电压采样通道）。

### 6.2 软件接口与协议

| 协议/接口 | 说明 |
| --- | --- |
| EtherCAT 从站 | ecat_io / ecat_cia402 / ecat_eoe / ecat_foe 例程；SSC 协议栈；过程数据 IO 已映射到 PE23/20/25/24 |
| CAN0 | MCAN0，PC00/PC01（init_can_pins 已修正） |
| 电机控制 | bldc_block / bldc_hfi / foc 例程；宏映射 M0 用 ADC0（IU=CH9、IV=CH1、IBUS=CH10），M1 用 ADC1（IU=CH5、IV=CH4、IBUS=CH0） |
| 编码器 | QEI/HALL 双路（QEIV2） |
| SDK 接入 | 板级包已内置于 `hpm_sdk/boards/hpm6e00mc/`；`start_gui.exe` 选板生成工程 |

通信协议与命令：

- EtherCAT：CiA402 / EoE / FoE 按例程支持范围，对象字典与命令表定型后填。
- CAN：应用层协议 TBD。

### 6.3 SDK 版本与来源

- 本仓库已内置完整的先楫官方 `sdk_env` 开发环境（`hpm_sdk` + RISC-V 工具链 `toolchains/` + 构建调试工具 `tools/` + 图形工程生成器 `start_gui.exe`），克隆后即可使用，无需另行下载 SDK。
- 内置的 `hpm_sdk` 版本：**v1.13.0**（官方发布于 2026-09-30，可核对 `hpm_sdk/VERSION` 与 `hpm_sdk/CHANGELOG.md`）。
- 官方仓库（HPMicro）：
  - hpm_sdk：https://github.com/hpmicro/hpm_sdk
  - sdk_env（整合包）：https://github.com/hpmicro/sdk_env
- 本板级包已置于 `hpm_sdk/boards/hpm6e00mc/`，仅做板级适配，未改动 SDK 源码。

### 6.4 相关文档

- FT2232 作为烧录器：`使用FT2232作为先楫烧录器的使用步骤.md`
- HPM6E00MC 自定义板接入指南：`HPM6E00MC 自定义板接入 hpm_sdk 与工程生成使用指南.md`
- SEGGER Embedded Studio 激活说明：`先楫HPM芯片如何激活SEGGER Embedded Studio开发工具.md`
- PWMv2 学习笔记：`先楫PWMv2学习笔记.md`
- 板卡 BSP 说明：`hpm_sdk/boards/hpm6e00mc/README_zh.rst`
- 本文件由原软件使用说明与仓库根 `readme.md` 合并整理。
