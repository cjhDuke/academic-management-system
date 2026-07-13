-- 最小可演示数据；仅用于新建的空 Schema。
SET search_path TO "cjh_mis11", public;

INSERT INTO "Chenjh_Colleges11" VALUES ('COL001', '计算机学院', '信息楼 A 区');
INSERT INTO "Chenjh_Majors11" VALUES ('MAJ001', '计算机科学与技术', '工学', '完成培养方案规定学分', 'COL001');
INSERT INTO "Chenjh_Classes11" VALUES ('CLS001', '计算机 2025-1 班', 2025, 'MAJ001');
INSERT INTO "Chenjh_Regions11" VALUES ('REG001', '浙江省');

INSERT INTO "Chenjh_Students11"
    ("cjh_Sno11", "cjh_Sname11", "cjh_Sex11", "cjh_Age11", "cjh_Hometown11", "cjh_ClassNo11", "cjh_RegionNo11")
VALUES
    ('S2025001', '演示学生一', '男', 19, '杭州', 'CLS001', 'REG001'),
    ('S2025002', '演示学生二', '女', 19, '宁波', 'CLS001', 'REG001');

INSERT INTO "Chenjh_Teachers11" VALUES ('T001', '演示教师', '女', 35, '副教授', '13800000000');
INSERT INTO "Chenjh_Courses11" VALUES ('C001', '数据库系统', 3.0, 48, '考试');
INSERT INTO "Chenjh_TrainingPlans11" VALUES ('PLAN001', '2025 级计算机培养方案', 2025, 4.0, 'MAJ001');
INSERT INTO "Chenjh_PlanCourses11" VALUES ('PLAN001', 'C001', '必修课', '第 2 学期', TRUE);
INSERT INTO "Chenjh_Terms11" VALUES ('TERM001', '2025-2026', 2);
INSERT INTO "Chenjh_Offerings11"
    ("cjh_OfferingNo11", "cjh_CourseNo11", "cjh_TermNo11", "cjh_OpenType11", "cjh_CapacityLimit11", "cjh_OfferingStatus11")
VALUES ('OFF001', 'C001', 'TERM001', '必修课', 60, '开放选课');
INSERT INTO "Chenjh_ClassOfferings11" VALUES ('CLS001', 'OFF001');
INSERT INTO "Chenjh_TeacherOfferings11" VALUES ('T001', 'OFF001', '主讲', 100);
INSERT INTO "Chenjh_Schedules11" VALUES ('SCH001', 'OFF001', 1, 1, 2, 'A101');
INSERT INTO "Chenjh_EnrollmentGrades11" ("cjh_Sno11", "cjh_OfferingNo11") VALUES ('S2025001', 'OFF001');

