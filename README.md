# PY32-433MHz-Decoder

433MHz 无线遥控解码库，支持 **PT2262** 和 **EV1527** 协议，运行于普冉 **PY32MD310K** 单片机。

## 功能特性

- ✅ VI521 433MHz 接收芯片驱动
- ✅ PT2262 协议解码
- ✅ EV1527 协议解码
- ✅ UART 串口输出解码结果
- ✅ 实时脉冲捕获与处理
- ✅ 完整的 Keil MDK 工程

## 硬件要求

- **MCU**: PY32MD310K
- **接收芯片**: VI521 (433MHz)
- **频率**: 433.92MHz
- **通信**: UART (串口输出)

## 硬件接线

| VI521 引脚 | PY32MD310K 引脚 | 说明 |
|-----------|-----------------|------|
| VCC       | 3.3V/5.0V       | 电源 |
| GND       | GND             | 地   |
| DATA      | PA0             | 数据输入 (支持外部中断) |

## 文件结构

```
PY32-433MHz-Decoder/
├── README.md                          # 本文件
├── Hardware/
│   └── VI521_PY32MD310K_Schematic.md # 硬件接线图
├── Firmware/
│   ├── vi521_driver.h                # VI521 驱动头文件
│   ├── vi521_driver.c                # VI521 驱动实现
│   ├── pt2262_decoder.h              # PT2262 解码器头文件
│   ├── pt2262_decoder.c              # PT2262 解码器实现
│   ├── ev1527_decoder.h              # EV1527 解码器头文件
│   ├── ev1527_decoder.c              # EV1527 解码器实现
│   ├── uart_output.h                 # UART 输出头文件
│   ├── uart_output.c                 # UART 输出实现
│   └── main.c                        # 主程序示例
└── Doc/
    ├── VI521_Datasheet.md            # VI521 数据手册总结
    ├── PT2262_Protocol.md            # PT2262 协议说明
    └── EV1527_Protocol.md            # EV1527 协议说明
```

## 快速开始

### 1. 硬件连接
按照上表连接 VI521 和 PY32MD310K。

### 2. 编译与烧录
- 在 Keil MDK 中打开工程
- 编译项目
- 使用 PyMCU 程序员烧录到 PY32MD310K

### 3. 测试
- 用遥控器向接收器发送信号
- 通过 UART (9600 baud) 观察解码结果

## 串口输出格式

```
[PT2262 Protocol]
Raw Code: 0xABCDEF
Address: 0xABC
Data: 0xF
Bit Length: 12

[EV1527 Protocol]
Raw Code: 0x123456789A
Address: 0x12345
Data: 0x6789A
Bit Length: 25
```

## 协议说明

### PT2262
- **地址位**: 8-12 位 (三态编码)
- **数据位**: 4 位
- **总长**: 12-16 位
- **脉冲**: 短脉冲 (0) / 长脉冲 (1) / 浮动态

### EV1527
- **地址位**: 20 位 (二进制)
- **数据位**: 4 位
- **总长**: 24 位
- **脉冲**: 高/低电平时长组合编码

## 调试建议

1. **示波器观察**: 在 PA0 引脚用示波器观察接收信号，确认脉冲宽度
2. **串口监控**: 通过串口终端实时查看解码结果
3. **阈值调整**: 根据实际脉冲宽度调整 `vi521_driver.c` 中的时间阈值

## API 接口

### VI521 驱动
```c
void VI521_Init(void);              // 初始化 VI521 和 GPIO/定时器
void VI521_Start(void);             // 启动接收
void VI521_Stop(void);              // 停止接收
uint8_t VI521_GetData(uint32_t *data); // 获取接收到的数据
```

### PT2262 解码器
```c
int PT2262_Decode(const uint32_t *pulses, uint8_t count, 
                  uint32_t *address, uint32_t *data);
```

### EV1527 解码器
```c
int EV1527_Decode(const uint32_t *pulses, uint8_t count,
                  uint32_t *address, uint32_t *data);
```

### UART 输出
```c
void UART_Init(uint32_t baudrate);
void UART_Printf(const char *format, ...);
void UART_PrintDecodeResult(uint8_t protocol, uint32_t addr, uint32_t data);
```

## 常见问题

**Q: 为什么无法接收到信号?**
- A: 检查 VI521 电源连接，确认 PA0 引脚连接正确，用示波器验证信号

**Q: 解码结果不稳定?**
- A: 调整 `vi521_driver.c` 中的脉冲宽度阈值以适应您的接收器

**Q: 如何识别协议类型?**
- A: 库会自动检测，根据脉冲宽度和总长度判断是 PT2262 还是 EV1527

## 许可证

MIT License

## 支持

有问题？提交 Issue 或 Pull Request！

---

**最后更新**: 2025-06-15
**维护者**: ichenhangi-droid