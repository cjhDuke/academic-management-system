/*
  陈俊涵（Chen Jun Han）11组
  高校教务管理系统：建库与建表 SQL
  DBMS：openGauss / GaussDB，建议用 gsql 执行

  个性化命名：
  - 数据库名：ChenjhMIS11
  - 基本表名：Chenjh_英文表名11
  - 属性名：cjh_英文属性名11

  执行方式示例：
  gsql -d postgres -U 用户名 -f ChenjhMIS11_建库建表.sql
*/

CREATE DATABASE "ChenjhMIS11";

\connect "ChenjhMIS11";

SET search_path TO public;

DROP TABLE IF EXISTS "Chenjh_EnrollmentGrades11" CASCADE;
DROP TABLE IF EXISTS "Chenjh_Schedules11" CASCADE;
DROP TABLE IF EXISTS "Chenjh_TeacherOfferings11" CASCADE;
DROP TABLE IF EXISTS "Chenjh_ClassOfferings11" CASCADE;
DROP TABLE IF EXISTS "Chenjh_Offerings11" CASCADE;
DROP TABLE IF EXISTS "Chenjh_Terms11" CASCADE;
DROP TABLE IF EXISTS "Chenjh_PlanCourses11" CASCADE;
DROP TABLE IF EXISTS "Chenjh_TrainingPlans11" CASCADE;
DROP TABLE IF EXISTS "Chenjh_Courses11" CASCADE;
DROP TABLE IF EXISTS "Chenjh_Teachers11" CASCADE;
DROP TABLE IF EXISTS "Chenjh_Students11" CASCADE;
DROP TABLE IF EXISTS "Chenjh_Regions11" CASCADE;
DROP TABLE IF EXISTS "Chenjh_Classes11" CASCADE;
DROP TABLE IF EXISTS "Chenjh_Majors11" CASCADE;
DROP TABLE IF EXISTS "Chenjh_Colleges11" CASCADE;

/* 1. 学院 */
CREATE TABLE "Chenjh_Colleges11" (
    "cjh_CollegeNo11"       VARCHAR(20)  NOT NULL,
    "cjh_CollegeName11"     VARCHAR(80)  NOT NULL,
    "cjh_OfficeLocation11"  VARCHAR(100),
    CONSTRAINT "pk_Chenjh_Colleges11" PRIMARY KEY ("cjh_CollegeNo11"),
    CONSTRAINT "uk_Chenjh_Colleges_Name11" UNIQUE ("cjh_CollegeName11")
);

COMMENT ON TABLE "Chenjh_Colleges11" IS '学院信息表';

/* 2. 专业：学院 1 - n 专业 */
CREATE TABLE "Chenjh_Majors11" (
    "cjh_MajorNo11"         VARCHAR(20)  NOT NULL,
    "cjh_MajorName11"       VARCHAR(80)  NOT NULL,
    "cjh_MajorType11"       VARCHAR(40),
    "cjh_GraduationReq11"   VARCHAR(300),
    "cjh_CollegeNo11"       VARCHAR(20)  NOT NULL,
    CONSTRAINT "pk_Chenjh_Majors11" PRIMARY KEY ("cjh_MajorNo11"),
    CONSTRAINT "uk_Chenjh_Majors_Name11" UNIQUE ("cjh_CollegeNo11", "cjh_MajorName11"),
    CONSTRAINT "fk_Chenjh_Majors_Colleges11"
        FOREIGN KEY ("cjh_CollegeNo11")
        REFERENCES "Chenjh_Colleges11" ("cjh_CollegeNo11")
);

COMMENT ON TABLE "Chenjh_Majors11" IS '专业信息表';

/* 3. 班级：专业 1 - n 班级 */
CREATE TABLE "Chenjh_Classes11" (
    "cjh_ClassNo11"         VARCHAR(20)  NOT NULL,
    "cjh_ClassName11"       VARCHAR(80)  NOT NULL,
    "cjh_Grade11"           INTEGER      NOT NULL,
    "cjh_MajorNo11"         VARCHAR(20)  NOT NULL,
    CONSTRAINT "pk_Chenjh_Classes11" PRIMARY KEY ("cjh_ClassNo11"),
    CONSTRAINT "uk_Chenjh_Classes_Name11" UNIQUE ("cjh_ClassName11"),
    CONSTRAINT "ck_Chenjh_Classes_Grade11" CHECK ("cjh_Grade11" BETWEEN 2000 AND 2100),
    CONSTRAINT "fk_Chenjh_Classes_Majors11"
        FOREIGN KEY ("cjh_MajorNo11")
        REFERENCES "Chenjh_Majors11" ("cjh_MajorNo11")
);

COMMENT ON TABLE "Chenjh_Classes11" IS '班级信息表';

/* 4. 地区：地区 1 - n 学生 */
CREATE TABLE "Chenjh_Regions11" (
    "cjh_RegionNo11"        VARCHAR(20)  NOT NULL,
    "cjh_RegionName11"      VARCHAR(80)  NOT NULL,
    CONSTRAINT "pk_Chenjh_Regions11" PRIMARY KEY ("cjh_RegionNo11"),
    CONSTRAINT "uk_Chenjh_Regions_Name11" UNIQUE ("cjh_RegionName11")
);

COMMENT ON TABLE "Chenjh_Regions11" IS '地区信息表';

/* 5. 学生：班级 1 - n 学生，地区 1 - n 学生 */
CREATE TABLE "Chenjh_Students11" (
    "cjh_Sno11"             VARCHAR(20)  NOT NULL,
    "cjh_Sname11"           VARCHAR(60)  NOT NULL,
    "cjh_Sex11"             VARCHAR(10)  NOT NULL,
    "cjh_Age11"             INTEGER,
    "cjh_Hometown11"        VARCHAR(100),
    "cjh_TotalCredits11"    NUMERIC(5,1) NOT NULL DEFAULT 0,
    "cjh_ClassNo11"         VARCHAR(20)  NOT NULL,
    "cjh_RegionNo11"        VARCHAR(20)  NOT NULL,
    CONSTRAINT "pk_Chenjh_Students11" PRIMARY KEY ("cjh_Sno11"),
    CONSTRAINT "ck_Chenjh_Students_Sex11" CHECK ("cjh_Sex11" IN ('男', '女')),
    CONSTRAINT "ck_Chenjh_Students_Age11" CHECK ("cjh_Age11" IS NULL OR "cjh_Age11" BETWEEN 0 AND 100),
    CONSTRAINT "ck_Chenjh_Students_Credits11" CHECK ("cjh_TotalCredits11" >= 0),
    CONSTRAINT "fk_Chenjh_Students_Classes11"
        FOREIGN KEY ("cjh_ClassNo11")
        REFERENCES "Chenjh_Classes11" ("cjh_ClassNo11"),
    CONSTRAINT "fk_Chenjh_Students_Regions11"
        FOREIGN KEY ("cjh_RegionNo11")
        REFERENCES "Chenjh_Regions11" ("cjh_RegionNo11")
);

COMMENT ON TABLE "Chenjh_Students11" IS '学生信息表';

/* 6. 教师 */
CREATE TABLE "Chenjh_Teachers11" (
    "cjh_Tno11"             VARCHAR(20)  NOT NULL,
    "cjh_Tname11"           VARCHAR(60)  NOT NULL,
    "cjh_Sex11"             VARCHAR(10)  NOT NULL,
    "cjh_Age11"             INTEGER,
    "cjh_Title11"           VARCHAR(40),
    "cjh_Phone11"           VARCHAR(30),
    CONSTRAINT "pk_Chenjh_Teachers11" PRIMARY KEY ("cjh_Tno11"),
    CONSTRAINT "ck_Chenjh_Teachers_Sex11" CHECK ("cjh_Sex11" IN ('男', '女')),
    CONSTRAINT "ck_Chenjh_Teachers_Age11" CHECK ("cjh_Age11" IS NULL OR "cjh_Age11" BETWEEN 18 AND 100)
);

COMMENT ON TABLE "Chenjh_Teachers11" IS '教师信息表';

/* 7. 课程 */
CREATE TABLE "Chenjh_Courses11" (
    "cjh_CourseNo11"        VARCHAR(20)  NOT NULL,
    "cjh_CourseName11"      VARCHAR(100) NOT NULL,
    "cjh_Credits11"         NUMERIC(3,1) NOT NULL,
    "cjh_Hours11"           INTEGER      NOT NULL,
    "cjh_AssessmentType11"  VARCHAR(20)  NOT NULL,
    CONSTRAINT "pk_Chenjh_Courses11" PRIMARY KEY ("cjh_CourseNo11"),
    CONSTRAINT "uk_Chenjh_Courses_Name11" UNIQUE ("cjh_CourseName11"),
    CONSTRAINT "ck_Chenjh_Courses_Credits11" CHECK ("cjh_Credits11" > 0),
    CONSTRAINT "ck_Chenjh_Courses_Hours11" CHECK ("cjh_Hours11" > 0),
    CONSTRAINT "ck_Chenjh_Courses_Assessment11" CHECK ("cjh_AssessmentType11" IN ('考试', '考查'))
);

COMMENT ON TABLE "Chenjh_Courses11" IS '课程信息表';

/* 8. 培养方案：专业 1 - n 培养方案 */
CREATE TABLE "Chenjh_TrainingPlans11" (
    "cjh_PlanNo11"          VARCHAR(20)  NOT NULL,
    "cjh_PlanName11"        VARCHAR(100) NOT NULL,
    "cjh_ApplicableGrade11" INTEGER      NOT NULL,
    "cjh_SchoolLength11"    NUMERIC(3,1),
    "cjh_MajorNo11"         VARCHAR(20)  NOT NULL,
    CONSTRAINT "pk_Chenjh_TrainingPlans11" PRIMARY KEY ("cjh_PlanNo11"),
    CONSTRAINT "ck_Chenjh_TrainingPlans_Grade11" CHECK ("cjh_ApplicableGrade11" BETWEEN 2000 AND 2100),
    CONSTRAINT "ck_Chenjh_TrainingPlans_Length11" CHECK ("cjh_SchoolLength11" IS NULL OR "cjh_SchoolLength11" > 0),
    CONSTRAINT "fk_Chenjh_TrainingPlans_Majors11"
        FOREIGN KEY ("cjh_MajorNo11")
        REFERENCES "Chenjh_Majors11" ("cjh_MajorNo11")
);

COMMENT ON TABLE "Chenjh_TrainingPlans11" IS '培养方案信息表';

/* 9. 培养方案-课程：培养方案 n - n 课程 */
CREATE TABLE "Chenjh_PlanCourses11" (
    "cjh_PlanNo11"          VARCHAR(20)  NOT NULL,
    "cjh_CourseNo11"        VARCHAR(20)  NOT NULL,
    "cjh_CourseNature11"    VARCHAR(40)  NOT NULL,
    "cjh_SuggestedTerm11"   VARCHAR(20),
    "cjh_IsCore11"          BOOLEAN      NOT NULL DEFAULT FALSE,
    CONSTRAINT "pk_Chenjh_PlanCourses11" PRIMARY KEY ("cjh_PlanNo11", "cjh_CourseNo11"),
    CONSTRAINT "fk_Chenjh_PlanCourses_Plans11"
        FOREIGN KEY ("cjh_PlanNo11")
        REFERENCES "Chenjh_TrainingPlans11" ("cjh_PlanNo11"),
    CONSTRAINT "fk_Chenjh_PlanCourses_Courses11"
        FOREIGN KEY ("cjh_CourseNo11")
        REFERENCES "Chenjh_Courses11" ("cjh_CourseNo11")
);

COMMENT ON TABLE "Chenjh_PlanCourses11" IS '培养方案包含课程联系表';

/* 10. 学期 */
CREATE TABLE "Chenjh_Terms11" (
    "cjh_TermNo11"          VARCHAR(20)  NOT NULL,
    "cjh_AcademicYear11"    VARCHAR(20)  NOT NULL,
    "cjh_TermOrder11"       INTEGER      NOT NULL,
    CONSTRAINT "pk_Chenjh_Terms11" PRIMARY KEY ("cjh_TermNo11"),
    CONSTRAINT "uk_Chenjh_Terms_YearOrder11" UNIQUE ("cjh_AcademicYear11", "cjh_TermOrder11"),
    CONSTRAINT "ck_Chenjh_Terms_Order11" CHECK ("cjh_TermOrder11" IN (1, 2, 3))
);

COMMENT ON TABLE "Chenjh_Terms11" IS '学期信息表';

/* 11. 开课记录：课程 1 - n 开课记录，学期 1 - n 开课记录 */
CREATE TABLE "Chenjh_Offerings11" (
    "cjh_OfferingNo11"      VARCHAR(20)  NOT NULL,
    "cjh_CourseNo11"        VARCHAR(20)  NOT NULL,
    "cjh_TermNo11"          VARCHAR(20)  NOT NULL,
    "cjh_OpenType11"        VARCHAR(40),
    "cjh_CapacityLimit11"   INTEGER      NOT NULL,
    "cjh_OfferingStatus11"  VARCHAR(20)  NOT NULL DEFAULT '计划中',
    CONSTRAINT "pk_Chenjh_Offerings11" PRIMARY KEY ("cjh_OfferingNo11"),
    CONSTRAINT "ck_Chenjh_Offerings_Capacity11" CHECK ("cjh_CapacityLimit11" > 0),
    CONSTRAINT "ck_Chenjh_Offerings_Status11" CHECK ("cjh_OfferingStatus11" IN ('计划中', '开放选课', '已结束', '已取消')),
    CONSTRAINT "fk_Chenjh_Offerings_Courses11"
        FOREIGN KEY ("cjh_CourseNo11")
        REFERENCES "Chenjh_Courses11" ("cjh_CourseNo11"),
    CONSTRAINT "fk_Chenjh_Offerings_Terms11"
        FOREIGN KEY ("cjh_TermNo11")
        REFERENCES "Chenjh_Terms11" ("cjh_TermNo11")
);

COMMENT ON TABLE "Chenjh_Offerings11" IS '开课记录表';

/* 12. 班级-开课记录：班级 n - n 开课记录 */
CREATE TABLE "Chenjh_ClassOfferings11" (
    "cjh_ClassNo11"         VARCHAR(20)  NOT NULL,
    "cjh_OfferingNo11"      VARCHAR(20)  NOT NULL,
    CONSTRAINT "pk_Chenjh_ClassOfferings11" PRIMARY KEY ("cjh_ClassNo11", "cjh_OfferingNo11"),
    CONSTRAINT "fk_Chenjh_ClassOfferings_Classes11"
        FOREIGN KEY ("cjh_ClassNo11")
        REFERENCES "Chenjh_Classes11" ("cjh_ClassNo11"),
    CONSTRAINT "fk_Chenjh_ClassOfferings_Offerings11"
        FOREIGN KEY ("cjh_OfferingNo11")
        REFERENCES "Chenjh_Offerings11" ("cjh_OfferingNo11")
);

COMMENT ON TABLE "Chenjh_ClassOfferings11" IS '班级面向开课记录联系表';

/* 13. 教师-开课记录：教师 n - n 开课记录 */
CREATE TABLE "Chenjh_TeacherOfferings11" (
    "cjh_Tno11"             VARCHAR(20)  NOT NULL,
    "cjh_OfferingNo11"      VARCHAR(20)  NOT NULL,
    "cjh_TeacherRole11"     VARCHAR(40)  NOT NULL DEFAULT '主讲',
    "cjh_WorkloadRatio11"   NUMERIC(5,2) NOT NULL DEFAULT 100,
    CONSTRAINT "pk_Chenjh_TeacherOfferings11" PRIMARY KEY ("cjh_Tno11", "cjh_OfferingNo11"),
    CONSTRAINT "ck_Chenjh_TeacherOfferings_Workload11" CHECK ("cjh_WorkloadRatio11" > 0 AND "cjh_WorkloadRatio11" <= 100),
    CONSTRAINT "fk_Chenjh_TeacherOfferings_Teachers11"
        FOREIGN KEY ("cjh_Tno11")
        REFERENCES "Chenjh_Teachers11" ("cjh_Tno11"),
    CONSTRAINT "fk_Chenjh_TeacherOfferings_Offerings11"
        FOREIGN KEY ("cjh_OfferingNo11")
        REFERENCES "Chenjh_Offerings11" ("cjh_OfferingNo11")
);

COMMENT ON TABLE "Chenjh_TeacherOfferings11" IS '教师任课联系表';

/* 14. 上课安排：开课记录 1 - n 上课安排 */
CREATE TABLE "Chenjh_Schedules11" (
    "cjh_ScheduleNo11"      VARCHAR(20)  NOT NULL,
    "cjh_OfferingNo11"      VARCHAR(20)  NOT NULL,
    "cjh_Weekday11"         INTEGER      NOT NULL,
    "cjh_StartPeriod11"     INTEGER      NOT NULL,
    "cjh_EndPeriod11"       INTEGER      NOT NULL,
    "cjh_ClassroomNo11"     VARCHAR(40)  NOT NULL,
    CONSTRAINT "pk_Chenjh_Schedules11" PRIMARY KEY ("cjh_ScheduleNo11"),
    CONSTRAINT "ck_Chenjh_Schedules_Weekday11" CHECK ("cjh_Weekday11" BETWEEN 1 AND 7),
    CONSTRAINT "ck_Chenjh_Schedules_Period11" CHECK ("cjh_StartPeriod11" >= 1 AND "cjh_EndPeriod11" >= "cjh_StartPeriod11"),
    CONSTRAINT "fk_Chenjh_Schedules_Offerings11"
        FOREIGN KEY ("cjh_OfferingNo11")
        REFERENCES "Chenjh_Offerings11" ("cjh_OfferingNo11")
);

COMMENT ON TABLE "Chenjh_Schedules11" IS '上课安排表';

/* 15. 选课成绩记录：学生 1 - n 选课成绩记录，开课记录 1 - n 选课成绩记录 */
CREATE TABLE "Chenjh_EnrollmentGrades11" (
    "cjh_Sno11"             VARCHAR(20)  NOT NULL,
    "cjh_OfferingNo11"      VARCHAR(20)  NOT NULL,
    "cjh_EnrollTime11"      TIMESTAMP    NOT NULL DEFAULT CURRENT_TIMESTAMP,
    "cjh_Score11"           NUMERIC(5,2),
    "cjh_GradeLevel11"      VARCHAR(10),
    "cjh_InputTime11"       TIMESTAMP,
    "cjh_EnteredByTno11"    VARCHAR(20),
    CONSTRAINT "pk_Chenjh_EnrollmentGrades11" PRIMARY KEY ("cjh_Sno11", "cjh_OfferingNo11"),
    CONSTRAINT "ck_Chenjh_EnrollmentGrades_Score11" CHECK ("cjh_Score11" IS NULL OR ("cjh_Score11" >= 0 AND "cjh_Score11" <= 100)),
    CONSTRAINT "fk_Chenjh_EnrollmentGrades_Students11"
        FOREIGN KEY ("cjh_Sno11")
        REFERENCES "Chenjh_Students11" ("cjh_Sno11"),
    CONSTRAINT "fk_Chenjh_EnrollmentGrades_Offerings11"
        FOREIGN KEY ("cjh_OfferingNo11")
        REFERENCES "Chenjh_Offerings11" ("cjh_OfferingNo11"),
    CONSTRAINT "fk_Chenjh_EnrollmentGrades_Teachers11"
        FOREIGN KEY ("cjh_EnteredByTno11")
        REFERENCES "Chenjh_Teachers11" ("cjh_Tno11")
);

COMMENT ON TABLE "Chenjh_EnrollmentGrades11" IS '选课成绩记录表';

/* 建库建表部分结束。后续可继续追加：索引、视图、触发器、存储过程、测试数据、查询统计 SQL。 */
