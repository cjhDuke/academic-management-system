-- ChenjhMIS11 功能补齐迁移。
-- 运行前必须先备份 cjh_mis11；本脚本整体在一个事务中执行。

BEGIN;
--@@
ALTER TABLE "cjh_mis11"."Chenjh_Students11"
    ADD COLUMN "cjh_Phone11" VARCHAR(30);
--@@
ALTER TABLE "cjh_mis11"."Chenjh_Students11"
    ADD COLUMN "cjh_Address11" VARCHAR(200);
--@@
ALTER TABLE "cjh_mis11"."Chenjh_Offerings11"
    ADD COLUMN "cjh_GradeStatus11" VARCHAR(20) NOT NULL DEFAULT '草稿';
--@@
ALTER TABLE "cjh_mis11"."Chenjh_Offerings11"
    ADD COLUMN "cjh_GradeSubmittedAt11" TIMESTAMP;
--@@
ALTER TABLE "cjh_mis11"."Chenjh_Offerings11"
    ADD COLUMN "cjh_GradeSubmittedByTno11" VARCHAR(20);
--@@
ALTER TABLE "cjh_mis11"."Chenjh_Offerings11"
    ADD CONSTRAINT "ck_Chenjh_Offerings_GradeStatus11"
    CHECK ("cjh_GradeStatus11" IN ('草稿', '已提交'));
--@@
ALTER TABLE "cjh_mis11"."Chenjh_Offerings11"
    ADD CONSTRAINT "fk_Chenjh_Offerings_GradeSubmitter11"
    FOREIGN KEY ("cjh_GradeSubmittedByTno11")
    REFERENCES "cjh_mis11"."Chenjh_Teachers11" ("cjh_Tno11");
--@@
UPDATE "cjh_mis11"."Chenjh_Offerings11" o
SET "cjh_GradeStatus11" = '已提交',
    "cjh_GradeSubmittedAt11" = (
        SELECT MAX(eg."cjh_InputTime11")
        FROM "cjh_mis11"."Chenjh_EnrollmentGrades11" eg
        WHERE eg."cjh_OfferingNo11" = o."cjh_OfferingNo11"
    )
WHERE o."cjh_OfferingStatus11" = '已结束'
  AND EXISTS (
      SELECT 1 FROM "cjh_mis11"."Chenjh_EnrollmentGrades11" eg
      WHERE eg."cjh_OfferingNo11" = o."cjh_OfferingNo11"
  )
  AND NOT EXISTS (
      SELECT 1 FROM "cjh_mis11"."Chenjh_EnrollmentGrades11" eg
      WHERE eg."cjh_OfferingNo11" = o."cjh_OfferingNo11"
        AND eg."cjh_Score11" IS NULL
  );
--@@
CREATE OR REPLACE PROCEDURE "cjh_mis11"."proc_Chenjh_StudentEnroll11"(
    p_sno IN VARCHAR,
    p_offering_no IN VARCHAR
)
AS DECLARE
    v_open_type VARCHAR(40);
    v_status VARCHAR(40);
    v_term_no VARCHAR(20);
    v_capacity INTEGER;
    v_enrolled INTEGER;
    v_exists INTEGER;
    v_allowed INTEGER;
    v_conflicts INTEGER;
BEGIN
    SELECT "cjh_OpenType11", "cjh_OfferingStatus11", "cjh_TermNo11", "cjh_CapacityLimit11"
    INTO v_open_type, v_status, v_term_no, v_capacity
    FROM "cjh_mis11"."Chenjh_Offerings11"
    WHERE "cjh_OfferingNo11" = p_offering_no
    FOR UPDATE;

    IF v_status IS NULL THEN
        RAISE EXCEPTION '开课记录 % 不存在', p_offering_no;
    END IF;
    IF v_status <> '开放选课' THEN
        RAISE EXCEPTION '课程当前不是开放选课状态';
    END IF;

    SELECT COUNT(*) INTO v_exists
    FROM "cjh_mis11"."Chenjh_EnrollmentGrades11"
    WHERE "cjh_Sno11" = p_sno AND "cjh_OfferingNo11" = p_offering_no;
    IF v_exists > 0 THEN
        RAISE EXCEPTION '不能重复选修同一开课记录';
    END IF;

    IF v_open_type = '必修课' THEN
        SELECT COUNT(*) INTO v_allowed
        FROM "cjh_mis11"."Chenjh_Students11" s
        JOIN "cjh_mis11"."Chenjh_ClassOfferings11" co
          ON co."cjh_ClassNo11" = s."cjh_ClassNo11"
        WHERE s."cjh_Sno11" = p_sno
          AND co."cjh_OfferingNo11" = p_offering_no;
        IF v_allowed = 0 THEN
            RAISE EXCEPTION '该必修课未向学生所在班级开放';
        END IF;
    END IF;

    SELECT COUNT(*) INTO v_enrolled
    FROM "cjh_mis11"."Chenjh_EnrollmentGrades11"
    WHERE "cjh_OfferingNo11" = p_offering_no;
    IF v_enrolled >= v_capacity THEN
        RAISE EXCEPTION '课程容量已满';
    END IF;

    SELECT COUNT(*) INTO v_conflicts
    FROM "cjh_mis11"."Chenjh_Schedules11" candidate
    JOIN "cjh_mis11"."Chenjh_Schedules11" selected
      ON selected."cjh_Weekday11" = candidate."cjh_Weekday11"
     AND selected."cjh_StartPeriod11" <= candidate."cjh_EndPeriod11"
     AND candidate."cjh_StartPeriod11" <= selected."cjh_EndPeriod11"
    JOIN "cjh_mis11"."Chenjh_EnrollmentGrades11" eg
      ON eg."cjh_OfferingNo11" = selected."cjh_OfferingNo11"
    JOIN "cjh_mis11"."Chenjh_Offerings11" selected_offering
      ON selected_offering."cjh_OfferingNo11" = selected."cjh_OfferingNo11"
    WHERE candidate."cjh_OfferingNo11" = p_offering_no
      AND eg."cjh_Sno11" = p_sno
      AND selected_offering."cjh_TermNo11" = v_term_no;
    IF v_conflicts > 0 THEN
        RAISE EXCEPTION '该课程与当前学期已选课程时间冲突';
    END IF;

    INSERT INTO "cjh_mis11"."Chenjh_EnrollmentGrades11"
        ("cjh_Sno11", "cjh_OfferingNo11", "cjh_EnrollTime11")
    VALUES (p_sno, p_offering_no, CURRENT_TIMESTAMP);
END;
--@@
CREATE OR REPLACE PROCEDURE "cjh_mis11"."proc_Chenjh_StudentDrop11"(
    p_sno IN VARCHAR,
    p_offering_no IN VARCHAR
)
AS DECLARE
    v_status VARCHAR(40);
    v_score NUMERIC;
    v_exists INTEGER;
BEGIN
    SELECT COUNT(*), MAX(eg."cjh_Score11"), MAX(o."cjh_OfferingStatus11")
    INTO v_exists, v_score, v_status
    FROM "cjh_mis11"."Chenjh_EnrollmentGrades11" eg
    JOIN "cjh_mis11"."Chenjh_Offerings11" o
      ON o."cjh_OfferingNo11" = eg."cjh_OfferingNo11"
    WHERE eg."cjh_Sno11" = p_sno AND eg."cjh_OfferingNo11" = p_offering_no;
    IF v_exists = 0 THEN
        RAISE EXCEPTION '没有找到待退选记录';
    END IF;
    IF v_status <> '开放选课' THEN
        RAISE EXCEPTION '课程已停止选课，不能退选';
    END IF;
    IF v_score IS NOT NULL THEN
        RAISE EXCEPTION '课程已经录入成绩，不能退选';
    END IF;
    DELETE FROM "cjh_mis11"."Chenjh_EnrollmentGrades11"
    WHERE "cjh_Sno11" = p_sno AND "cjh_OfferingNo11" = p_offering_no;
END;
--@@
CREATE OR REPLACE PROCEDURE "cjh_mis11"."proc_Chenjh_UpdateStudentContact11"(
    p_sno IN VARCHAR,
    p_phone IN VARCHAR,
    p_address IN VARCHAR
)
AS DECLARE
    v_exists INTEGER;
BEGIN
    IF p_phone IS NOT NULL AND LENGTH(TRIM(p_phone)) > 0
       AND (LENGTH(TRIM(p_phone)) > 30 OR TRIM(p_phone) !~ '^[0-9+ -]+$') THEN
        RAISE EXCEPTION '联系电话只能包含数字、空格、加号和连字符，且不能超过 30 个字符';
    END IF;
    IF p_address IS NOT NULL AND LENGTH(p_address) > 200 THEN
        RAISE EXCEPTION '联系地址不能超过 200 个字符';
    END IF;
    SELECT COUNT(*) INTO v_exists FROM "cjh_mis11"."Chenjh_Students11" WHERE "cjh_Sno11" = p_sno;
    IF v_exists = 0 THEN
        RAISE EXCEPTION '学生 % 不存在', p_sno;
    END IF;
    UPDATE "cjh_mis11"."Chenjh_Students11"
    SET "cjh_Phone11" = NULLIF(TRIM(p_phone), ''),
        "cjh_Address11" = NULLIF(TRIM(p_address), '')
    WHERE "cjh_Sno11" = p_sno;
END;
--@@
CREATE OR REPLACE PROCEDURE "cjh_mis11"."proc_Chenjh_SubmitGrades11"(
    p_teacher_no IN VARCHAR,
    p_offering_no IN VARCHAR
)
AS DECLARE
    v_allowed INTEGER;
    v_total INTEGER;
    v_missing INTEGER;
    v_grade_status VARCHAR(20);
BEGIN
    SELECT COUNT(*) INTO v_allowed
    FROM "cjh_mis11"."Chenjh_TeacherOfferings11"
    WHERE "cjh_Tno11" = p_teacher_no AND "cjh_OfferingNo11" = p_offering_no;
    IF v_allowed = 0 THEN
        RAISE EXCEPTION '教师不是该课程的任课教师';
    END IF;

    SELECT "cjh_GradeStatus11" INTO v_grade_status
    FROM "cjh_mis11"."Chenjh_Offerings11"
    WHERE "cjh_OfferingNo11" = p_offering_no FOR UPDATE;
    IF v_grade_status = '已提交' THEN
        RAISE EXCEPTION '课程成绩已经提交';
    END IF;

    SELECT COUNT(*), SUM(CASE WHEN "cjh_Score11" IS NULL THEN 1 ELSE 0 END)
    INTO v_total, v_missing
    FROM "cjh_mis11"."Chenjh_EnrollmentGrades11"
    WHERE "cjh_OfferingNo11" = p_offering_no;
    IF v_total = 0 THEN
        RAISE EXCEPTION '课程没有选课学生，不能提交成绩';
    END IF;
    IF v_missing > 0 THEN
        RAISE EXCEPTION '仍有 % 名学生未录入成绩', v_missing;
    END IF;

    UPDATE "cjh_mis11"."Chenjh_Offerings11"
    SET "cjh_GradeStatus11" = '已提交',
        "cjh_GradeSubmittedAt11" = CURRENT_TIMESTAMP,
        "cjh_GradeSubmittedByTno11" = p_teacher_no
    WHERE "cjh_OfferingNo11" = p_offering_no;
END;
--@@
CREATE OR REPLACE PROCEDURE "cjh_mis11"."proc_Chenjh_ReopenGrades11"(
    p_admin_username IN VARCHAR,
    p_offering_no IN VARCHAR
)
AS DECLARE
    v_admin INTEGER;
    v_exists INTEGER;
BEGIN
    SELECT COUNT(*) INTO v_admin
    FROM "cjh_mis11"."Chenjh_UserAccounts11"
    WHERE "cjh_Username11" = p_admin_username
      AND "cjh_Role11" = 'ADMIN' AND "cjh_IsEnabled11" = TRUE;
    IF v_admin = 0 THEN
        RAISE EXCEPTION '只有启用状态的管理员账号可以退回成绩';
    END IF;
    SELECT COUNT(*) INTO v_exists FROM "cjh_mis11"."Chenjh_Offerings11"
    WHERE "cjh_OfferingNo11" = p_offering_no;
    IF v_exists = 0 THEN
        RAISE EXCEPTION '开课记录不存在';
    END IF;
    UPDATE "cjh_mis11"."Chenjh_Offerings11"
    SET "cjh_GradeStatus11" = '草稿',
        "cjh_GradeSubmittedAt11" = NULL,
        "cjh_GradeSubmittedByTno11" = NULL
    WHERE "cjh_OfferingNo11" = p_offering_no;
END;
--@@
CREATE OR REPLACE PROCEDURE "cjh_mis11"."proc_Chenjh_Innov_RecordGrade11"(
    p_sno IN VARCHAR,
    p_offering_no IN VARCHAR,
    p_score IN NUMERIC,
    p_teacher_no IN VARCHAR
)
AS DECLARE
    v_allowed INTEGER;
    v_exists INTEGER;
    v_grade_status VARCHAR(20);
BEGIN
    IF p_score < 0 OR p_score > 100 THEN
        RAISE EXCEPTION '成绩必须在 0 到 100 之间';
    END IF;
    SELECT COUNT(*) INTO v_allowed
    FROM "cjh_mis11"."Chenjh_TeacherOfferings11"
    WHERE "cjh_Tno11" = p_teacher_no AND "cjh_OfferingNo11" = p_offering_no;
    IF v_allowed = 0 THEN
        RAISE EXCEPTION '教师 % 不是开课记录 % 的任课教师', p_teacher_no, p_offering_no;
    END IF;
    SELECT "cjh_GradeStatus11" INTO v_grade_status
    FROM "cjh_mis11"."Chenjh_Offerings11"
    WHERE "cjh_OfferingNo11" = p_offering_no;
    IF v_grade_status = '已提交' THEN
        RAISE EXCEPTION '课程成绩已经提交，管理员退回前不能修改';
    END IF;
    SELECT COUNT(*) INTO v_exists
    FROM "cjh_mis11"."Chenjh_EnrollmentGrades11"
    WHERE "cjh_Sno11" = p_sno AND "cjh_OfferingNo11" = p_offering_no;
    IF v_exists = 0 THEN
        RAISE EXCEPTION '学生尚未选修该课程，不能录入成绩';
    END IF;
    UPDATE "cjh_mis11"."Chenjh_EnrollmentGrades11"
    SET "cjh_Score11" = p_score,
        "cjh_InputTime11" = NULL,
        "cjh_EnteredByTno11" = p_teacher_no
    WHERE "cjh_Sno11" = p_sno AND "cjh_OfferingNo11" = p_offering_no;
END;
--@@
DROP TRIGGER IF EXISTS "trg_Chenjh_EG_SetGrade11" ON "cjh_mis11"."Chenjh_EnrollmentGrades11";
--@@
DROP TRIGGER IF EXISTS "trg_Chenjh_EG_UpdateCredits11" ON "cjh_mis11"."Chenjh_EnrollmentGrades11";
--@@
CALL "cjh_mis11"."proc_Chenjh_RecalcAllCredits11"();
--@@
COMMIT;
