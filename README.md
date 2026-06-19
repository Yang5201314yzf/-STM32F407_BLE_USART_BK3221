# STM32F407 蓝牙通信项目

## 📋 项目描述

基于 STM32F407 微控制器的个人学习项目。该项目通过蓝牙模块（BK3231）实现 STM32F407 与 PC 和手机之间的无线通信，使用 USART 接口与蓝牙模块进行数据交互。

## 🎯 项目功能

- 🔗 通过蓝牙模块连接 PC 和手机
- 📡 使用 USART1 和 USART2 进行串口通信
- 💬 实现双向数据传输
- 📱 支持移动设备和计算机的远程控制和数据采集

## 🛠️ 硬件配置

### 核心微控制器
- **主控芯片：** STM32F407VGT6
- **主频：** 168 MHz
- **内存：** 1MB Flash + 192KB SRAM

### 通信模块
- **蓝牙模块：** BK3231
- **连接方式：** UART（USART1 / USART2）
- **波特率：** 9600 bps（可配置）

### 关键接口
- **USART1：** 连接蓝牙模块进行通信
- **USART2：** 备用串口或调试接口

## 📁 项目结构

```
-STM32F407_BLE_USART_BK3221/
├── README.md                          # 项目说明文档
├── USART1_USART2_to_BK3231/          # BK3231 蓝牙模块驱动
│   └── [蓝牙驱动代码和配置]
├── USART1_USART2_to_BK3231.zip       # 蓝牙模块完整项目压缩包
├── USART_DEMO(1)/                    # UART 通信演示项目
└── USART_DEMO(1).zip                 # 演示项目压缩包
```

## 🚀 快速开始

### 1. 环境准备
- **IDE：** Keil MDK-ARM 或 STM32CubeIDE
- **编译器：** ARM Compiler 或 GCC
- **烧录工具：** ST-Link 或其他调试器

### 2. 硬件连接
```
STM32F407          BK3231蓝牙模块
├─ PA9  (TX) ──→ RX (接收)
├─ PA10 (RX) ←── TX (发送)
├─ GND  ────→ GND (共地)
└─ 3.3V ────→ VCC (电源)
```

### 3. 项目配置
1. 解压 `USART1_USART2_to_BK3231.zip` 或 `USART_DEMO(1).zip`
2. 在 IDE 中打开项目
3. 配置时钟和 UART 参数
4. 编译并烧录到 STM32F407

### 4. 通信测试
- 使用串口监视工具（如 Serial Port Monitor）测试 UART 连接
- 通过蓝牙接收器连接手机或 PC，验证无线通信功能

## 📝 使用说明

### USART 初始化
```c
// USART1 配置示例
void USART1_Init(void) {
    // 配置波特率、数据位、停止位等参数
    // 使用 HAL 库或寄存器直接配置
}
```

### 蓝牙数据收发
```c
// 发送数据到蓝牙模块
HAL_UART_Transmit(&huart1, (uint8_t*)data, length, HAL_MAX_DELAY);

// 接收蓝牙数据
HAL_UART_Receive(&huart1, (uint8_t*)buffer, length, HAL_MAX_DELAY);
```

## 📦 文件说明

| 文件名 | 说明 |
|--------|------|
| `USART1_USART2_to_BK3231.zip` | BK3231 蓝牙模块的完整驱动和示例代码 |
| `USART1_USART2_to_BK3231/` | 解压后的蓝牙模块项目目录 |
| `USART_DEMO(1).zip` | UART 通信的演示和测试代码 |
| `USART_DEMO(1)/` | 解压后的演示项目目录 |

## 🔧 常见问题

### Q1: 蓝牙模块无响应？
- 检查硬件连接是否正确
- 确认波特率设置一致（默认 9600 bps）
- 检查电源是否充足

### Q2: 数据传输错误？
- 使用逻辑分析仪检查 UART 信号
- 验证发送/接收 GPIO 配置
- 检查中断优先级设置

### Q3: 手机连接失败？
- 确保蓝牙模块已配对
- 检查蓝牙模块的 AT 命令配置
- 重启蓝牙模块重新配对

## 📚 学习资源

- [STM32F407 参考手册](https://www.st.com/)
- [BK3231 蓝牙模块文档](https://www.bkwireless.com/)
- STM32 HAL 库文档

## 💡 改进计划

- [ ] 添加更详细的硬件电路图
- [ ] 实现蓝牙配对和连接管理
- [ ] 添加数据加密和验证机制
- [ ] 支持更多外设集成（如传感器）
- [ ] 性能优化和低功耗模式

## 📄 许可证

此项目为个人学习项目，可自由使用和修改。

## 👤 作者

- **GitHub：** [Yang5201314yzf](https://github.com/Yang5201314yzf)
- **创建时间：** 2026年6月19日

---

如有问题或建议，欢迎提交 Issue 或 Pull Request！
