-- 只读验收脚本。
SET search_path TO "cjh_mis11", public;

SELECT 'tables' AS item, COUNT(*) AS actual
FROM pg_catalog.pg_tables WHERE schemaname = 'cjh_mis11';

SELECT 'views' AS item, COUNT(*) AS actual
FROM pg_catalog.pg_views WHERE schemaname = 'cjh_mis11';

SELECT t.tgname AS active_grade_trigger
FROM pg_catalog.pg_trigger t
JOIN pg_catalog.pg_class c ON c.oid = t.tgrelid
JOIN pg_catalog.pg_namespace n ON n.oid = c.relnamespace
WHERE n.nspname = 'cjh_mis11' AND c.relname = 'Chenjh_EnrollmentGrades11'
  AND NOT t.tgisinternal
ORDER BY t.tgname;

SELECT routine_name
FROM information_schema.routines
WHERE routine_schema = 'cjh_mis11'
  AND routine_name IN (
      'proc_Chenjh_StudentEnroll11', 'proc_Chenjh_StudentDrop11',
      'proc_Chenjh_UpdateStudentContact11', 'proc_Chenjh_SubmitGrades11',
      'proc_Chenjh_ReopenGrades11', 'proc_Chenjh_Innov_RecordGrade11')
ORDER BY routine_name;

SELECT column_name, data_type
FROM information_schema.columns
WHERE table_schema = 'cjh_mis11'
  AND ((table_name = 'Chenjh_Students11' AND column_name IN ('cjh_Phone11', 'cjh_Address11'))
    OR (table_name = 'Chenjh_Offerings11' AND column_name LIKE 'cjh_Grade%11'))
ORDER BY table_name, ordinal_position;

SELECT s."cjh_Sno11", s."cjh_TotalCredits11" AS stored_credits,
       COALESCE(SUM(CASE WHEN eg."cjh_Score11" >= 60 THEN c."cjh_Credits11" ELSE 0 END), 0) AS calculated_credits
FROM "Chenjh_Students11" s
LEFT JOIN "Chenjh_EnrollmentGrades11" eg ON eg."cjh_Sno11" = s."cjh_Sno11"
LEFT JOIN "Chenjh_Offerings11" o ON o."cjh_OfferingNo11" = eg."cjh_OfferingNo11"
LEFT JOIN "Chenjh_Courses11" c ON c."cjh_CourseNo11" = o."cjh_CourseNo11"
GROUP BY s."cjh_Sno11", s."cjh_TotalCredits11"
HAVING s."cjh_TotalCredits11" <> COALESCE(SUM(CASE WHEN eg."cjh_Score11" >= 60 THEN c."cjh_Credits11" ELSE 0 END), 0);

