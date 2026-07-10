# Qt 高校教务管理系统

这是基于 Qt 6.8.3 Widgets 的桌面端教务管理系统，直接通过 `QSqlDatabase + QPSQL` 连接现有 openGauss/GaussDB 数据库，不重建 `ChenjhMIS11`。

界面采用方案 C：深灰窄图标栏、白色顶部工具区、珊瑚红主操作色，以及独立的字段筛选面板和高密度数据表格。程序会优先使用默认或已保存的数据库配置自动连接，连接失败时才显示配置窗口。

## 构建

在 PowerShell 中执行：

```powershell
cd "C:\Users\DukeChen\Desktop\数据库课程设计\ChenjhQtMIS"
$env:PATH='D:\Qt\Tools\mingw1310_64\bin;D:\Qt\6.8.3\mingw_64\bin;' + $env:PATH
& 'D:\Qt\6.8.3\mingw_64\bin\qmake.exe' ChenjhQtMIS.pro
& 'D:\Qt\Tools\mingw1310_64\bin\mingw32-make.exe'
```

生成程序：

```text
C:\Users\DukeChen\Desktop\数据库课程设计\ChenjhQtMIS\release\ChenjhQtMIS.exe
```

如果要双击运行，推荐先生成干净的发布目录：

```powershell
cd "C:\Users\DukeChen\Desktop\数据库课程设计\ChenjhQtMIS"
powershell -NoProfile -ExecutionPolicy Bypass -File .\deploy-release.ps1
```

然后双击：

```text
C:\Users\DukeChen\Desktop\数据库课程设计\ChenjhQtMIS\dist\ChenjhQtMIS\ChenjhQtMIS.exe
```

如果需要生成带本机自签名的 exe，可以执行：

```powershell
cd "C:\Users\DukeChen\Desktop\数据库课程设计\ChenjhQtMIS"
powershell -NoProfile -ExecutionPolicy Bypass -File .\deploy-release.ps1 -Sign
```

注意：本机自签名只能让 Authenticode 显示签名有效，不等于一定能通过 Windows Smart App Control / WDAC。当前机器实测自签名发布 exe 会被 Application Control 拦截，所以默认发布脚本保留未签名 exe，优先保证双击能运行。正式交付若必须签名，需要学校或个人购买的受信任代码签名证书。

也可以从脚本启动 release 目录中的程序，脚本会临时补齐 Qt 运行库和 `libpq.dll` 路径：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\run-ChenjhQtMIS.ps1
```

## 数据库连接

启动程序后先进入连接窗口，默认值如下，密码也已默认填入，连接成功后会记住本次配置：

```text
主机：192.168.174.128
端口：26000
数据库：ChenjhMIS11
用户名：cjh_mis11
Schema：cjh_mis11
密码：CourseDesign@2026#11
```

若提示没有 `QPSQL` 驱动或无法加载驱动，需要确认 `D:\Qt\6.8.3\mingw_64\plugins\sqldrivers\qsqlpsql.dll` 可用，并补齐 PostgreSQL/openGauss 客户端依赖，例如 `libpq.dll` 及其 OpenSSL 相关 DLL。

本机已发现 `libpq.dll` 位于 `C:\Program Files\psqlODBC\1600\bin`，启动脚本已把该目录加入本进程 PATH。

## 默认账号

首次登录前，程序会自动创建或修复 `cjh_mis11.Chenjh_UserAccounts11`，并补齐缺失账号：

```text
管理员：admin / admin123
学生：学号 / 123456
教师：教师编号 / 123456
```

也可以手动执行 `sql/09_app_accounts.sql` 创建账号表和初始账号。

## 功能范围

学生端：
- 查看个人基本信息、成绩分析、个人排名、学业预警。
- 成绩页展示课程学分、成绩、等级、是否及格、绩点、学分绩点，并支持按中文字段搜索。

教师端：
- 查看本人任课课程。
- 在学生成绩表中双击“成绩”单元格直接录入或修改，提交后通过 `proc_Chenjh_Innov_RecordGrade11` 保存，并自动刷新等级成绩、录入时间和录入教师。
- 通过 `proc_Chenjh_Innov_CourseStatistics11` 生成课程统计。
- 查看本人任课课程相关的成绩修改日志。

管理员端：
- 维护学生、教师、课程、学院、专业、班级、地区、学期、开课、班级开课、教师任课、上课安排、选课成绩和用户账号。
- 查看全部基础统计视图，以及成绩分析、学生排名、学业预警、成绩日志、课程统计等业务视图。
- 使用专门的用户管理页新增账号、重置密码、启用/停用账号，不直接暴露密码哈希。
- 支持重算学生已修学分。

通用表维护：
- 基本表字段在界面中显示中文业务名，例如 `cjh_Sno11` 显示为“学号”，`cjh_OfferingNo11` 显示为“开课编号”。
- 筛选区使用“筛选字段 + 关键词”的中文表单，不要求用户输入 SQL 条件。
- 视图、统计和日志页面同样使用“筛选字段 + 关键词”的中文筛选方式。
- 创新点演示不再放入程序内；答辩演示建议使用 SQL 脚本或截图材料单独展示。

## UI 原型

`ui-demos` 目录下提供了 3 个静态界面方案，可直接双击打开：

- `ui-demos/demo-a-blue-academic.html`：蓝白教务官网风，已作为当前 Qt 主题方向。
- `ui-demos/demo-b-sidebar-admin.html`：左侧导航管理端。
- `ui-demos/demo-c-compact-console.html`：紧凑工作台。

## 登录和退出

- 顶部 `注销登录` 会关闭当前主窗口并回到登录窗口，不断开数据库连接。
- 顶部 `退出程序` 才会结束应用。
- `deploy-release.ps1` 默认生成 `dist\ChenjhQtMIS\ChenjhQtMIS.exe` 未签名发布包；本机实测该版本可以启动。传入 `-Sign` 会改用本机自签名，但可能被 Windows Application Control 拦截。

## 数据库能力对象

- `Chenjh_V_GradeAnalysis11`：成绩自动派生，显示是否及格、绩点、学分绩点。
- `Chenjh_Students11.cjh_TotalCredits11`：成绩修改后由触发器维护已修学分。
- `Chenjh_GradeChangeLogs11`：成绩修改留痕。
- `Chenjh_V_StudentRank11`：学生排名，管理员页面默认按综合排名从第 1 名开始显示，可点击表头切换升降序。
- `Chenjh_V_AcademicWarning11`：学业预警。
- `proc_Chenjh_Innov_RecordGrade11`：教师权限检查与统一成绩入口。
- `Chenjh_CourseStatisticsResult11`：课程统计结果。
