# RTCtester

## 第 16 组 Arduino Uno 实验

| 实验 | 程序 | 功能 |
| --- | --- | --- |
| 温湿度传感器 | [DHTtester.ino](DHTtester/DHTtester.ino) | 串口每约 2 秒输出组号、温度和湿度。温度越高，板载 L 灯闪得越快。 |
| 时钟与数码管 | [RTCtester_Group16.ino](RTCtester_Group16/RTCtester_Group16.ino) | DS1307 提供时间，TM1637 显示 `16:分钟`。串口同时输出时、分、秒。 |

### 接线与运行

断开 USB 后按模块上的标记接线。所有模块的 `VCC` 接 Uno 的 `5V`，`GND` 接 `GND`。

| 模块 | 信号引脚 | Uno 插孔 |
| --- | --- | --- |
| DHT11 | `S` | 数字 `2` |
| DS1307 | `SDA`、`SCL` | `A4`、`A5` |
| TM1637 | `CLK`、`DIO` | 数字 `10`、数字 `9` |

在 Arduino IDE 中打开所选工程目录下的同名 `.ino`，选择 Arduino Uno 和实际串口，验证后上传。两个工程的串口波特率均为 `9600`。请保留工程中的 `src` 目录，其中包含 DHT 驱动和许可证。

时钟工程使用 Uno 自带的 `Wire`，还需要安装 Adafruit RTClib 和兼容 `TM1637.h` 的 Grove 四位数码管库。Arduino IDE 的库管理器可以为 RTClib 安装 Adafruit BusIO 依赖。时钟工程接入 DHT11 后，串口会附带有效的温湿度读数。[Adafruit RTClib](https://github.com/adafruit/RTClib) · [Grove 四位数码管库](https://github.com/Seeed-Studio/Grove_4Digital_Display)

DS1307 时间有误时，在串口监视器选择「换行」，发送形如 `SET 2026-11-23T20:57:08` 的命令，日期和时间换成电脑当前值。收到 `DS1307 synchronized.` 后核对分钟。

### 上板验证

- 温湿度程序的串口输出以 `Group 16` 开头。实测 28.20 °C 时，程序报告的板载灯翻转间隔为 695 ms。28.90 °C 时，间隔为 677 ms。
- 时钟程序校准后，串口报告的数码管目标值从 `16:57` 更新到 `16:58`，与电脑分钟一致。

## 课程原例程

以下内容对应仓库根目录的 `RTCtester.ino`。

使用 Arduino 读取 DS1307 实时时钟，通过 TM1637 四位数码管显示当前的分钟和秒钟。项目用于 Git 与 GitHub 工程托管练习。

### 文件

- `RTCtester.ino`：来自实验准备材料的原始示例，源码保持不变。
- `.gitignore`：排除编译产物、系统文件和常见本地密钥文件。

### 硬件与依赖

需要 Arduino 兼容开发板、DS1307 实时时钟模块和 TM1637 四位数码管模块。示例直接引用 `TM1637.h` 和 `RTClib.h`，请安装与原示例接口兼容的 TM1637 库和 RTClib 库。

TM1637 的 CLK 接开发板 D10，DIO 接 D9。DS1307 使用 I²C，其 SDA、SCL 引脚应按实际开发板确定；模块供电与电平要求应按所用硬件确认。

### 使用

1. 用 Arduino IDE 打开 `RTCtester.ino`。
2. 安装所需库，选择实际使用的开发板和串口。
3. 核对接线后编译，并按需上传到开发板。
4. 串口监视器波特率设置为 9600。

启动时数码管会短暂显示 `ABCD`；随后显示分秒，每秒切换冒号。若 RTC 未运行，程序尝试使用编译时间设置 RTC。

### 更新到 GitHub

在 RTCtester 文件夹中打开 Git Bash。修改并保存文件后，依次执行：

```bash
git add .
git commit -m "说明本次修改"
git push
```

可以用 `git status` 检查文件状态，用 `git log --oneline` 查看本地提交历史。首次推送已关联远程 main 分支，后续直接执行 `git push` 即可。

### 当前状态

以下是根目录原始例程的初始记录。原示例中的 `hour` 变量没有从 RTC 读取赋值，因此串口打印的小时值保持为 0；数码管显示的是分秒。
