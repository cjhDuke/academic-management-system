/*
  陈俊涵（Chen Jun Han）11组
  文件 07：创新点对象创建脚本（不修改原有15张基本表）

  创新点包括：
  1. 成绩自动派生：通过视图实时计算是否及格、绩点、学分绩点。
  2. 已修学分自动维护：通过触发器自动维护学生已修学分总数。
  3. 成绩修改留痕：通过日志表和触发器记录成绩修改历史。
  4. 排名与学业预警：通过视图生成排名和预警结果。
  5. 教师录入权限检查：通过存储过程限制非任课教师录入成绩。

  使用方法：
  Navicat 连接 ChenjhMIS11 后，复制本文件内容执行。

  注意：
  本脚本不 ALTER 原有基本表，只新增辅助表、视图、触发器函数、触发器和存储过程。
*/

/* 一、清理旧版创新点对象，保证脚本可以重复执行 */

DROP TRIGGER IF EXISTS "trg_Chenjh_Innov_SetGrade11"
ON "cjh_mis11"."Chenjh_EnrollmentGrades11";

DROP TRIGGER IF EXISTS "trg_Chenjh_Innov_UpdateCredits11"
ON "cjh_mis11"."Chenjh_EnrollmentGrades11";

DROP TRIGGER IF EXISTS "trg_Chenjh_Innov_GradeLog11"
ON "cjh_mis11"."Chenjh_EnrollmentGrades11";

DROP PROCEDURE IF EXISTS "cjh_mis11"."proc_Chenjh_Innov_RecordGrade11"(VARCHAR, VARCHAR, NUMERIC, VARCHAR);
DROP PROCEDURE IF EXISTS "cjh_mis11"."proc_Chenjh_Innov_CourseStatistics11"(VARCHAR);

DROP FUNCTION IF EXISTS "cjh_mis11"."fn_Chenjh_Innov_SetGrade11"() CASCADE;
DROP FUNCTION IF EXISTS "cjh_mis11"."fn_Chenjh_Innov_RecalcCredits11"(VARCHAR) CASCADE;
DROP FUNCTION IF EXISTS "cjh_mis11"."fn_Chenjh_Innov_UpdateCredits11"() CASCADE;
DROP FUNCTION IF EXISTS "cjh_mis11"."fn_Chenjh_Innov_GradeLog11"() CASCADE;

DROP VIEW IF EXISTS "cjh_mis11"."Chenjh_V_AcademicWarning11" CASCADE;
DROP VIEW IF EXISTS "cjh_mis11"."Chenjh_V_StudentRank11" CASCADE;
DROP VIEW IF EXISTS "cjh_mis11"."Chenjh_V_GradeAnalysis11" CASCADE;

DROP TABLE IF EXISTS "cjh_mis11"."Chenjh_CourseStatisticsResult11" CASCADE;
DROP TABLE IF EXISTS "cjh_mis11"."Chenjh_GradeChangeLogs11" CASCADE;

DROP SEQUENCE IF EXISTS "cjh_mis11"."seq_Chenjh_CourseStatisticsResult11";
DROP SEQUENCE IF EXISTS "cjh_mis11"."seq_Chenjh_GradeChangeLogs11";

/* 二、新增辅助表：成绩修改日志表、课程统计结果表 */

CREATE SEQUENCE "cjh_mis11"."seq_Chenjh_GradeChangeLogs11"
START WITH 1
INCREMENT BY 1;

CREATE TABLE "cjh_mis11"."Chenjh_GradeChangeLogs11" (
    "cjh_LogNo11"          BIGINT       NOT NULL DEFAULT nextval('"cjh_mis11"."seq_Chenjh_GradeChangeLogs11"'::regclass),
    "cjh_Sno11"            VARCHAR(20)  NOT NULL,
    "cjh_OfferingNo11"     VARCHAR(20)  NOT NULL,
    "cjh_OldScore11"       NUMERIC(5,2),
    "cjh_NewScore11"       NUMERIC(5,2),
    "cjh_OldGradeLevel11"  VARCHAR(10),
    "cjh_NewGradeLevel11"  VARCHAR(10),
    "cjh_OperatorTno11"    VARCHAR(20),
    "cjh_ChangeType11"     VARCHAR(20)  NOT NULL DEFAULT '成绩修改',
    "cjh_ChangedAt11"      TIMESTAMP    NOT NULL DEFAULT CURRENT_TIMESTAMP,
    "cjh_Remark11"         VARCHAR(200),
    CONSTRAINT "pk_Chenjh_GradeChangeLogs11" PRIMARY KEY ("cjh_LogNo11"),
    CONSTRAINT "fk_Chenjh_GCL_Students11"
        FOREIGN KEY ("cjh_Sno11")
        REFERENCES "cjh_mis11"."Chenjh_Students11" ("cjh_Sno11"),
    CONSTRAINT "fk_Chenjh_GCL_Offerings11"
        FOREIGN KEY ("cjh_OfferingNo11")
        REFERENCES "cjh_mis11"."Chenjh_Offerings11" ("cjh_OfferingNo11"),
    CONSTRAINT "fk_Chenjh_GCL_Teachers11"
        FOREIGN KEY ("cjh_OperatorTno11")
        REFERENCES "cjh_mis11"."Chenjh_Teachers11" ("cjh_Tno11")
);

CREATE SEQUENCE "cjh_mis11"."seq_Chenjh_CourseStatisticsResult11"
START WITH 1
INCREMENT BY 1;

CREATE TABLE "cjh_mis11"."Chenjh_CourseStatisticsResult11" (
    "cjh_StatNo11"          BIGINT       NOT NULL DEFAULT nextval('"cjh_mis11"."seq_Chenjh_CourseStatisticsResult11"'::regclass),
    "cjh_OfferingNo11"      VARCHAR(20)  NOT NULL,
    "cjh_CourseName11"      VARCHAR(100) NOT NULL,
    "cjh_StudentCount11"    INTEGER      NOT NULL,
    "cjh_AvgScore11"        NUMERIC(5,2),
    "cjh_MaxScore11"        NUMERIC(5,2),
    "cjh_MinScore11"        NUMERIC(5,2),
    "cjh_PassRate11"        NUMERIC(5,2),
    "cjh_CreatedAt11"       TIMESTAMP    NOT NULL DEFAULT CURRENT_TIMESTAMP,
    CONSTRAINT "pk_Chenjh_CourseStatisticsResult11" PRIMARY KEY ("cjh_StatNo11"),
    CONSTRAINT "fk_Chenjh_CSR_Offerings11"
        FOREIGN KEY ("cjh_OfferingNo11")
        REFERENCES "cjh_mis11"."Chenjh_Offerings11" ("cjh_OfferingNo11")
);

/* 三、创新点视图：成绩分析、学生排名、学业预警 */

CREATE OR REPLACE VIEW "cjh_mis11"."Chenjh_V_GradeAnalysis11" AS
WITH base_data AS (
    SELECT
        eg."cjh_Sno11",
        s."cjh_Sname11",
        cls."cjh_ClassName11",
        eg."cjh_OfferingNo11",
        c."cjh_CourseName11",
        c."cjh_Credits11",
        term."cjh_AcademicYear11",
        term."cjh_TermOrder11",
        eg."cjh_Score11",
        eg."cjh_GradeLevel11",
        CASE
            WHEN eg."cjh_Score11" IS NULL THEN NULL
            WHEN eg."cjh_Score11" >= 90 THEN CAST(4.0 AS NUMERIC(3,1))
            WHEN eg."cjh_Score11" >= 85 THEN CAST(3.7 AS NUMERIC(3,1))
            WHEN eg."cjh_Score11" >= 82 THEN CAST(3.3 AS NUMERIC(3,1))
            WHEN eg."cjh_Score11" >= 78 THEN CAST(3.0 AS NUMERIC(3,1))
            WHEN eg."cjh_Score11" >= 75 THEN CAST(2.7 AS NUMERIC(3,1))
            WHEN eg."cjh_Score11" >= 72 THEN CAST(2.3 AS NUMERIC(3,1))
            WHEN eg."cjh_Score11" >= 68 THEN CAST(2.0 AS NUMERIC(3,1))
            WHEN eg."cjh_Score11" >= 64 THEN CAST(1.5 AS NUMERIC(3,1))
            WHEN eg."cjh_Score11" >= 60 THEN CAST(1.0 AS NUMERIC(3,1))
            ELSE CAST(0.0 AS NUMERIC(3,1))
        END AS grade_point
    FROM "cjh_mis11"."Chenjh_EnrollmentGrades11" eg
    JOIN "cjh_mis11"."Chenjh_Students11" s
        ON eg."cjh_Sno11" = s."cjh_Sno11"
    JOIN "cjh_mis11"."Chenjh_Classes11" cls
        ON s."cjh_ClassNo11" = cls."cjh_ClassNo11"
    JOIN "cjh_mis11"."Chenjh_Offerings11" o
        ON eg."cjh_OfferingNo11" = o."cjh_OfferingNo11"
    JOIN "cjh_mis11"."Chenjh_Courses11" c
        ON o."cjh_CourseNo11" = c."cjh_CourseNo11"
    JOIN "cjh_mis11"."Chenjh_Terms11" term
        ON o."cjh_TermNo11" = term."cjh_TermNo11"
)
SELECT
    "cjh_Sno11" AS "学号",
    "cjh_Sname11" AS "姓名",
    "cjh_ClassName11" AS "班级",
    "cjh_OfferingNo11" AS "开课编号",
    "cjh_CourseName11" AS "课程名称",
    "cjh_Credits11" AS "课程学分",
    "cjh_AcademicYear11" AS "学年",
    "cjh_TermOrder11" AS "学期",
    "cjh_Score11" AS "成绩",
    "cjh_GradeLevel11" AS "等级成绩",
    CASE
        WHEN "cjh_Score11" IS NULL THEN '未录入'
        WHEN "cjh_Score11" >= 60 THEN '是'
        ELSE '否'
    END AS "是否及格",
    grade_point AS "绩点",
    ROUND("cjh_Credits11" * grade_point, 2) AS "学分绩点"
FROM base_data;

CREATE OR REPLACE VIEW "cjh_mis11"."Chenjh_V_StudentRank11" AS
WITH score_base AS (
    SELECT
        "学号",
        "姓名",
        "班级",
        ROUND(AVG("成绩"), 2) AS avg_score,
        ROUND(AVG("绩点"), 2) AS avg_gpa,
        ROUND(SUM("学分绩点") / NULLIF(SUM(CASE WHEN "成绩" IS NOT NULL THEN "课程学分" ELSE 0 END), 0), 2) AS weighted_gpa
    FROM "cjh_mis11"."Chenjh_V_GradeAnalysis11"
    WHERE "成绩" IS NOT NULL
    GROUP BY "学号", "姓名", "班级"
)
SELECT
    "学号",
    "姓名",
    "班级",
    avg_score AS "平均分",
    avg_gpa AS "平均绩点",
    weighted_gpa AS "加权平均绩点",
    RANK() OVER (ORDER BY weighted_gpa DESC, avg_score DESC) AS "综合排名"
FROM score_base;

CREATE OR REPLACE VIEW "cjh_mis11"."Chenjh_V_AcademicWarning11" AS
WITH warning_base AS (
    SELECT
        "学号",
        "姓名",
        "班级",
        COUNT(CASE WHEN "成绩" < 60 THEN 1 END) AS failed_count,
        ROUND(AVG("绩点"), 2) AS avg_gpa,
        COALESCE(SUM(CASE WHEN "成绩" >= 60 THEN "课程学分" ELSE 0 END), 0) AS passed_credits
    FROM "cjh_mis11"."Chenjh_V_GradeAnalysis11"
    WHERE "成绩" IS NOT NULL
    GROUP BY "学号", "姓名", "班级"
)
SELECT
    "学号",
    "姓名",
    "班级",
    failed_count AS "不及格课程数",
    avg_gpa AS "平均绩点",
    passed_credits AS "已获得学分",
    CASE
        WHEN failed_count >= 2 THEN '需要预警'
        WHEN avg_gpa < 2.0 THEN '需要预警'
        WHEN passed_credits < 10 THEN '需要预警'
        ELSE '正常'
    END AS "预警状态",
    CASE
        WHEN failed_count >= 2 THEN '不及格课程数达到2门及以上'
        WHEN avg_gpa < 2.0 THEN '平均绩点低于2.0'
        WHEN passed_credits < 10 THEN '已获得学分低于10'
        ELSE '无'
    END AS "预警原因"
FROM warning_base;

/* 四、触发器函数：自动生成等级、自动更新学分、成绩修改留痕 */

CREATE OR REPLACE FUNCTION "cjh_mis11"."fn_Chenjh_Innov_SetGrade11"()
RETURNS trigger
LANGUAGE plpgsql
AS $$
BEGIN
    IF NEW."cjh_Score11" IS NULL THEN
        NEW."cjh_GradeLevel11" := NULL;
        NEW."cjh_InputTime11" := NULL;
    ELSE
        IF NEW."cjh_Score11" >= 90 THEN
            NEW."cjh_GradeLevel11" := '优';
        ELSIF NEW."cjh_Score11" >= 80 THEN
            NEW."cjh_GradeLevel11" := '良';
        ELSIF NEW."cjh_Score11" >= 70 THEN
            NEW."cjh_GradeLevel11" := '中';
        ELSIF NEW."cjh_Score11" >= 60 THEN
            NEW."cjh_GradeLevel11" := '及格';
        ELSE
            NEW."cjh_GradeLevel11" := '不及格';
        END IF;

        NEW."cjh_InputTime11" := COALESCE(NEW."cjh_InputTime11", CURRENT_TIMESTAMP);
    END IF;

    RETURN NEW;
END;
$$;

CREATE OR REPLACE FUNCTION "cjh_mis11"."fn_Chenjh_Innov_RecalcCredits11"(p_sno VARCHAR)
RETURNS void
LANGUAGE plpgsql
AS $$
BEGIN
    UPDATE "cjh_mis11"."Chenjh_Students11" s
    SET "cjh_TotalCredits11" = COALESCE((
        SELECT SUM(c."cjh_Credits11")
        FROM "cjh_mis11"."Chenjh_EnrollmentGrades11" eg
        JOIN "cjh_mis11"."Chenjh_Offerings11" o
            ON eg."cjh_OfferingNo11" = o."cjh_OfferingNo11"
        JOIN "cjh_mis11"."Chenjh_Courses11" c
            ON o."cjh_CourseNo11" = c."cjh_CourseNo11"
        WHERE eg."cjh_Sno11" = p_sno
          AND eg."cjh_Score11" >= 60
    ), 0)
    WHERE s."cjh_Sno11" = p_sno;
END;
$$;

CREATE OR REPLACE FUNCTION "cjh_mis11"."fn_Chenjh_Innov_UpdateCredits11"()
RETURNS trigger
LANGUAGE plpgsql
AS $$
BEGIN
    IF TG_OP = 'DELETE' THEN
        PERFORM "cjh_mis11"."fn_Chenjh_Innov_RecalcCredits11"(OLD."cjh_Sno11");
        RETURN OLD;
    ELSE
        PERFORM "cjh_mis11"."fn_Chenjh_Innov_RecalcCredits11"(NEW."cjh_Sno11");

        IF TG_OP = 'UPDATE' AND OLD."cjh_Sno11" <> NEW."cjh_Sno11" THEN
            PERFORM "cjh_mis11"."fn_Chenjh_Innov_RecalcCredits11"(OLD."cjh_Sno11");
        END IF;

        RETURN NEW;
    END IF;
END;
$$;

CREATE OR REPLACE FUNCTION "cjh_mis11"."fn_Chenjh_Innov_GradeLog11"()
RETURNS trigger
LANGUAGE plpgsql
AS $$
BEGIN
    IF (OLD."cjh_Score11" IS NULL AND NEW."cjh_Score11" IS NOT NULL)
       OR (OLD."cjh_Score11" IS NOT NULL AND NEW."cjh_Score11" IS NULL)
       OR (OLD."cjh_Score11" IS NOT NULL AND NEW."cjh_Score11" IS NOT NULL AND OLD."cjh_Score11" <> NEW."cjh_Score11") THEN

        INSERT INTO "cjh_mis11"."Chenjh_GradeChangeLogs11"
        ("cjh_Sno11", "cjh_OfferingNo11", "cjh_OldScore11", "cjh_NewScore11",
         "cjh_OldGradeLevel11", "cjh_NewGradeLevel11", "cjh_OperatorTno11", "cjh_Remark11")
        VALUES
        (NEW."cjh_Sno11", NEW."cjh_OfferingNo11", OLD."cjh_Score11", NEW."cjh_Score11",
         OLD."cjh_GradeLevel11", NEW."cjh_GradeLevel11", NEW."cjh_EnteredByTno11",
         '成绩修改触发器自动记录');
    END IF;

    RETURN NEW;
END;
$$;

CREATE TRIGGER "trg_Chenjh_Innov_SetGrade11"
BEFORE INSERT OR UPDATE
ON "cjh_mis11"."Chenjh_EnrollmentGrades11"
FOR EACH ROW
EXECUTE PROCEDURE "cjh_mis11"."fn_Chenjh_Innov_SetGrade11"();

CREATE TRIGGER "trg_Chenjh_Innov_UpdateCredits11"
AFTER INSERT OR UPDATE OR DELETE
ON "cjh_mis11"."Chenjh_EnrollmentGrades11"
FOR EACH ROW
EXECUTE PROCEDURE "cjh_mis11"."fn_Chenjh_Innov_UpdateCredits11"();

CREATE TRIGGER "trg_Chenjh_Innov_GradeLog11"
AFTER UPDATE
ON "cjh_mis11"."Chenjh_EnrollmentGrades11"
FOR EACH ROW
EXECUTE PROCEDURE "cjh_mis11"."fn_Chenjh_Innov_GradeLog11"();

/* 五、存储过程：统一录入成绩、课程统计 */

CREATE OR REPLACE PROCEDURE "cjh_mis11"."proc_Chenjh_Innov_RecordGrade11"(
    p_sno IN VARCHAR,
    p_offering_no IN VARCHAR,
    p_score IN NUMERIC,
    p_teacher_no IN VARCHAR
)
IS
    v_allowed INTEGER;
    v_exists INTEGER;
BEGIN
    SELECT COUNT(*) INTO v_allowed
    FROM "cjh_mis11"."Chenjh_TeacherOfferings11"
    WHERE "cjh_Tno11" = p_teacher_no
      AND "cjh_OfferingNo11" = p_offering_no;

    IF v_allowed = 0 THEN
        RAISE EXCEPTION '教师 % 不是开课记录 % 的任课教师，不能录入该课程成绩', p_teacher_no, p_offering_no;
    END IF;

    SELECT COUNT(*) INTO v_exists
    FROM "cjh_mis11"."Chenjh_EnrollmentGrades11"
    WHERE "cjh_Sno11" = p_sno
      AND "cjh_OfferingNo11" = p_offering_no;

    IF v_exists = 0 THEN
        INSERT INTO "cjh_mis11"."Chenjh_EnrollmentGrades11"
        ("cjh_Sno11", "cjh_OfferingNo11", "cjh_EnrollTime11", "cjh_Score11", "cjh_EnteredByTno11")
        VALUES
        (p_sno, p_offering_no, CURRENT_TIMESTAMP, p_score, p_teacher_no);
    ELSE
        UPDATE "cjh_mis11"."Chenjh_EnrollmentGrades11"
        SET "cjh_Score11" = p_score,
            "cjh_InputTime11" = NULL,
            "cjh_EnteredByTno11" = p_teacher_no
        WHERE "cjh_Sno11" = p_sno
          AND "cjh_OfferingNo11" = p_offering_no;
    END IF;
END;
/

CREATE OR REPLACE PROCEDURE "cjh_mis11"."proc_Chenjh_Innov_CourseStatistics11"(
    p_offering_no IN VARCHAR
)
IS
BEGIN
    DELETE FROM "cjh_mis11"."Chenjh_CourseStatisticsResult11"
    WHERE "cjh_OfferingNo11" = p_offering_no;

    INSERT INTO "cjh_mis11"."Chenjh_CourseStatisticsResult11"
    ("cjh_OfferingNo11", "cjh_CourseName11", "cjh_StudentCount11",
     "cjh_AvgScore11", "cjh_MaxScore11", "cjh_MinScore11", "cjh_PassRate11")
    SELECT
        o."cjh_OfferingNo11",
        c."cjh_CourseName11",
        COUNT(eg."cjh_Sno11") AS student_count,
        ROUND(AVG(eg."cjh_Score11"), 2) AS avg_score,
        MAX(eg."cjh_Score11") AS max_score,
        MIN(eg."cjh_Score11") AS min_score,
        ROUND(
            COUNT(CASE WHEN eg."cjh_Score11" >= 60 THEN 1 END) * 100.0
            / NULLIF(COUNT(eg."cjh_Score11"), 0),
            2
        ) AS pass_rate
    FROM "cjh_mis11"."Chenjh_Offerings11" o
    JOIN "cjh_mis11"."Chenjh_Courses11" c
        ON o."cjh_CourseNo11" = c."cjh_CourseNo11"
    LEFT JOIN "cjh_mis11"."Chenjh_EnrollmentGrades11" eg
        ON o."cjh_OfferingNo11" = eg."cjh_OfferingNo11"
       AND eg."cjh_Score11" IS NOT NULL
    WHERE o."cjh_OfferingNo11" = p_offering_no
    GROUP BY o."cjh_OfferingNo11", c."cjh_CourseName11";
END;
/

/* 六、对象创建结果检查：执行后可截图 */

SELECT '创新点辅助表' AS "对象类型", tablename AS "对象名称"
FROM pg_tables
WHERE schemaname = 'cjh_mis11'
  AND tablename IN ('Chenjh_GradeChangeLogs11', 'Chenjh_CourseStatisticsResult11')
UNION ALL
SELECT '创新点视图' AS "对象类型", viewname AS "对象名称"
FROM pg_views
WHERE schemaname = 'cjh_mis11'
  AND viewname IN ('Chenjh_V_GradeAnalysis11', 'Chenjh_V_StudentRank11', 'Chenjh_V_AcademicWarning11')
ORDER BY "对象类型", "对象名称";

SELECT
    n.nspname AS "模式名",
    c.relname AS "表名",
    t.tgname AS "触发器名"
FROM pg_trigger t
JOIN pg_class c ON t.tgrelid = c.oid
JOIN pg_namespace n ON c.relnamespace = n.oid
WHERE n.nspname = 'cjh_mis11'
  AND t.tgname LIKE 'trg_Chenjh_Innov_%'
  AND NOT t.tgisinternal
ORDER BY t.tgname;
