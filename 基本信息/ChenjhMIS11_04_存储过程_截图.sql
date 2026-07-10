/*
  陈俊涵（Chen Jun Han）11组
  文件 04：创建存储过程

  注意：
  openGauss 创建存储过程通常以 / 结束。
  如果 Navicat 一次运行报分隔符问题，就选中一个 CREATE PROCEDURE 到 / 的代码块单独运行。

  存储过程 1：
  proc_Chenjh_RecalcAllCredits11：批量重新计算所有学生已修学分。

  存储过程 2：
  proc_Chenjh_InputScore11：录入或修改某学生某开课记录的成绩，并同步等级和已修学分。
*/

DROP PROCEDURE IF EXISTS "cjh_mis11"."proc_Chenjh_RecalcAllCredits11"();
DROP PROCEDURE IF EXISTS "cjh_mis11"."proc_Chenjh_InputScore11"(VARCHAR, VARCHAR, NUMERIC, VARCHAR);

CREATE OR REPLACE PROCEDURE "cjh_mis11"."proc_Chenjh_RecalcAllCredits11"()
AS
BEGIN
    UPDATE "cjh_mis11"."Chenjh_Students11" s
    SET "cjh_TotalCredits11" = COALESCE((
        SELECT SUM(c."cjh_Credits11")
        FROM "cjh_mis11"."Chenjh_EnrollmentGrades11" eg
        JOIN "cjh_mis11"."Chenjh_Offerings11" o
            ON eg."cjh_OfferingNo11" = o."cjh_OfferingNo11"
        JOIN "cjh_mis11"."Chenjh_Courses11" c
            ON o."cjh_CourseNo11" = c."cjh_CourseNo11"
        WHERE eg."cjh_Sno11" = s."cjh_Sno11"
          AND eg."cjh_Score11" >= 60
    ), 0);
END;
/

CREATE OR REPLACE PROCEDURE "cjh_mis11"."proc_Chenjh_InputScore11"(
    p_sno IN VARCHAR,
    p_offering_no IN VARCHAR,
    p_score IN NUMERIC,
    p_teacher_no IN VARCHAR
)
AS
    v_count INTEGER;
    v_grade VARCHAR(10);
BEGIN
    IF p_score >= 90 THEN
        v_grade := '优';
    ELSIF p_score >= 80 THEN
        v_grade := '良';
    ELSIF p_score >= 70 THEN
        v_grade := '中';
    ELSIF p_score >= 60 THEN
        v_grade := '及格';
    ELSE
        v_grade := '不及格';
    END IF;

    SELECT COUNT(*) INTO v_count
    FROM "cjh_mis11"."Chenjh_EnrollmentGrades11"
    WHERE "cjh_Sno11" = p_sno
      AND "cjh_OfferingNo11" = p_offering_no;

    IF v_count = 0 THEN
        INSERT INTO "cjh_mis11"."Chenjh_EnrollmentGrades11"
        ("cjh_Sno11", "cjh_OfferingNo11", "cjh_EnrollTime11", "cjh_Score11", "cjh_GradeLevel11", "cjh_InputTime11", "cjh_EnteredByTno11")
        VALUES
        (p_sno, p_offering_no, CURRENT_TIMESTAMP, p_score, v_grade, CURRENT_TIMESTAMP, p_teacher_no);
    ELSE
        UPDATE "cjh_mis11"."Chenjh_EnrollmentGrades11"
        SET "cjh_Score11" = p_score,
            "cjh_GradeLevel11" = v_grade,
            "cjh_InputTime11" = CURRENT_TIMESTAMP,
            "cjh_EnteredByTno11" = p_teacher_no
        WHERE "cjh_Sno11" = p_sno
          AND "cjh_OfferingNo11" = p_offering_no;
    END IF;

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
/

SELECT
    n.nspname AS "模式名",
    p.proname AS "存储过程名"
FROM pg_proc p
JOIN pg_namespace n ON p.pronamespace = n.oid
WHERE n.nspname = 'cjh_mis11'
  AND p.proname LIKE 'proc_Chenjh_%'
ORDER BY p.proname;

CALL "cjh_mis11"."proc_Chenjh_RecalcAllCredits11"();

CALL "cjh_mis11"."proc_Chenjh_InputScore11"('S20241102', 'OFF007', 91, 'T001');

SELECT
    s."cjh_Sno11" AS "学号",
    s."cjh_Sname11" AS "姓名",
    s."cjh_TotalCredits11" AS "存储过程更新后的已修学分",
    eg."cjh_OfferingNo11" AS "开课编号",
    eg."cjh_Score11" AS "成绩",
    eg."cjh_GradeLevel11" AS "等级成绩",
    eg."cjh_InputTime11" AS "录入时间"
FROM "cjh_mis11"."Chenjh_Students11" s
JOIN "cjh_mis11"."Chenjh_EnrollmentGrades11" eg
    ON s."cjh_Sno11" = eg."cjh_Sno11"
WHERE s."cjh_Sno11" = 'S20241102'
ORDER BY eg."cjh_OfferingNo11";
