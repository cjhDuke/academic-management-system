/*
  陈俊涵（Chen Jun Han）11组
  文件 08：创新点演示脚本

  前提：
  先执行 ChenjhMIS11_07_创新点对象_不改原表.sql。

  截图建议：
  按本文件每个小节单独截图。
*/

/* 1. 成绩自动派生视图：是否及格、绩点、学分绩点不是存储字段，而是视图实时计算 */
SELECT
    "学号",
    "姓名",
    "班级",
    "课程名称",
    "成绩",
    "等级成绩",
    "是否及格",
    "绩点",
    "学分绩点"
FROM "cjh_mis11"."Chenjh_V_GradeAnalysis11"
WHERE "学号" = 'S20241102'
ORDER BY "开课编号";

/* 2. 清理本次演示日志，便于截图看清楚 */
DELETE FROM "cjh_mis11"."Chenjh_GradeChangeLogs11"
WHERE "cjh_Sno11" = 'S20241102'
  AND "cjh_OfferingNo11" = 'OFF007';

/* 3. 存储过程录入成绩：先把 S20241102 的数据库系统成绩录为 59 分 */
CALL "cjh_mis11"."proc_Chenjh_Innov_RecordGrade11"('S20241102', 'OFF007', 59, 'T001');

SELECT
    "学号",
    "姓名",
    "课程名称",
    "成绩",
    "等级成绩",
    "是否及格",
    "绩点",
    "学分绩点"
FROM "cjh_mis11"."Chenjh_V_GradeAnalysis11"
WHERE "学号" = 'S20241102'
  AND "开课编号" = 'OFF007';

SELECT
    "cjh_Sno11" AS "学号",
    "cjh_Sname11" AS "姓名",
    "cjh_TotalCredits11" AS "59分时已修学分"
FROM "cjh_mis11"."Chenjh_Students11"
WHERE "cjh_Sno11" = 'S20241102';

/* 4. 再把 59 分改成 60 分：触发等级变化、学分增加、日志记录 */
CALL "cjh_mis11"."proc_Chenjh_Innov_RecordGrade11"('S20241102', 'OFF007', 60, 'T001');

SELECT
    "学号",
    "姓名",
    "课程名称",
    "成绩",
    "等级成绩",
    "是否及格",
    "绩点",
    "学分绩点"
FROM "cjh_mis11"."Chenjh_V_GradeAnalysis11"
WHERE "学号" = 'S20241102'
  AND "开课编号" = 'OFF007';

SELECT
    "cjh_Sno11" AS "学号",
    "cjh_Sname11" AS "姓名",
    "cjh_TotalCredits11" AS "60分后已修学分"
FROM "cjh_mis11"."Chenjh_Students11"
WHERE "cjh_Sno11" = 'S20241102';

/* 5. 成绩修改日志：查看 59 分改 60 分的留痕记录 */
SELECT
    "cjh_LogNo11" AS "日志编号",
    "cjh_Sno11" AS "学号",
    "cjh_OfferingNo11" AS "开课编号",
    "cjh_OldScore11" AS "原成绩",
    "cjh_NewScore11" AS "新成绩",
    "cjh_OldGradeLevel11" AS "原等级",
    "cjh_NewGradeLevel11" AS "新等级",
    "cjh_OperatorTno11" AS "操作教师",
    "cjh_ChangedAt11" AS "修改时间"
FROM "cjh_mis11"."Chenjh_GradeChangeLogs11"
WHERE "cjh_Sno11" = 'S20241102'
  AND "cjh_OfferingNo11" = 'OFF007'
ORDER BY "cjh_LogNo11";

/* 6. 学生成绩排名视图 */
SELECT *
FROM "cjh_mis11"."Chenjh_V_StudentRank11"
ORDER BY "综合排名"
LIMIT 15;

/* 7. 学业预警视图 */
SELECT *
FROM "cjh_mis11"."Chenjh_V_AcademicWarning11"
ORDER BY "预警状态" DESC, "不及格课程数" DESC, "平均绩点";

/* 8. 课程统计存储过程：统计 OFF001 课程平均分、最高分、最低分、及格率 */
CALL "cjh_mis11"."proc_Chenjh_Innov_CourseStatistics11"('OFF001');

SELECT
    "cjh_OfferingNo11" AS "开课编号",
    "cjh_CourseName11" AS "课程名称",
    "cjh_StudentCount11" AS "参考人数",
    "cjh_AvgScore11" AS "平均分",
    "cjh_MaxScore11" AS "最高分",
    "cjh_MinScore11" AS "最低分",
    "cjh_PassRate11" AS "及格率百分比",
    "cjh_CreatedAt11" AS "统计时间"
FROM "cjh_mis11"."Chenjh_CourseStatisticsResult11"
WHERE "cjh_OfferingNo11" = 'OFF001'
ORDER BY "cjh_StatNo11" DESC
LIMIT 1;

/* 9. 教师权限检查演示：T006 不是 OFF007 任课教师，执行下面语句会报错，截图可体现权限控制。
   如果你不想看到报错，可以不执行这一段。 */
-- CALL "cjh_mis11"."proc_Chenjh_Innov_RecordGrade11"('S20241102', 'OFF007', 88, 'T006');
