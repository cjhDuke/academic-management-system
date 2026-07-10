/*
  陈俊涵（Chen Jun Han）11组
  文件 03：创建触发器

  触发器 1：
  插入或修改成绩时，自动生成等级成绩和成绩录入时间。

  触发器 2：
  插入、修改或删除成绩后，自动重新计算学生已修学分总数。

  截图建议：
  1. 截 CREATE FUNCTION / CREATE TRIGGER 成功。
  2. 截最后 UPDATE 成绩后，等级成绩和已修学分自动变化的查询结果。
*/

DROP TRIGGER IF EXISTS "trg_Chenjh_EG_SetGrade11"
ON "cjh_mis11"."Chenjh_EnrollmentGrades11";

DROP TRIGGER IF EXISTS "trg_Chenjh_EG_UpdateCredits11"
ON "cjh_mis11"."Chenjh_EnrollmentGrades11";

DROP FUNCTION IF EXISTS "cjh_mis11"."fn_Chenjh_SetGradeLevel11"() CASCADE;
DROP FUNCTION IF EXISTS "cjh_mis11"."fn_Chenjh_RecalcStudentCredits11"(VARCHAR) CASCADE;
DROP FUNCTION IF EXISTS "cjh_mis11"."fn_Chenjh_EG_UpdateCredits11"() CASCADE;

CREATE OR REPLACE FUNCTION "cjh_mis11"."fn_Chenjh_SetGradeLevel11"()
RETURNS trigger AS $$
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
$$ LANGUAGE plpgsql;

CREATE OR REPLACE FUNCTION "cjh_mis11"."fn_Chenjh_RecalcStudentCredits11"(p_sno VARCHAR)
RETURNS void AS $$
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
$$ LANGUAGE plpgsql;

CREATE OR REPLACE FUNCTION "cjh_mis11"."fn_Chenjh_EG_UpdateCredits11"()
RETURNS trigger AS $$
BEGIN
    IF TG_OP = 'DELETE' THEN
        PERFORM "cjh_mis11"."fn_Chenjh_RecalcStudentCredits11"(OLD."cjh_Sno11");
        RETURN OLD;
    ELSE
        PERFORM "cjh_mis11"."fn_Chenjh_RecalcStudentCredits11"(NEW."cjh_Sno11");

        IF TG_OP = 'UPDATE' AND OLD."cjh_Sno11" <> NEW."cjh_Sno11" THEN
            PERFORM "cjh_mis11"."fn_Chenjh_RecalcStudentCredits11"(OLD."cjh_Sno11");
        END IF;

        RETURN NEW;
    END IF;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER "trg_Chenjh_EG_SetGrade11"
BEFORE INSERT OR UPDATE
ON "cjh_mis11"."Chenjh_EnrollmentGrades11"
FOR EACH ROW
EXECUTE PROCEDURE "cjh_mis11"."fn_Chenjh_SetGradeLevel11"();

CREATE TRIGGER "trg_Chenjh_EG_UpdateCredits11"
AFTER INSERT OR UPDATE OR DELETE
ON "cjh_mis11"."Chenjh_EnrollmentGrades11"
FOR EACH ROW
EXECUTE PROCEDURE "cjh_mis11"."fn_Chenjh_EG_UpdateCredits11"();

SELECT
    n.nspname AS "模式名",
    c.relname AS "表名",
    t.tgname AS "触发器名"
FROM pg_trigger t
JOIN pg_class c ON t.tgrelid = c.oid
JOIN pg_namespace n ON c.relnamespace = n.oid
WHERE n.nspname = 'cjh_mis11'
  AND t.tgname LIKE 'trg_Chenjh_%'
  AND NOT t.tgisinternal
ORDER BY t.tgname;

DELETE FROM "cjh_mis11"."Chenjh_EnrollmentGrades11"
WHERE "cjh_Sno11" = 'S20241101'
  AND "cjh_OfferingNo11" = 'OFF007';

INSERT INTO "cjh_mis11"."Chenjh_EnrollmentGrades11"
("cjh_Sno11", "cjh_OfferingNo11", "cjh_EnrollTime11", "cjh_Score11", "cjh_EnteredByTno11")
VALUES
('S20241101', 'OFF007', CURRENT_TIMESTAMP, 88, 'T001');

SELECT
    s."cjh_Sno11" AS "学号",
    s."cjh_Sname11" AS "姓名",
    s."cjh_TotalCredits11" AS "触发器更新后的已修学分",
    eg."cjh_OfferingNo11" AS "开课编号",
    eg."cjh_Score11" AS "成绩",
    eg."cjh_GradeLevel11" AS "自动生成等级成绩",
    eg."cjh_InputTime11" AS "自动生成录入时间"
FROM "cjh_mis11"."Chenjh_Students11" s
JOIN "cjh_mis11"."Chenjh_EnrollmentGrades11" eg
    ON s."cjh_Sno11" = eg."cjh_Sno11"
WHERE s."cjh_Sno11" = 'S20241101'
ORDER BY eg."cjh_OfferingNo11";
