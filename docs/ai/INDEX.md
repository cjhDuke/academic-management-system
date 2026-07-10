# 代码记忆索引

## 项目入口

- Qt 工程：`ChenjhQtMIS/ChenjhQtMIS.pro`
- 程序入口：`ChenjhQtMIS/src/main.cpp`
- 构建产物：`ChenjhQtMIS/release/ChenjhQtMIS.exe`
- 手动账号脚本：`ChenjhQtMIS/sql/09_app_accounts.sql`
- 发布脚本：`ChenjhQtMIS/deploy-release.ps1`，默认生成未签名可运行发布包；传 `-Sign` 才调用本机自签名。
- 本机签名脚本：`ChenjhQtMIS/sign-local.ps1`

## 关键模块

- `DatabaseManager`：封装 QPSQL 连接，默认连接 `192.168.174.128:26000 / ChenjhMIS11 / cjh_mis11`，并设置 `search_path`。
- `AppSettings`：从 QSettings 读取/保存数据库连接配置；默认密码已按课程设计本机环境填入 `CourseDesign@2026#11`。
- `AppStyle`：应用全局 Fusion/QSS 主题，当前采用方案A蓝白教务系统风格，负责主窗口、对话框、侧栏、表格、按钮等视觉风格。
- `AuthService`：创建/修复 `Chenjh_UserAccounts11`，初始化管理员、学生、教师账号，执行 SHA-256 密码校验。
- `ConnectionDialog` 和 `LoginDialog`：启动连接窗口和三角色登录窗口。
- `MainWindow`：按角色组装导航页。顶部 `注销登录` 发出 `logoutRequested`，由 `main.cpp` 回到登录循环；`退出程序` 才结束应用。
- `AccountPage`：管理员专用用户管理页，隐藏密码哈希，支持新增账号、重置密码、启用/停用账号。
- `QueryPage`：只读 SQL 查询页，适合视图、统计和日志展示；视图页使用“筛选字段 + 关键词”做结果内搜索，不向用户暴露 SQL 条件。
- `FilterUtils`：封装字段筛选下拉值到 `QSortFilterProxyModel` 列号的映射，供视图页搜索和核心测试复用。
- `TablePage`：管理员通用表维护页，使用 `QSqlTableModel` 和手动提交。
- `TablePage` 已做字段中文映射和中文筛选表单；不要再暴露 `cjh_*` 字段名或 SQL WHERE 输入框给用户。
- `GradeEntryPage`：教师成绩维护页，成绩保存必须调用 `proc_Chenjh_Innov_RecordGrade11`。
- `ui-demos/`：静态 UI 原型目录，用于让用户先审核风格，再统一迁移到 Qt QSS/Widgets。

## 数据流约定

- 数据库连接窗口默认使用课程设计数据库信息，并通过 QSettings 记住连接配置。
- 登录账号表是新增应用表；原有基础表、视图、触发器、存储过程和创新点对象不重建。
- 教师成绩录入必须经过 `proc_Chenjh_Innov_RecordGrade11`，这样数据库端教师权限检查、等级派生、学分维护和日志留痕才会生效。
- 课程统计通过 `proc_Chenjh_Innov_CourseStatistics11` 写入 `Chenjh_CourseStatisticsResult11` 后再展示。
- 创新点演示不要放在应用程序导航里；保留在 SQL 脚本、截图材料或外部答辩说明中。

## 验证

- 核心单元测试在 `ChenjhQtMIS/tests/tst_core.cpp`，覆盖密码哈希、角色转换、默认账号规则、课程设计数据库默认参数、视图字段筛选映射和 QPSQL 驱动可见性。
- 主程序使用 Qt 6.8.3 MinGW 构建，构建前应把 `D:\Qt\Tools\mingw1310_64\bin` 放到 PATH 前面，避免误用旧的 `D:\MinGW` 链接器。
- 如果 Qt 程序提示 QPSQL 驱动无法加载，优先检查 `qsqlpsql.dll`、`libpq.dll` 和 PostgreSQL/openGauss 客户端依赖。
- Windows Application Control 在本机实测会拦截当前自签名发布 exe，但允许未签名发布 exe 启动；优先给用户 `dist/ChenjhQtMIS/ChenjhQtMIS.exe` 默认未签名可运行包，需要签名材料时再运行 `deploy-release.ps1 -Sign` 或 `sign-local.ps1`。
