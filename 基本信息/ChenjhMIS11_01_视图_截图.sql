/*
  陈俊涵（Chen Jun Han）11组
  文件 01：创建视图

  截图建议：
  1. 截 CREATE VIEW 执行成功。
  2. 截最后几个 SELECT 查询视图的结果。
*/

DROP VIEW IF EXISTS "cjh_mis11"."Chenjh_V_CourseAverage11" CASCADE;
DROP VIEW IF EXISTS "cjh_mis11"."Chenjh_V_ClassOffering11" CASCADE;
DROP VIEW IF EXISTS "cjh_mis11"."Chenjh_V_TeacherCourse11" CASCADE;
DROP VIEW IF EXISTS "cjh_mis11"."Chenjh_V_GradeDetail11" CASCADE;
DROP VIEW IF EXISTS "cjh_mis11"."Chenjh_V_StudentDetail11" CASCADE;

CREATE OR REPLACE VIEW "cjh_mis11"."Chenjh_V_StudentDetail11" AS
SELECT
    s."cjh_Sno11"             AS "学号",
    s."cjh_Sname11"           AS "学生姓名",
    s."cjh_Sex11"             AS "性别",
    s."cjh_Age11"             AS "年龄",
    s."cjh_Hometown11"        AS "生源所在地",
    s."cjh_TotalCredits11"    AS "已修学分总数",
    cls."cjh_ClassName11"     AS "班级",
    m."cjh_MajorName11"       AS "专业",
    col."cjh_CollegeName11"   AS "学院",
    r."cjh_RegionName11"      AS "地区"
FROM "cjh_mis11"."Chenjh_Students11" s
JOIN "cjh_mis11"."Chenjh_Classes11" cls
    ON s."cjh_ClassNo11" = cls."cjh_ClassNo11"
JOIN "cjh_mis11"."Chenjh_Majors11" m
    ON cls."cjh_MajorNo11" = m."cjh_MajorNo11"
JOIN "cjh_mis11"."Chenjh_Colleges11" col
    ON m."cjh_CollegeNo11" = col."cjh_CollegeNo11"
JOIN "cjh_mis11"."Chenjh_Regions11" r
    ON s."cjh_RegionNo11" = r."cjh_RegionNo11";

CREATE OR REPLACE VIEW "cjh_mis11"."Chenjh_V_GradeDetail11" AS
SELECT
    eg."cjh_Sno11"             AS "学号",
    s."cjh_Sname11"            AS "学生姓名",
    cls."cjh_ClassName11"      AS "班级",
    t."cjh_AcademicYear11"     AS "学年",
    t."cjh_TermOrder11"        AS "学期",
    c."cjh_CourseNo11"         AS "课程编号",
    c."cjh_CourseName11"       AS "课程名称",
    c."cjh_Credits11"          AS "学分",
    eg."cjh_Score11"           AS "成绩",
    eg."cjh_GradeLevel11"      AS "等级成绩",
    teacher."cjh_Tname11"      AS "录入教师",
    eg."cjh_EnrollTime11"      AS "选课时间",
    eg."cjh_InputTime11"       AS "成绩录入时间"
FROM "cjh_mis11"."Chenjh_EnrollmentGrades11" eg
JOIN "cjh_mis11"."Chenjh_Students11" s
    ON eg."cjh_Sno11" = s."cjh_Sno11"
JOIN "cjh_mis11"."Chenjh_Classes11" cls
    ON s."cjh_ClassNo11" = cls."cjh_ClassNo11"
JOIN "cjh_mis11"."Chenjh_Offerings11" o
    ON eg."cjh_OfferingNo11" = o."cjh_OfferingNo11"
JOIN "cjh_mis11"."Chenjh_Courses11" c
    ON o."cjh_CourseNo11" = c."cjh_CourseNo11"
JOIN "cjh_mis11"."Chenjh_Terms11" t
    ON o."cjh_TermNo11" = t."cjh_TermNo11"
LEFT JOIN "cjh_mis11"."Chenjh_Teachers11" teacher
    ON eg."cjh_EnteredByTno11" = teacher."cjh_Tno11";

CREATE OR REPLACE VIEW "cjh_mis11"."Chenjh_V_TeacherCourse11" AS
SELECT
    teacher."cjh_Tno11"          AS "教师编号",
    teacher."cjh_Tname11"        AS "教师姓名",
    teacher."cjh_Title11"        AS "职称",
    c."cjh_CourseName11"         AS "课程名称",
    term."cjh_AcademicYear11"    AS "学年",
    term."cjh_TermOrder11"       AS "学期",
    o."cjh_OfferingNo11"         AS "开课编号",
    toff."cjh_TeacherRole11"     AS "教师角色",
    toff."cjh_WorkloadRatio11"   AS "工作量比例"
FROM "cjh_mis11"."Chenjh_TeacherOfferings11" toff
JOIN "cjh_mis11"."Chenjh_Teachers11" teacher
    ON toff."cjh_Tno11" = teacher."cjh_Tno11"
JOIN "cjh_mis11"."Chenjh_Offerings11" o
    ON toff."cjh_OfferingNo11" = o."cjh_OfferingNo11"
JOIN "cjh_mis11"."Chenjh_Courses11" c
    ON o."cjh_CourseNo11" = c."cjh_CourseNo11"
JOIN "cjh_mis11"."Chenjh_Terms11" term
    ON o."cjh_TermNo11" = term."cjh_TermNo11";

CREATE OR REPLACE VIEW "cjh_mis11"."Chenjh_V_ClassOffering11" AS
SELECT
    cls."cjh_ClassNo11"       AS "班级编号",
    cls."cjh_ClassName11"     AS "班级名称",
    c."cjh_CourseName11"      AS "课程名称",
    term."cjh_AcademicYear11" AS "学年",
    term."cjh_TermOrder11"    AS "学期",
    o."cjh_OpenType11"        AS "开课类型",
    o."cjh_OfferingStatus11"  AS "开课状态",
    o."cjh_CapacityLimit11"   AS "容量上限"
FROM "cjh_mis11"."Chenjh_ClassOfferings11" co
JOIN "cjh_mis11"."Chenjh_Classes11" cls
    ON co."cjh_ClassNo11" = cls."cjh_ClassNo11"
JOIN "cjh_mis11"."Chenjh_Offerings11" o
    ON co."cjh_OfferingNo11" = o."cjh_OfferingNo11"
JOIN "cjh_mis11"."Chenjh_Courses11" c
    ON o."cjh_CourseNo11" = c."cjh_CourseNo11"
JOIN "cjh_mis11"."Chenjh_Terms11" term
    ON o."cjh_TermNo11" = term."cjh_TermNo11";

CREATE OR REPLACE VIEW "cjh_mis11"."Chenjh_V_CourseAverage11" AS
SELECT
    c."cjh_CourseNo11"       AS "课程编号",
    c."cjh_CourseName11"     AS "课程名称",
    term."cjh_AcademicYear11" AS "学年",
    term."cjh_TermOrder11"   AS "学期",
    COUNT(eg."cjh_Sno11")    AS "选课人数",
    ROUND(AVG(eg."cjh_Score11"), 2) AS "平均成绩",
    MAX(eg."cjh_Score11")    AS "最高分",
    MIN(eg."cjh_Score11")    AS "最低分"
FROM "cjh_mis11"."Chenjh_EnrollmentGrades11" eg
JOIN "cjh_mis11"."Chenjh_Offerings11" o
    ON eg."cjh_OfferingNo11" = o."cjh_OfferingNo11"
JOIN "cjh_mis11"."Chenjh_Courses11" c
    ON o."cjh_CourseNo11" = c."cjh_CourseNo11"
JOIN "cjh_mis11"."Chenjh_Terms11" term
    ON o."cjh_TermNo11" = term."cjh_TermNo11"
WHERE eg."cjh_Score11" IS NOT NULL
GROUP BY c."cjh_CourseNo11", c."cjh_CourseName11", term."cjh_AcademicYear11", term."cjh_TermOrder11";

SELECT * FROM "cjh_mis11"."Chenjh_V_StudentDetail11" LIMIT 10;
SELECT * FROM "cjh_mis11"."Chenjh_V_GradeDetail11" LIMIT 10;
SELECT * FROM "cjh_mis11"."Chenjh_V_TeacherCourse11" LIMIT 10;
SELECT * FROM "cjh_mis11"."Chenjh_V_ClassOffering11" LIMIT 10;
SELECT * FROM "cjh_mis11"."Chenjh_V_CourseAverage11";
