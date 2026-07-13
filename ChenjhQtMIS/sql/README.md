# ChenjhMIS11 SQL 执行说明

## 新建空库

1. 在维护数据库执行 `00_database.sql`。
2. 连接 `ChenjhMIS11`，依次执行 `01_schema_tables.sql`、`02_views.sql`、`03_routines_triggers.sql`。
3. 需要演示数据时执行 `04_demo_data.sql`。
4. 执行 `09_app_accounts.sql` 生成管理员、学生和教师账号。
5. 执行 `10_verify.sql`，确认对象、触发器、过程和学分一致性。

`01_schema_tables.sql` 已包含 18 张应用所需表的主外键、CHECK/UNIQUE 约束和业务索引；不创建未被应用使用的遗留表 `Chenjh_AppUsers11`。

## 现有数据库升级

先备份 Schema，再运行：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\sql\apply-upgrade.ps1
```

`08_upgrade_v2026.sql` 只能对尚未升级的旧版 Schema 执行一次。升级脚本使用事务，失败时运行器会回滚；成功后执行 `10_verify.sql`。

## 新增业务规则

- 必修课仅允许关联班级选课；选修课和公共课面向所有学生。
- 选课过程校验开放状态、重复记录、容量和同学期上课时间冲突。
- 只有开放选课且没有成绩的记录可以退选。
- 教师提交前必须录完全部成绩；提交后锁定，管理员退回后才能修改。
- 成绩表只保留创新版等级、学分和日志三个触发器。
