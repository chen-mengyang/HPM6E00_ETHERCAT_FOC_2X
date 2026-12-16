# HPM6E00_FOC_BLDC_2X

## 快速上手

1. 接线：48V 电源（端子 TBD）→ EtherCAT 网线接 P0 →（可选）CAN0 / 电机 / 过程数据 IO
2. 上电与烧录：FT2232 调试器 + start_gui.exe（烧写需 flash_xip 镜像，ram 镜像只能调试不能直接烧）
3. 运行验证：ecat_io 例程已在 2026-11-12 编译通过（SES）；板上无调试串口，验证靠 EtherCAT 主站（如 TwinCAT）扫描从站或 LED 状态
4. 电机验证：跑 bldc_block / foc，电流采样口径按 U/V + IBUS 配置，W 相靠软件重构
5. 详细步骤见《HPM6E00MC 自定义板接入 hpm_sdk 与工程生成使用指南》；新电脑从零开始见《docs/Software_Usage_zh.md》
## 硬件接口（对外接口与接线）

### 供电要求

| 项目 | 规格 |
| --- | --- |
| 供电电压 | 48V（2026-11-12 确认，母线采样网络名 V_48V） |
| 电流 | TBD |
| 接插件型号 | TBD |
| 母线电压采样 | ADC2_CH0 / PF27 电阻分压）|

### 对外接口总览

| 接口 | 类型 | 端子/引脚 | 电气规格 | 说明 |
| --- | --- | --- | --- | --- |
| EtherCAT | 2×RJ45（P0 入 / P1 出） | MCU 侧 2×RMII + MDIO/MDC（PA30/31）+ REFCLK（PA09） | 100M 全双工 | PHY 复位 PA10；LINK_ACT 走 ESC CTR3/CTR0；EEPROM 挂 I2C1（PA12/13） |
| CAN0 | TBD（收发器在通信页，端子 TBD） | PC00(TXD) / PC01(RXD) | TBD | 2026-11-12 勘误：硬件接 PC00/PC01，软件已同步；PC00/PC01 复用 UART0，调试串口勿再配到这两脚 |
| 电机接口 ×2 | 三相 U/V/W + HALL | 端子 TBD | 48V 母线驱动 | U/V 两相电流采样 + 母线 IBUS；W 相无采样电阻，电流靠软件重构 |
| 过程数据 IO | 2 入 + 2 出 | IN0=PE25、IN1=PE24；OUT0=PE23、OUT1=OUT2=PE20 | TBD | 对应 EtherCAT 过程数据位 |
| 调试口 | ⚠ 板上无调试串口 | 无 | — | 全原理图未接任何 UART 收发器，printf 无输出；烧录/调试走 FT2232（SWD/OpenOCD） |
| 制动 | 制动电阻控制 | PB08（GPTMR4_COMP_1） | TBD | PWM 占空比控制 |
| LED | RUN / ERR / LINK_ACT / SYS | PE00 / PB24 / PA15 / PA11 | — | RUN、ERR 由软件点灯（两脚均只支持 ESC0_CTR_4，无法分别硬件驱动） |

> 电流采样通道映射（跑电机例程请用本板宏映射，勿沿用其它板卡）：M0 全在 ADC0：IU=CH9 / IV=CH1 / IBUS=CH10；M1 全在 ADC1：IU=CH5 / IV=CH4 / IBUS=CH0；母线电压采样 ADC2_CH0（PF27）。

### 接线步骤

1. 接 48V 电源（端子 TBD，母线采样网络 V_48V）；电流、接插件型号 TBD
2. EtherCAT 网线接 P0（IN），级联下一级从站接 P1（OUT）
3. 接电机三相 U/V/W + HALL 到电机接口 ×2（端子 TBD）：U/V 带采样，W 相靠软件重构
4. 过程数据 IO：输入 IN0=PE25、IN1=PE24；输出 OUT0=PE23、OUT1/OUT2=PE20
5. （可选）CAN0 接 PC00(TXD) / PC01(RXD)，注意与 UART0 复用，勿配置为调试串口
6. 烧录/调试：FT2232 调试器（SWD/OpenOCD），板上无调试串口

### 指示与保护

- LED_RUN（PE00）/ LED_ERR（PB24）：软件驱动（读 ESC 状态后点亮），ESC 硬件直驱已关闭
- LINK_ACT：EtherCAT 链路活动指示，由 ESC CTR 信号直接驱动
- 其它 LED：SYS=PA11
- 保护：TBD（过流/过压/过温保护行为定型后补；ADC 已备温度与母线电压采样通道）

## 软件接口与协议

| 协议/接口 | 说明 |
| --- | --- |
| EtherCAT 从站 | ecat_io / ecat_cia402 / ecat_eoe / ecat_foe 例程；SSC 协议栈；过程数据 IO 已映射到 PE23/20/25/24 |
| CAN0 | MCAN0，PC00/PC01（init_can_pins 已修正） |
| 电机控制 | bldc_block / bldc_hfi / foc 例程；宏映射 M0 用 ADC0（IU=CH9、IV=CH1、IBUS=CH10），M1 用 ADC1（IU=CH5、IV=CH4、IBUS=CH0） |
| 编码器 | QEI/HALL 双路（QEIV2） |
| SDK 接入 | 板级包已内置于 hpm_sdk/boards/hpm6e00mc；start_gui.exe 选板生成工程 |

通信协议与命令：

- EtherCAT：CiA402 / EoE / FoE 按例程支持范围，对象字典与命令表定型后填
- CAN：应用层协议 TBD

## SDK 版本与来源

- 本仓库已内置完整的先楫官方 `sdk_env` 开发环境（`hpm_sdk` + RISC-V 工具链 `toolchains/` + 构建调试工具 `tools/` + 图形工程生成器 `start_gui.exe`），克隆后即可使用，无需另行下载 SDK。
- 内置的 `hpm_sdk` 版本：**v1.13.0**（官方发布于 2026-09-30，可核对 `hpm_sdk/VERSION` 与 `hpm_sdk/CHANGELOG.md`）。
- 官方仓库（HPMicro）：
  - hpm_sdk：https://github.com/hpmicro/hpm_sdk
  - sdk_env（整合包）：https://github.com/hpmicro/sdk_env
- 本板级包已置于 `hpm_sdk/boards/hpm6e00mc/`，仅做板级适配，未改动 SDK 源码。
