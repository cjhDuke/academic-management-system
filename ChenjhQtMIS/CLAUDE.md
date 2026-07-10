# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## 构建与运行

```powershell
# 构建（Debug + Release）
$env:PATH='D:\Qt\Tools\mingw1310_64\bin;D:\Qt\6.8.3\mingw_64\bin;' + $env:PATH
& 'D:\Qt\6.8.3\mingw_64\bin\qmake.exe' ChenjhQtMIS.pro
& 'D:\Qt\Tools\mingw1310_64\bin\mingw32-make.exe'

# 发布打包（生成 dist\ChenjhQtMIS\ChenjhQtMIS.exe）
powershell -NoProfile -ExecutionPolicy Bypass -File .\deploy-release.ps1

# 从脚本启动（自动补齐 DLL 路径）
powershell -NoProfile -ExecutionPolicy Bypass -File .\run-ChenjhQtMIS.ps1

# 运行测试
$env:PATH='D:\Qt\Tools\mingw1310_64\bin;D:\Qt\6.8.3\mingw_64\bin;' + $env:PATH
cd tests; & 'D:\Qt\6.8.3\mingw_64\bin\qmake.exe' tests.pro; & 'D:\Qt\Tools\mingw1310_64\bin\mingw32-make.exe'; cd ..
.\tests\release\tst_core.exe
```

## 技术栈

- **Qt 6.8.3** (Widgets, SQL, Test) — MinGW 64-bit, qmake 构建
- **数据库**: openGauss/GaussDB，通过 QPSQL 驱动直连（需要 `libpq.dll`）
- **Schema**: `cjh_mis11`，所有表名/列名带 `11` 后缀
- **C++17**，无 `.ui` 文件，所有界面纯代码构建

## 应用启动流程

`main.cpp` → `ConnectionDialog`（数据库连接）→ `LoginDialog`（认证，首次自动建账号表）→ `MainWindow`（注销可回到登录窗口，不关闭数据库连接）

## 核心类

| 类 | 职责 |
|---|---|
| `DatabaseManager` | 单例，管理 `QSqlDatabase` 连接，提供 `qualifiedName()` / `quotedSchema()` 等 schema 限定方法 |
| `AuthService` | 建账号表、SHA-256 密码登录、首次启动补齐默认账号 |
| `AppStyle` | 全局蓝白教务主题（Fusion + QSS），字号 10pt Microsoft YaHei UI |
| `AppSettings` | 通过 `QSettings` 持久化/恢复数据库连接配置 |
| `Role` | 枚举 `Admin/Teacher/Student/Unknown`，含中文标签和数据库值互转 |
| `Security` | `passwordHash()` SHA-256、默认账号名生成规则 |
| `FilterUtils` | 将中文字段标签映射到 proxy model 列索引 |

### 页面组件

- **`TablePage`** — 通用 CRUD 表维护页。基于 `QSqlTableModel` + `QTableView`，支持增删改、提交、回滚、中文筛选。传入表名即可自动生成管理界面。管理员端 13 张基础表都通过它维护。
- **`QueryPage`** — 只读查询视图页。基于 `QSqlQueryModel` + `QSortFilterProxyModel`，支持中文筛选和刷新。学生端/教师端的视图、管理员端的统计视图都用它。
- **`GradeEntryPage`** — 教师成绩录入页。通过 `proc_Chenjh_Innov_RecordGrade11` 存储过程录入，通过 `proc_Chenjh_Innov_CourseStatistics11` 生成统计。
- **`AccountPage`** — 管理员用户管理页。创建账号、重置密码、启用/停用，不直接暴露密码哈希。

### MainWindow 导航结构

左侧 `QListWidget` 导航 + 右侧 `QStackedWidget` 页面容器。按角色组装不同页面：

- **学生**: 个人信息、成绩分析、个人排名、学业预警（均为 QueryPage，按学号过滤）
- **教师**: 我的任课（QueryPage）、成绩维护（GradeEntryPage）、相关修改日志（QueryPage）
- **管理员**: 13 张基础表（TablePage）+ 用户管理（AccountPage）+ 10 个视图/统计（QueryPage）+ 系统维护页

## 数据库约定

- 表/视图/存储过程名统一带 `11` 后缀（如 `Chenjh_Students11`、`Chenjh_V_GradeAnalysis11`）
- 列名带 `cjh_` 前缀和 `11` 后缀（如 `cjh_Sno11`、`cjh_PasswordHash11`）
- 界面显示中文业务名，SQL 中使用英文列名
- `DatabaseManager::qualifiedName()` 自动拼接 `"schema"."table"` 格式
- 成绩录入必须走存储过程 `proc_Chenjh_Innov_RecordGrade11`，不允许直接写表
- 账号表 `Chenjh_UserAccounts11` 由 `AuthService::ensureAccountTable()` 自动创建
- 默认密码规则：admin → `admin123`，学生/教师 → `123456`

## 文件编码约定

- 中文字符串使用 `QString::fromUtf8("...")` 或 `QStringLiteral("...")`
- 源码文件 UTF-8，源码中禁止出现 BOM 之外的原始中文字符直接给 Qt API（使用 fromUtf8 包裹）
- `qn()` / `sqlLiteral()` 是 MainWindow 的便捷方法，用于构造安全的 SQL 字符串

