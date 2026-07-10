/*
  陈俊涵（Chen Jun Han）11组
  文件 02：创建索引

  截图建议：
  1. 截 CREATE INDEX 执行成功。
  2. 截最后 SELECT 查询索引列表的结果。
*/

DROP INDEX IF EXISTS "cjh_mis11"."idx_Chenjh_Students_Class11";
DROP INDEX IF EXISTS "cjh_mis11"."idx_Chenjh_Students_Region11";
DROP INDEX IF EXISTS "cjh_mis11"."idx_Chenjh_Students_Name11";
DROP INDEX IF EXISTS "cjh_mis11"."idx_Chenjh_Classes_Major11";
DROP INDEX IF EXISTS "cjh_mis11"."idx_Chenjh_Offerings_Course11";
DROP INDEX IF EXISTS "cjh_mis11"."idx_Chenjh_Offerings_Term11";
DROP INDEX IF EXISTS "cjh_mis11"."idx_Chenjh_EG_Sno11";
DROP INDEX IF EXISTS "cjh_mis11"."idx_Chenjh_EG_Offering11";
DROP INDEX IF EXISTS "cjh_mis11"."idx_Chenjh_EG_Score11";
DROP INDEX IF EXISTS "cjh_mis11"."idx_Chenjh_TO_Tno11";
DROP INDEX IF EXISTS "cjh_mis11"."idx_Chenjh_CO_Class11";
DROP INDEX IF EXISTS "cjh_mis11"."idx_Chenjh_Schedules_Offering11";

CREATE INDEX "idx_Chenjh_Students_Class11"
ON "cjh_mis11"."Chenjh_Students11" ("cjh_ClassNo11");

CREATE INDEX "idx_Chenjh_Students_Region11"
ON "cjh_mis11"."Chenjh_Students11" ("cjh_RegionNo11");

CREATE INDEX "idx_Chenjh_Students_Name11"
ON "cjh_mis11"."Chenjh_Students11" ("cjh_Sname11");

CREATE INDEX "idx_Chenjh_Classes_Major11"
ON "cjh_mis11"."Chenjh_Classes11" ("cjh_MajorNo11");

CREATE INDEX "idx_Chenjh_Offerings_Course11"
ON "cjh_mis11"."Chenjh_Offerings11" ("cjh_CourseNo11");

CREATE INDEX "idx_Chenjh_Offerings_Term11"
ON "cjh_mis11"."Chenjh_Offerings11" ("cjh_TermNo11");

CREATE INDEX "idx_Chenjh_EG_Sno11"
ON "cjh_mis11"."Chenjh_EnrollmentGrades11" ("cjh_Sno11");

CREATE INDEX "idx_Chenjh_EG_Offering11"
ON "cjh_mis11"."Chenjh_EnrollmentGrades11" ("cjh_OfferingNo11");

CREATE INDEX "idx_Chenjh_EG_Score11"
ON "cjh_mis11"."Chenjh_EnrollmentGrades11" ("cjh_Score11");

CREATE INDEX "idx_Chenjh_TO_Tno11"
ON "cjh_mis11"."Chenjh_TeacherOfferings11" ("cjh_Tno11");

CREATE INDEX "idx_Chenjh_CO_Class11"
ON "cjh_mis11"."Chenjh_ClassOfferings11" ("cjh_ClassNo11");

CREATE INDEX "idx_Chenjh_Schedules_Offering11"
ON "cjh_mis11"."Chenjh_Schedules11" ("cjh_OfferingNo11");

SELECT
    schemaname AS "模式名",
    tablename AS "表名",
    indexname AS "索引名"
FROM pg_indexes
WHERE schemaname = 'cjh_mis11'
  AND indexname LIKE 'idx_Chenjh_%'
ORDER BY tablename, indexname;
