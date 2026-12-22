# ESP32 Remote Image Stream
ESP32 摄像头异地图传，借助 Tailscale 实现无公网 IP 远程预览。

## 简介
本项目基于 ESP-IDF 开发，在 ESP32-S3 上驱动摄像头，通过 HTTP 输出图像流。
搭配 Tailscale，可以在外网直接访问摄像头画面，不需要公网 IP、端口映射。
tailscale需自行下载客户端，

提供两种访问方案：
- ✅ 子网路由：远端设备直接访问 ESP32 内网地址
- ✅ 反向代理：通过 Windows 节点转发，暴露范围更小，安全性更高

## 硬件
- ESP32-S3
- OV2640摄像头
- Windows 电脑（作为 Tailscale 中继节点）
- 手机/其他终端（安装 Tailscale 查看画面）

## 开发环境
- ESP-IDF
- Tailscale

## 编译烧录
```bash
idf.py set-target esp32s3
idf.py build flash monitor
