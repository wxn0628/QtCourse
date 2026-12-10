# 实验四：多线程程序设计 — 多用户聊天室

本仓库保存 Qt 应用程序开发课程实验四的完整源码。程序采用客户机/服务器模型，使用 `QTcpServer`、`QTcpSocket` 与 `QDataStream` 完成通信，消息以 `QJsonObject` 组织，实现了多用户广播、用户列表同步、重复昵称拦截、客户端退出与异常断开处理。

## 目录结构

- `ChatRoom/ChatRoom.pro`：subdirs 工程入口，包含两个子项目。
- `ChatRoom/ChatServer`：服务器端工程，监听端口 1967，负责连接管理、消息解析、广播与用户列表维护。
- `ChatRoom/ChatClient`：客户端工程，提供登录页面和聊天页面，完成连接、登录、消息收发与退出。

## 编译与运行

环境：Qt 6.12.0（MinGW 64-bit）或 Qt 5.12 及以上版本，需勾选 Qt Network 模块。

1. 用 Qt Creator 打开 `ChatRoom/ChatRoom.pro`。
2. 选择 Desktop Qt MinGW 64-bit 套件，构建整个 subdirs 工程。
3. 先运行 `ChatServer`，点击“启动服务器”。
4. 再运行多个 `ChatClient` 实例。Qt Creator 中从运行目标下拉框选择客户端并多次点击运行旁的小三角形，可同时启动多个客户端。
5. 客户端填写服务器地址 `127.0.0.1`、不同昵称，登录后即可广播消息。

## 消息协议

所有消息经 `QDataStream` 写入 `QTcpSocket`，数据体为 UTF-8 JSON，常用字段如下：

- `login`：客户端登录请求，携带 `username`。
- `user list`：服务器向新登录用户下发当前在线用户数组 `users`。
- `new user` / `user left`：广播用户加入与离开事件。
- `message`：聊天消息，携带 `username` 与 `text`。
- `error`：服务器拒绝重复昵称等原因时返回的错误提示。

## Git 提交说明

本目录已初始化本地仓库并生成初始提交。上传到 GitHub 时可按下列步骤操作：

```
git remote add origin <你的仓库地址>
git branch -M main
git push -u origin main
```

提交历史中的作者信息可在仓库目录中用 `git config user.name` 与 `git config user.email` 调整后再提交。
