# 医院诊疗系统（实验三）

本项目为 Qt 6.12.0 课程实验三的实现，基于 QtSQL 模块与 Model/View 结构，使用 QStackedWidget 管理登录页、欢迎页、患者管理页与患者编辑页之间的切换。数据库访问集中在 IDatabase 单例中，统一提供连接建立、登录校验、患者模型和增删改查操作；患者列表由 QSqlTableModel 绑定到 QTableView，编辑页使用 QDataWidgetMapper 完成控件与当前记录的双向映射。

仓库中的 HospitalApp.pro 是 qmake 工程文件，可在 Qt Creator 中打开并用 MinGW 64 位套件构建。lab4a.db 是程序运行所需的数据库文件，包含 user、patient、doctor、department 和 user_log 五张表，其中 doctor 表通过 departmentID 外键关联 department 表。程序使用绝对路径 E:/QT/HospitalApp/lab4a.db 打开数据库，因此在本机工程目录下运行最为稳妥；登录测试账号为 wxn，口令为 74123。

新增患者时由代码自动生成 UUID 与创建时间，保存前检查姓名是否为空，删除前弹出确认框，数据库文件缺失或连接失败时程序会给出明确提示。登录、查询、新增、修改、删除与页面回退构成完整闭环，相关步骤截图、异常验证结果和 AI 辅助开发记录见随报告提交的材料。
