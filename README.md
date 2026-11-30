# 四自由度舵机机械臂（CVIR 机甲大师 2026 · 电控组二轮考核）

STM32F103C8T6 + SG90 ×4 + OLED（I²C）+ 4 按键 + USART2 调试口。

## 工程信息

| 项 | 值 |
|---|---|
| MCU | STM32F103C8T6（LQFP48，72 MHz） |
| 配置工具 | STM32CubeMX 6.18.1，工具链 **CMake** |
| 构建系统 | CMake 4.4.0 + Ninja 1.13.2 |
| 编译器 | arm-none-eabi-gcc 14.3.1（ST `gnu-tools-for-stm32`） |
| C 标准 | C17 |
| 源码编码 | UTF-8（无 BOM） |

## 引脚分配

| 功能 | 引脚 | 外设 / 说明 |
|---|---|---|
| 舵机 1（底座） | PA8 | TIM1_CH1，50 Hz，脉宽 500–2500 µs |
| 舵机 2（肩） | PA0 | TIM2_CH1 |
| 舵机 3（肘） | PA6 | TIM3_CH1 |
| 舵机 4（夹爪） | PB6 | TIM4_CH1 |
| OLED SCL | PB8 | 软件 I²C |
| OLED SDA | PB9 | 软件 I²C |
| 按键 +/− | PA9 / PA10 | 内部上拉，低电平有效 |
| 按键 换档 / 确认 | PA11 / PA12 | 内部上拉，低电平有效 |
| 调试串口 | PA2 / PA3 | USART2，115200 8N1 |
| 调试接口 | PA13 / PA14 | SWD |

时钟：外部 8 MHz 晶振 → PLL ×9 → SYSCLK 72 MHz；TIM1/2/3/4 均为 PSC=71、ARR=19999，即 **1 µs 分辨率、50 Hz**。

## 构建

```bash
cmake --preset Debug        # 或 Release
cmake --build build/Debug
```

产物：`build/Debug/oled.elf`

也可以在 VS Code 里用 CMake Tools，或 `Tasks: Run Task → CMake: Build`。

## 烧录

ST-Link + STM32CubeProgrammer：

```bash
STM32_Programmer_CLI -c port=SWD -w build/Debug/oled.elf -v -rst
```

VS Code 中已配置任务（`.vscode/tasks.json`），可按 F8 触发。

## 串口协议（USART2，115200 8N1）

| 发送 | 含义 |
|---|---|
| `0` + 3 位数字 | 当前选中舵机转到指定角度（000–180） |
| `1` + 1 位数字 | 选择舵机 1–4 |
| `2` | 四轴联动，随后发送 12 位数字（4 组 3 位角度） |

例：`1090` → 选 1 号舵机；`0090` → 转到 90°。

## 目录结构

```
.
├── Core/                 # CubeMX 生成的用户代码（main.c、HAL 配置等）
├── Drivers/              # HAL 驱动与 CMSIS
├── cmake/                # CubeMX 生成的工具链文件（勿手改）
├── .vscode/              # 构建 / 烧录 / 调试任务与 clangd 配置
├── .clangd               # 指向 build/Debug 的编译数据库
├── .mxproject            # CubeMX 工程元数据
├── oled.ioc              # ★ CubeMX 工程文件（考核要求必须提交）
├── CMakeLists.txt
├── CMakePresets.json
├── startup_stm32f103xb.s
└── STM32F103xx_FLASH.ld
```

## 当前状态与待办

已完成：

- [x] 4 路 50 Hz PWM 输出，角度 → 脉宽换算（500 + 11 × 角度）
- [x] 单轴转动的步进插值（每步 15 µs，避免跳变）
- [x] 四轴联动（统一节拍，同时到位）
- [x] 按键输入 + 串口输入
- [x] OLED 状态显示
- [x] 供电与接口安全检查表、原理图圈注（`docs/`）

待完成（对照任务书）：

- [ ] 硬件 I²C 400 kHz 读取 MPU6050
- [ ] USB CDC / Custom HID 通信层
- [ ] 1 ms 控制节拍定时器
- [ ] 舵机零位与行程标定表

## 文档

- [设计说明](docs/设计说明.md) —— 选型理由、采购清单与成本、舵机标定、测试记录
- [供电与接口安全检查表](docs/供电与接口安全检查表.md) —— 逐项检查 + 原理图标注要求

> 原理图：`docs/schematic.pdf`（核心板原件）与 `docs/schematic-annotated.pdf`（①–⑥ 圈注 + 图例）。

## 说明

- `cmake/gcc-arm-none-eabi.cmake` 由 CubeMX 生成，未做任何修改。
- 构建产物 `build/` 已忽略；`.ioc` 可随时重新生成工程做对照。
- AI 使用情况见根目录 [AI.MD](AI.MD)。
