/*
  陈俊涵（Chen Jun Han）11组
  文件 06：查询与统计

  截图建议：
  每个查询都可以单独截图，用于报告中“查询统计功能实现”部分。
*/

/* 1. 学生成绩查询 */
SELECT
    eg."cjh_Sno11" AS "学号",
    s."cjh_Sname11" AS "姓名",
    c."cjh_CourseName11" AS "课程名称",
    term."cjh_AcademicYear11" AS "学年",
    term."cjh_TermOrder11" AS "学期",
    eg."cjh_Score11" AS "成绩",
    eg."cjh_GradeLevel11" AS "等级成绩"
FROM "cjh_mis11"."Chenjh_EnrollmentGrades11" eg
JOIN "cjh_mis11"."Chenjh_Students11" s
    ON eg."cjh_Sno11" = s."cjh_Sno11"
JOIN "cjh_mis11"."Chenjh_Offerings11" o
    ON eg."cjh_OfferingNo11" = o."cjh_OfferingNo11"
JOIN "cjh_mis11"."Chenjh_Courses11" c
    ON o."cjh_CourseNo11" = c."cjh_CourseNo11"
JOIN "cjh_mis11"."Chenjh_Terms11" term
    ON o."cjh_TermNo11" = term."cjh_TermNo11"
WHERE eg."cjh_Sno11" = 'S20241101'
ORDER BY term."cjh_AcademicYear11", term."cjh_TermOrder11", c."cjh_CourseNo11";

/* 2. 学生成绩按学年统计 */
SELECT
    s."cjh_Sno11" AS "学号",
    s."cjh_Sname11" AS "姓名",
    term."cjh_AcademicYear11" AS "学年",
    ROUND(AVG(eg."cjh_Score11"), 2) AS "学年平均成绩",
    COUNT(eg."cjh_Score11") AS "已出成绩课程数"
FROM "cjh_mis11"."Chenjh_EnrollmentGrades11" eg
JOIN "cjh_mis11"."Chenjh_Students11" s
    ON eg."cjh_Sno11" = s."cjh_Sno11"
JOIN "cjh_mis11"."Chenjh_Offerings11" o
    ON eg."cjh_OfferingNo11" = o."cjh_OfferingNo11"
JOIN "cjh_mis11"."Chenjh_Terms11" term
    ON o."cjh_TermNo11" = term."cjh_TermNo11"
WHERE eg."cjh_Score11" IS NOT NULL
GROUP BY s."cjh_Sno11", s."cjh_Sname11", term."cjh_AcademicYear11"
ORDER BY term."cjh_AcademicYear11", s."cjh_Sno11";

/* 3. 学生成绩名次排定：按学生平均分排名 */
SELECT
    s."cjh_Sno11" AS "学号",
    s."cjh_Sname11" AS "姓名",
    cls."cjh_ClassName11" AS "班级",
    ROUND(AVG(eg."cjh_Score11"), 2) AS "平均成绩",
    RANK() OVER (ORDER BY AVG(eg."cjh_Score11") DESC) AS "名次"
FROM "cjh_mis11"."Chenjh_EnrollmentGrades11" eg
JOIN "cjh_mis11"."Chenjh_Students11" s
    ON eg."cjh_Sno11" = s."cjh_Sno11"
JOIN "cjh_mis11"."Chenjh_Classes11" cls
    ON s."cjh_ClassNo11" = cls."cjh_ClassNo11"
WHERE eg."cjh_Score11" IS NOT NULL
GROUP BY s."cjh_Sno11", s."cjh_Sname11", cls."cjh_ClassName11"
ORDER BY "名次", s."cjh_Sno11";

/* 4. 每门课程平均成绩统计 */
SELECT
    c."cjh_CourseName11" AS "课程名称",
    COUNT(eg."cjh_Sno11") AS "参考人数",
    ROUND(AVG(eg."cjh_Score11"), 2) AS "平均成绩",
    MAX(eg."cjh_Score11") AS "最高分",
    MIN(eg."cjh_Score11") AS "最低分"
FROM "cjh_mis11"."Chenjh_EnrollmentGrades11" eg
JOIN "cjh_mis11"."Chenjh_Offerings11" o
    ON eg."cjh_OfferingNo11" = o."cjh_OfferingNo11"
JOIN "cjh_mis11"."Chenjh_Courses11" c
    ON o."cjh_CourseNo11" = c."cjh_CourseNo11"
WHERE eg."cjh_Score11" IS NOT NULL
GROUP BY c."cjh_CourseName11"
ORDER BY c."cjh_CourseName11";

/* 5. 学生所学课程及学分统计 */
SELECT
    s."cjh_Sno11" AS "学号",
    s."cjh_Sname11" AS "姓名",
    c."cjh_CourseName11" AS "课程名称",
    c."cjh_Credits11" AS "课程学分",
    eg."cjh_Score11" AS "成绩",
    CASE WHEN eg."cjh_Score11" >= 60 THEN c."cjh_Credits11" ELSE 0 END AS "获得学分"
FROM "cjh_mis11"."Chenjh_EnrollmentGrades11" eg
JOIN "cjh_mis11"."Chenjh_Students11" s
    ON eg."cjh_Sno11" = s."cjh_Sno11"
JOIN "cjh_mis11"."Chenjh_Offerings11" o
    ON eg."cjh_OfferingNo11" = o."cjh_OfferingNo11"
JOIN "cjh_mis11"."Chenjh_Courses11" c
    ON o."cjh_CourseNo11" = c."cjh_CourseNo11"
WHERE s."cjh_Sno11" = 'S20241101'
ORDER BY c."cjh_CourseNo11";

/* 6. 教师任课查询 */
SELECT
    teacher."cjh_Tno11" AS "教师编号",
    teacher."cjh_Tname11" AS "教师姓名",
    c."cjh_CourseName11" AS "课程名称",
    term."cjh_AcademicYear11" AS "学年",
    term."cjh_TermOrder11" AS "学期",
    toff."cjh_TeacherRole11" AS "教师角色"
FROM "cjh_mis11"."Chenjh_TeacherOfferings11" toff
JOIN "cjh_mis11"."Chenjh_Teachers11" teacher
    ON toff."cjh_Tno11" = teacher."cjh_Tno11"
JOIN "cjh_mis11"."Chenjh_Offerings11" o
    ON toff."cjh_OfferingNo11" = o."cjh_OfferingNo11"
JOIN "cjh_mis11"."Chenjh_Courses11" c
    ON o."cjh_CourseNo11" = c."cjh_CourseNo11"
JOIN "cjh_mis11"."Chenjh_Terms11" term
    ON o."cjh_TermNo11" = term."cjh_TermNo11"
ORDER BY teacher."cjh_Tno11", term."cjh_AcademicYear11", term."cjh_TermOrder11";

/* 7. 班级课程开设查询 */
SELECT
    cls."cjh_ClassName11" AS "班级",
    c."cjh_CourseName11" AS "课程名称",
    term."cjh_AcademicYear11" AS "学年",
    term."cjh_TermOrder11" AS "学期",
    o."cjh_OpenType11" AS "开课类型",
    o."cjh_OfferingStatus11" AS "开课状态"
FROM "cjh_mis11"."Chenjh_ClassOfferings11" co
JOIN "cjh_mis11"."Chenjh_Classes11" cls
    ON co."cjh_ClassNo11" = cls."cjh_ClassNo11"
JOIN "cjh_mis11"."Chenjh_Offerings11" o
    ON co."cjh_OfferingNo11" = o."cjh_OfferingNo11"
JOIN "cjh_mis11"."Chenjh_Courses11" c
    ON o."cjh_CourseNo11" = c."cjh_CourseNo11"
JOIN "cjh_mis11"."Chenjh_Terms11" term
    ON o."cjh_TermNo11" = term."cjh_TermNo11"
WHERE cls."cjh_ClassNo11" = 'CLS01'
ORDER BY term."cjh_AcademicYear11", term."cjh_TermOrder11", c."cjh_CourseNo11";

/* 8. 地区学生人数统计 */
SELECT
    r."cjh_RegionName11" AS "地区",
    COUNT(s."cjh_Sno11") AS "学生人数"
FROM "cjh_mis11"."Chenjh_Regions11" r
LEFT JOIN "cjh_mis11"."Chenjh_Students11" s
    ON r."cjh_RegionNo11" = s."cjh_RegionNo11"
GROUP BY r."cjh_RegionName11"
ORDER BY "学生人数" DESC, r."cjh_RegionName11";
