# 第 13 章 · 中央设备

> 状态：章节骨架。当前实验以 Peripheral 为主，本章用于建立完整双向视角。

## 原书小节

- 13.1 背景
- 13.2 发现设备
- 13.3 连接设备
- 13.4 这个设备能做什么
- 13.5 通用客户端
- 13.6 与服务交互
- 13.7 绑定
- 13.8 变更服务
- 13.9 实现规范

## 本章要回答

- Central 如何扫描、过滤、连接和发现服务？
- 手机或另一块 ESP32 作为 Client 时如何写 CCCD？
- Read、Write、Notify 在 Central 代码里如何对应？
- 服务变化后 Central 如何重新发现？
- 如何实现一个可复用的通用 GATT Client？

## 后续实验方向

在 `labs/` 增加 Central 实验，连接本仓 Peripheral，完成读 State、写 Command、订阅 Telemetry。
