# VOFA 串口/网络调试助手

基于 Qt 开发的串口 & TCP 网络调试工具

---

## 📖 项目简介

VOFA 是一款使用 **C++ / Qt** 开发的桌面端串口与网络调试助手，界面简洁美观，功能完善，适用于嵌入式开发、IoT 调试等场景。支持串口通信、TCP 服务端通信，提供 ASCII / HEX 双模式收发，并内置定时发送、历史记录、时间戳等实用功能。

---

## ✨ 功能特性

### 🔌 串口通信

- 自动枚举并列出当前系统所有可用串口
- 支持自定义波特率、数据位、停止位、校验位、流控制
- 下拉框点击时自动刷新串口列表
- 打开/关闭串口一键切换，状态实时反馈

### 🌐 TCP 服务端

- 支持绑定本机任意 IP 与端口，启动 TCP 服务端
- 自动获取并列出本机所有网络接口 IP
- 支持多客户端同时接入，实时显示客户端连接/断开状态
- 可向指定客户端或所有客户端发送数据

### 📨 数据发送

- **ASCII 模式**：直接输入文本发送
- **HEX 模式**：输入十六进制字符串发送，自动校验格式合法性
- 末尾追加选项：`无追加` / `\n` / `\r` / `\n\r` / `\r\n`（HEX 模式下自动禁用追加）
- 支持快捷发送面板（最多 8 条预设指令，点击即可填入发送框）
- **定时发送**：可设置发送间隔（ms）与发送次数，自动停止

### 📥 数据接收

- 接收区支持 **ASCII / HEX** 显示切换
- 支持 **Ctrl + 滚轮** 缩放接收区字体大小
- **时间戳**：可开启/关闭，每条接收数据前显示 `[hh:mm:ss]`
- 实时显示接收区字符计数，一键清空接收区

### 📋 历史记录面板

- 发送成功的内容自动记录，弹出悬浮历史面板
- 点击历史条目快速填入发送框
- 支持一键清空历史记录
- 历史面板自动跟随按钮位置弹出，不遮挡主界面

---

## 🛠️ 开发环境

| 项目 | 版本 |
| --- | --- |
| 开发语言 | C++11 |
| UI 框架 | Qt 5 / Qt 6 |
| 依赖模块 | `Qt Core` `Qt GUI` `Qt Widgets` `Qt SerialPort` `Qt Network` |
| 构建工具 | qmake |

---

## 🚀 编译与运行

### 前置条件

- 已安装 **Qt 5.12+** 或 **Qt 6.x**（含 `Qt SerialPort` 模块）
- 配置好对应版本的 C++ 编译器（MSVC / MinGW / GCC / Clang）

### 使用 Qt Creator 编译

1. 克隆仓库：

   ```bash
   git clone https://github.com/IoTEgr/VOFA.git
   ```

2. 用 Qt Creator 打开 `VOFA.pro`
3. 选择合适的 Kit，点击 **构建 → 运行** 即可

### 使用命令行编译

```bash
cd VOFA
qmake VOFA.pro
make        # Linux/macOS
# 或
mingw32-make   # Windows MinGW
```

---

## 📁 项目结构

```text
VOFA/
├── main.cpp            # 程序入口
├── widget.h / .cpp     # 主窗口逻辑
├── widget.ui           # 主窗口 UI 布局（Qt Designer）
├── mybutton.h / .cpp   # 自定义按钮控件（鼠标悬浮效果）
├── mycombobox.h / .cpp # 自定义下拉框（点击自动刷新串口）
├── mytextedit.h / .cpp # 自定义文本框（Ctrl+滚轮缩放字体）
├── icon.qrc            # 图标资源文件
├── screenshots/        # 界面截图目录
└── icon/               # 图标资源目录
    ├── logo.png
    ├── open.png
    ├── close.png
    ├── time.png
    ├── time1.png
    ├── clear.png
    ├── record.png
    └── back.png
```

---

## 📸 界面预览

### 串口助手界面

![串口助手界面](screenshots/串口助手界面.png)

### 数据收发界面

![数据收发界面](screenshots/数据收发界面.png)

### TCP 服务端界面

![TCP服务端界面](screenshots/TCP服务端界面.png)

### TCP 客户端界面

![TCP客户端界面](screenshots/TCP客户端界面.png)

---

## 📄 License

本项目采用 [MIT License](LICENSE) 开源协议，欢迎自由使用与二次开发。

---

## 🙋 联系与反馈

如有 Bug 反馈或功能建议，欢迎提交 [Issue](https://github.com/IoTEgr/VOFA/issues)。
