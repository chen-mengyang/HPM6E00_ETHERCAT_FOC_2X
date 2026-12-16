# HPM6E00_FOC_BLDC_2X 软件使用说明（新电脑从零开始）

本板卡的软件形态是 **HPM SDK 自定义板级支持包（BSP）**：不修改 SDK 任何源码，只是把 `board/hpm6e00mc` 这个文件夹"装"进 SDK，之后 SDK 官方的全部例程就能直接选这块板子编译运行。

板卡基本信息：SoC **HPM6E80**（双核 RISC-V 600MHz），48V 供电，双电机驱动 + EtherCAT 从站。板级宏与引脚定义见 `board/hpm6e00mc/board.h`，硬件接口见仓库根 `readme.md`，SDK 接入细节与已知问题见《[HPM6E00MC 自定义板接入 hpm_sdk 与工程生成使用指南](../HPM6E00MC%20自定义板接入%20hpm_sdk%20与工程生成使用指南.md)》。

---

## 一、准备开发环境（新电脑一次性操作）

### 方案 A：使用官方 sdk_env 整合包（推荐，最省事）

1. 安装 [Git](https://git-scm.com/)。
2. 下载/克隆官方 `sdk_env` 仓库（内含 start_gui 图形化工程生成器、CMake、Ninja、工具链下载脚本）：

   ```
   git clone https://github.com/hpmicro/hpm_sdk.git sdk_env/hpm_sdk
   ```

   官方 sdk_env 的目录结构是「外层 sdk_env 文件夹 + 里面的 hpm_sdk」，本说明统一按这个结构描述。
3. 安装 RISC-V 工具链：运行 sdk_env 自带的工具链下载脚本，或到
   [hpmicro 开发工具发布页](https://github.com/hpmicro/hpm_tools/releases) 下载
   **rv32imac_zicsr_zifencei multilib** 版 GCC，解压到 `sdk_env/toolchains/` 下。
4. 双击 `start_cmd.cmd`（sdk_env 根目录）打开配置好环境变量的命令行，再输入 `start_gui` 打开图形界面。

### 方案 B：手动组装（已有自己的工作流）

自行准备：Git、CMake ≥ 3.20、Ninja、RISC-V GCC（rv32imac_zicsr_zifencei multilib）、OpenOCD（HPMicro 定制版），并设置：

- `GNURISCV_TOOLCHAIN_PATH` — 指向 RISC-V 工具链根目录
- `HPM_SDK_BASE` — 指向 hpm_sdk 仓库根目录

---

## 二、安装本板卡的 BSP（一步复制，一次完成）

从本仓库把 `board/hpm6e00mc/` 文件夹下载下来（clone 本仓库或直接下载该文件夹），然后：

| 步骤 | 从（本仓库） | 复制到（你的 SDK） |
| --- | --- | --- |
| 1 | `board/hpm6e00mc/` 整个文件夹 | `<sdk_env>/hpm_sdk/boards/hpm6e00mc/` |

复制完成后 SDK 目录里应能看到：

```
hpm_sdk/boards/hpm6e00mc/hpm6e00mc.yaml   ← 板卡识别入口（必须与文件夹同名）
hpm_sdk/boards/hpm6e00mc/board.c / board.h / pinmux.c / pinmux.h / CMakeLists.txt
```

**就这些，不需要改任何代码，也不需要复制板级 openocd 配置文件**：`hpm6e00mc.yaml` 已声明 `openocd-soc: hpm6e80-dual-core`、`openocd-probe: ft2232`，SDK 会自动关联 `boards/openocd/hpm6e00_all_in_one.cfg`（SoC + probe 一体配置），无需手写板级 .cfg。

两个可按需修改的点：

- **下载器不是 FT2232HL 时**：编辑 `hpm6e00mc.yaml` 里的 `openocd-probe:` 字段，可选值对应 `hpm_sdk/boards/openocd/probes/` 下的文件：`ft2232`（默认）、`ft232`、`cmsis_dap`、`jlink`。
- **改板级文件后**：注意主副本与 SDK 内副本保持同步，否则编译不生效（详见接入指南第 1 节）。

> 验证装好了没有：打开 start_gui，Board 下拉列表里出现 **hpm6e00mc** 即成功。

---

## 三、新建工程、编译、烧录例程

### 方式 1：start_gui 图形界面（主要工作流）

分步操作与常见坑见《HPM6E00MC 自定义板接入 hpm_sdk 与工程生成使用指南》第 3 节，要点：

1. 双击 sdk_env 根目录的 `start_cmd.cmd` → 输入 `start_gui`。
2. Board 选 **hpm6e00mc**；Sample 按需选——电机类在 `motor_ctrl` 下（bldc_block / bldc_hfi / foc 等），EtherCAT 例程在 `ethercat` 下，列表已按本板 yaml 的 feature 自动筛选。
3. Build Type：默认 ram（跑片上 RAM，可调试）；要在 16M QSPI Flash 上 XIP 运行选 **flash_xip**。⚠ 烧写只支持 flash 镜像，ram 镜像只能调试不能直接烧。
4. Build Path 建议勾选 Use Same Parent Directory，统一放到短路径（如 `D:\projs`），避免 Windows 250 字符路径限制编译报错。
5. Generate 生成工程 → Open with IDE 拉起 SES/IAR，或直接在 GUI 里点 Compile；产物为 `output.elf` / `.hex` / `.bin`。

### 方式 2：命令行（以 hello_world 为例）

在 `start_cmd.cmd` 打开的命令行里执行：

```
cd hpm_sdk
cmake -GNinja -DBOARD=hpm6e00mc -DCMAKE_BUILD_TYPE=debug ^
      -DRV_ARCH=rv32imac_zicsr_zifencei -DRV_ABI=ilp32 ^
      -B boards/hpm6e00mc/hello_world_build -S samples/hello_world
cmake --build boards/hpm6e00mc/hello_world_build
```

> **关于 `-DRV_ARCH/-DRV_ABI`**：新版 GCC 13 下 SDK 自带的 `-march` 探测可能误判，报 `fence.i` / CSR 指令相关编译错误时加上即可；使用 GCC 12 一般可省略。这是 SDK 通病，与本板卡无关。

### 烧录与调试（下载器 FT2232HL）

板卡默认调试下载器为 **FT2232**，作为烧录器的接线与驱动安装见根目录《使用FT2232作为先楫烧录器的使用步骤.md》：

- **IDE 烧录**：start_gui 生成的 SES/IAR/VSCode 工程内置 openocd 配置，直接点 Download/Debug；start_gui 左下角 GDB Server 可一键启动 OpenOCD，GUI 也有 Flash 烧写按钮（仅限 flash_xip 镜像）。
- **命令行烧录**（flash_xip 镜像，cfg 组合以 SDK 内实际文件为准）：

  ```
  openocd -f boards/openocd/hpm6e00_all_in_one.cfg ^
          -c "program <构建目录>/output/output.elf verify reset exit"
  ```

> ⚠️ **本板没有调试串口**：全原理图未接任何 UART 收发器，板级 `board_init_console` 也未实现，printf 无输出；运行验证靠 EtherCAT 主站（TwinCAT 扫描从站）、LED 状态或调试器单步。PC00/PC01 与 UART0 复用但未接收发器，勿当作调试串口配置。

---

## 四、例程与本板适配

| 例程 | 路径 | 状态 / 说明 |
| --- | --- | --- |
| bldc_block | `samples/motor_ctrl/bldc_block` | 2026-10-19 语法编译通过；不使用 ADC，无已知阻塞 |
| ecat_io | `samples/ethercat/ecat_io` | 2026-11-12 在 SES 编译通过；过程数据 IO 已映射 IN0/1=PE25/PE24、OUT0/1/2=PE23/PE20/PE20 |
| bldc_foc / bldc_hfi 等 | `samples/motor_ctrl/...` | 跑之前必须先核对 ADC 通道口径等已知问题（见下） |

跑电机例程注意：

- 使用 `board.h` 的无编号通用宏（`BOARD_BLDCPWM`、`BOARD_BLDC_QEIV2_BASE` 等），已统一映射到 Motor0（BLDC0）；想让例程默认控制电机 1，把别名块里 `BLDC0` 全部替换为 `BLDC1`（块头有中文注释标明位置）。
- 电流采样：M0 全在 ADC0（IU=CH9 / IV=CH1 / IBUS=CH10），M1 全在 ADC1（IU=CH5 / IV=CH4 / IBUS=CH0）；W 相无采样电阻，电流靠软件重构。

EtherCAT 调试建议：主站用 TwinCAT，先烧 `ecat_io`，扫描从站进入 OP 后观察过程数据位（IN/OUT）变化。

---

## 五、常见问题

1. **编译报路径超长** — Build Path 用短路径（如 `D:\projs`），sdk_env 也尽量靠近根目录、层级短地摆放。
2. **提示找不到 FTDI 调试器** — 重装 sdk_env `tools\FTTDI_InstallDriver.exe`（换 USB 口后常要重装）。
3. **SES 无法调试** — 任务管理器杀掉残留 openocd 进程；启动模式拨到"在系统编程/串行启动"后按 RESET 再试。
4. **printf 没有输出** — 本板无调试串口，属预期行为（见上文 ⚠）。
5. **跑 FOC / HFI / EtherCAT 前必读** — 《HPM6E00MC 自定义板接入 hpm_sdk 与工程生成使用指南》第 6 节"已知问题"：ADC 通道口径不一致、`board_init_console` 等板级函数缺失、SDRAM feature 与 pinmux 不一致、EtherCAT OUT2 宏未定义等。
6. **start_gui 里看不到 hpm6e00mc** — 检查第二步复制是否到位，`hpm_sdk/boards/hpm6e00mc/hpm6e00mc.yaml` 必须存在且与文件夹同名。
7. **引脚与外设映射** — 全部定义集中在 `board/hpm6e00mc/board.h`（含注释），板卡引脚分配详见仓库根 `readme.md` 的硬件接口表。
