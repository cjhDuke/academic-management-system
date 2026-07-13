-- Generated from the verified ChenjhMIS11 schema after the V2026 upgrade.
CREATE SCHEMA IF NOT EXISTS "cjh_mis11";
SET search_path TO "cjh_mis11", public;

CREATE TABLE "Chenjh_Colleges11" (
    "cjh_CollegeNo11" character varying(20) NOT NULL,
    "cjh_CollegeName11" character varying(80) NOT NULL,
    "cjh_OfficeLocation11" character varying(100)
)
WITH (orientation=row, compression=no);
COMMENT ON TABLE "Chenjh_Colleges11" IS '学院信息表';
ALTER TABLE "Chenjh_Colleges11" ADD CONSTRAINT "uk_Chenjh_Colleges_Name11" UNIQUE ("cjh_CollegeName11");
ALTER TABLE "Chenjh_Colleges11" ADD CONSTRAINT "pk_Chenjh_Colleges11" PRIMARY KEY ("cjh_CollegeNo11");

CREATE TABLE "Chenjh_Majors11" (
    "cjh_MajorNo11" character varying(20) NOT NULL,
    "cjh_MajorName11" character varying(80) NOT NULL,
    "cjh_MajorType11" character varying(40),
    "cjh_GraduationReq11" character varying(300),
    "cjh_CollegeNo11" character varying(20) NOT NULL,
    CONSTRAINT "fk_Chenjh_Majors_Colleges11" FOREIGN KEY ("cjh_CollegeNo11") REFERENCES "Chenjh_Colleges11"("cjh_CollegeNo11")
)
WITH (orientation=row, compression=no);
COMMENT ON TABLE "Chenjh_Majors11" IS '专业信息表';
ALTER TABLE "Chenjh_Majors11" ADD CONSTRAINT "uk_Chenjh_Majors_Name11" UNIQUE ("cjh_CollegeNo11", "cjh_MajorName11");
ALTER TABLE "Chenjh_Majors11" ADD CONSTRAINT "pk_Chenjh_Majors11" PRIMARY KEY ("cjh_MajorNo11");

CREATE TABLE "Chenjh_Classes11" (
    "cjh_ClassNo11" character varying(20) NOT NULL,
    "cjh_ClassName11" character varying(80) NOT NULL,
    "cjh_Grade11" integer NOT NULL,
    "cjh_MajorNo11" character varying(20) NOT NULL,
    CONSTRAINT "fk_Chenjh_Classes_Majors11" FOREIGN KEY ("cjh_MajorNo11") REFERENCES "Chenjh_Majors11"("cjh_MajorNo11"),
    CONSTRAINT "ck_Chenjh_Classes_Grade11" CHECK ((("cjh_Grade11" >= 2000) AND ("cjh_Grade11" <= 2100)))
)
WITH (orientation=row, compression=no);
COMMENT ON TABLE "Chenjh_Classes11" IS '班级信息表';
CREATE INDEX "idx_Chenjh_Classes_Major11" ON "Chenjh_Classes11" USING btree ("cjh_MajorNo11") TABLESPACE pg_default;
ALTER TABLE "Chenjh_Classes11" ADD CONSTRAINT "uk_Chenjh_Classes_Name11" UNIQUE ("cjh_ClassName11");
ALTER TABLE "Chenjh_Classes11" ADD CONSTRAINT "pk_Chenjh_Classes11" PRIMARY KEY ("cjh_ClassNo11");

CREATE TABLE "Chenjh_Regions11" (
    "cjh_RegionNo11" character varying(20) NOT NULL,
    "cjh_RegionName11" character varying(80) NOT NULL
)
WITH (orientation=row, compression=no);
COMMENT ON TABLE "Chenjh_Regions11" IS '地区信息表';
ALTER TABLE "Chenjh_Regions11" ADD CONSTRAINT "uk_Chenjh_Regions_Name11" UNIQUE ("cjh_RegionName11");
ALTER TABLE "Chenjh_Regions11" ADD CONSTRAINT "pk_Chenjh_Regions11" PRIMARY KEY ("cjh_RegionNo11");

CREATE TABLE "Chenjh_Students11" (
    "cjh_Sno11" character varying(20) NOT NULL,
    "cjh_Sname11" character varying(60) NOT NULL,
    "cjh_Sex11" character varying(10) NOT NULL,
    "cjh_Age11" integer,
    "cjh_Hometown11" character varying(100),
    "cjh_TotalCredits11" numeric(5,1) DEFAULT 0 NOT NULL,
    "cjh_ClassNo11" character varying(20) NOT NULL,
    "cjh_RegionNo11" character varying(20) NOT NULL,
    "cjh_Phone11" character varying(30),
    "cjh_Address11" character varying(200),
    CONSTRAINT "fk_Chenjh_Students_Regions11" FOREIGN KEY ("cjh_RegionNo11") REFERENCES "Chenjh_Regions11"("cjh_RegionNo11"),
    CONSTRAINT "fk_Chenjh_Students_Classes11" FOREIGN KEY ("cjh_ClassNo11") REFERENCES "Chenjh_Classes11"("cjh_ClassNo11"),
    CONSTRAINT "ck_Chenjh_Students_Credits11" CHECK (("cjh_TotalCredits11" >= (0)::numeric)),
    CONSTRAINT "ck_Chenjh_Students_Age11" CHECK ((("cjh_Age11" IS NULL) OR (("cjh_Age11" >= 0) AND ("cjh_Age11" <= 100)))),
    CONSTRAINT "ck_Chenjh_Students_Sex11" CHECK ((("cjh_Sex11")::text = ANY ((ARRAY['男'::character varying, '女'::character varying])::text[])))
)
WITH (orientation=row, compression=no);
COMMENT ON TABLE "Chenjh_Students11" IS '学生信息表';
CREATE INDEX "idx_Chenjh_Students_Name11" ON "Chenjh_Students11" USING btree ("cjh_Sname11") TABLESPACE pg_default;
CREATE INDEX "idx_Chenjh_Students_Region11" ON "Chenjh_Students11" USING btree ("cjh_RegionNo11") TABLESPACE pg_default;
CREATE INDEX "idx_Chenjh_Students_Class11" ON "Chenjh_Students11" USING btree ("cjh_ClassNo11") TABLESPACE pg_default;
ALTER TABLE "Chenjh_Students11" ADD CONSTRAINT "pk_Chenjh_Students11" PRIMARY KEY ("cjh_Sno11");

CREATE TABLE "Chenjh_Teachers11" (
    "cjh_Tno11" character varying(20) NOT NULL,
    "cjh_Tname11" character varying(60) NOT NULL,
    "cjh_Sex11" character varying(10) NOT NULL,
    "cjh_Age11" integer,
    "cjh_Title11" character varying(40),
    "cjh_Phone11" character varying(30),
    CONSTRAINT "ck_Chenjh_Teachers_Age11" CHECK ((("cjh_Age11" IS NULL) OR (("cjh_Age11" >= 18) AND ("cjh_Age11" <= 100)))),
    CONSTRAINT "ck_Chenjh_Teachers_Sex11" CHECK ((("cjh_Sex11")::text = ANY ((ARRAY['男'::character varying, '女'::character varying])::text[])))
)
WITH (orientation=row, compression=no);
COMMENT ON TABLE "Chenjh_Teachers11" IS '教师信息表';
ALTER TABLE "Chenjh_Teachers11" ADD CONSTRAINT "pk_Chenjh_Teachers11" PRIMARY KEY ("cjh_Tno11");

CREATE TABLE "Chenjh_Courses11" (
    "cjh_CourseNo11" character varying(20) NOT NULL,
    "cjh_CourseName11" character varying(100) NOT NULL,
    "cjh_Credits11" numeric(3,1) NOT NULL,
    "cjh_Hours11" integer NOT NULL,
    "cjh_AssessmentType11" character varying(20) NOT NULL,
    CONSTRAINT "ck_Chenjh_Courses_Assessment11" CHECK ((("cjh_AssessmentType11")::text = ANY ((ARRAY['考试'::character varying, '考查'::character varying])::text[]))),
    CONSTRAINT "ck_Chenjh_Courses_Hours11" CHECK (("cjh_Hours11" > 0)),
    CONSTRAINT "ck_Chenjh_Courses_Credits11" CHECK (("cjh_Credits11" > (0)::numeric))
)
WITH (orientation=row, compression=no);
COMMENT ON TABLE "Chenjh_Courses11" IS '课程信息表';
ALTER TABLE "Chenjh_Courses11" ADD CONSTRAINT "uk_Chenjh_Courses_Name11" UNIQUE ("cjh_CourseName11");
ALTER TABLE "Chenjh_Courses11" ADD CONSTRAINT "pk_Chenjh_Courses11" PRIMARY KEY ("cjh_CourseNo11");

CREATE TABLE "Chenjh_TrainingPlans11" (
    "cjh_PlanNo11" character varying(20) NOT NULL,
    "cjh_PlanName11" character varying(100) NOT NULL,
    "cjh_ApplicableGrade11" integer NOT NULL,
    "cjh_SchoolLength11" numeric(3,1),
    "cjh_MajorNo11" character varying(20) NOT NULL,
    CONSTRAINT "fk_Chenjh_TrainingPlans_Majors11" FOREIGN KEY ("cjh_MajorNo11") REFERENCES "Chenjh_Majors11"("cjh_MajorNo11"),
    CONSTRAINT "ck_Chenjh_TrainingPlans_Length11" CHECK ((("cjh_SchoolLength11" IS NULL) OR ("cjh_SchoolLength11" > (0)::numeric))),
    CONSTRAINT "ck_Chenjh_TrainingPlans_Grade11" CHECK ((("cjh_ApplicableGrade11" >= 2000) AND ("cjh_ApplicableGrade11" <= 2100)))
)
WITH (orientation=row, compression=no);
COMMENT ON TABLE "Chenjh_TrainingPlans11" IS '培养方案信息表';
ALTER TABLE "Chenjh_TrainingPlans11" ADD CONSTRAINT "pk_Chenjh_TrainingPlans11" PRIMARY KEY ("cjh_PlanNo11");

CREATE TABLE "Chenjh_PlanCourses11" (
    "cjh_PlanNo11" character varying(20) NOT NULL,
    "cjh_CourseNo11" character varying(20) NOT NULL,
    "cjh_CourseNature11" character varying(40) NOT NULL,
    "cjh_SuggestedTerm11" character varying(20),
    "cjh_IsCore11" boolean DEFAULT false NOT NULL,
    CONSTRAINT "fk_Chenjh_PlanCourses_Courses11" FOREIGN KEY ("cjh_CourseNo11") REFERENCES "Chenjh_Courses11"("cjh_CourseNo11"),
    CONSTRAINT "fk_Chenjh_PlanCourses_Plans11" FOREIGN KEY ("cjh_PlanNo11") REFERENCES "Chenjh_TrainingPlans11"("cjh_PlanNo11")
)
WITH (orientation=row, compression=no);
COMMENT ON TABLE "Chenjh_PlanCourses11" IS '培养方案包含课程联系表';
ALTER TABLE "Chenjh_PlanCourses11" ADD CONSTRAINT "pk_Chenjh_PlanCourses11" PRIMARY KEY ("cjh_PlanNo11", "cjh_CourseNo11");

CREATE TABLE "Chenjh_Terms11" (
    "cjh_TermNo11" character varying(20) NOT NULL,
    "cjh_AcademicYear11" character varying(20) NOT NULL,
    "cjh_TermOrder11" integer NOT NULL,
    CONSTRAINT "ck_Chenjh_Terms_Order11" CHECK (("cjh_TermOrder11" = ANY (ARRAY[1, 2, 3])))
)
WITH (orientation=row, compression=no);
COMMENT ON TABLE "Chenjh_Terms11" IS '学期信息表';
ALTER TABLE "Chenjh_Terms11" ADD CONSTRAINT "uk_Chenjh_Terms_YearOrder11" UNIQUE ("cjh_AcademicYear11", "cjh_TermOrder11");
ALTER TABLE "Chenjh_Terms11" ADD CONSTRAINT "pk_Chenjh_Terms11" PRIMARY KEY ("cjh_TermNo11");

CREATE TABLE "Chenjh_Offerings11" (
    "cjh_OfferingNo11" character varying(20) NOT NULL,
    "cjh_CourseNo11" character varying(20) NOT NULL,
    "cjh_TermNo11" character varying(20) NOT NULL,
    "cjh_OpenType11" character varying(40),
    "cjh_CapacityLimit11" integer NOT NULL,
    "cjh_OfferingStatus11" character varying(20) DEFAULT '计划中'::character varying NOT NULL,
    "cjh_GradeStatus11" character varying(20) DEFAULT '草稿'::character varying NOT NULL,
    "cjh_GradeSubmittedAt11" timestamp without time zone,
    "cjh_GradeSubmittedByTno11" character varying(20),
    CONSTRAINT "fk_Chenjh_Offerings_GradeSubmitter11" FOREIGN KEY ("cjh_GradeSubmittedByTno11") REFERENCES "Chenjh_Teachers11"("cjh_Tno11"),
    CONSTRAINT "ck_Chenjh_Offerings_GradeStatus11" CHECK ((("cjh_GradeStatus11")::text = ANY ((ARRAY['草稿'::character varying, '已提交'::character varying])::text[]))),
    CONSTRAINT "fk_Chenjh_Offerings_Terms11" FOREIGN KEY ("cjh_TermNo11") REFERENCES "Chenjh_Terms11"("cjh_TermNo11"),
    CONSTRAINT "fk_Chenjh_Offerings_Courses11" FOREIGN KEY ("cjh_CourseNo11") REFERENCES "Chenjh_Courses11"("cjh_CourseNo11"),
    CONSTRAINT "ck_Chenjh_Offerings_Status11" CHECK ((("cjh_OfferingStatus11")::text = ANY ((ARRAY['计划中'::character varying, '开放选课'::character varying, '已结束'::character varying, '已取消'::character varying])::text[]))),
    CONSTRAINT "ck_Chenjh_Offerings_Capacity11" CHECK (("cjh_CapacityLimit11" > 0))
)
WITH (orientation=row, compression=no);
COMMENT ON TABLE "Chenjh_Offerings11" IS '开课记录表';
CREATE INDEX "idx_Chenjh_Offerings_Term11" ON "Chenjh_Offerings11" USING btree ("cjh_TermNo11") TABLESPACE pg_default;
CREATE INDEX "idx_Chenjh_Offerings_Course11" ON "Chenjh_Offerings11" USING btree ("cjh_CourseNo11") TABLESPACE pg_default;
ALTER TABLE "Chenjh_Offerings11" ADD CONSTRAINT "pk_Chenjh_Offerings11" PRIMARY KEY ("cjh_OfferingNo11");

CREATE TABLE "Chenjh_ClassOfferings11" (
    "cjh_ClassNo11" character varying(20) NOT NULL,
    "cjh_OfferingNo11" character varying(20) NOT NULL,
    CONSTRAINT "fk_Chenjh_ClassOfferings_Offerings11" FOREIGN KEY ("cjh_OfferingNo11") REFERENCES "Chenjh_Offerings11"("cjh_OfferingNo11"),
    CONSTRAINT "fk_Chenjh_ClassOfferings_Classes11" FOREIGN KEY ("cjh_ClassNo11") REFERENCES "Chenjh_Classes11"("cjh_ClassNo11")
)
WITH (orientation=row, compression=no);
COMMENT ON TABLE "Chenjh_ClassOfferings11" IS '班级面向开课记录联系表';
CREATE INDEX "idx_Chenjh_CO_Class11" ON "Chenjh_ClassOfferings11" USING btree ("cjh_ClassNo11") TABLESPACE pg_default;
ALTER TABLE "Chenjh_ClassOfferings11" ADD CONSTRAINT "pk_Chenjh_ClassOfferings11" PRIMARY KEY ("cjh_ClassNo11", "cjh_OfferingNo11");

CREATE TABLE "Chenjh_TeacherOfferings11" (
    "cjh_Tno11" character varying(20) NOT NULL,
    "cjh_OfferingNo11" character varying(20) NOT NULL,
    "cjh_TeacherRole11" character varying(40) DEFAULT '主讲'::character varying NOT NULL,
    "cjh_WorkloadRatio11" numeric(5,2) DEFAULT 100 NOT NULL,
    CONSTRAINT "fk_Chenjh_TeacherOfferings_Offerings11" FOREIGN KEY ("cjh_OfferingNo11") REFERENCES "Chenjh_Offerings11"("cjh_OfferingNo11"),
    CONSTRAINT "fk_Chenjh_TeacherOfferings_Teachers11" FOREIGN KEY ("cjh_Tno11") REFERENCES "Chenjh_Teachers11"("cjh_Tno11"),
    CONSTRAINT "ck_Chenjh_TeacherOfferings_Workload11" CHECK ((("cjh_WorkloadRatio11" > (0)::numeric) AND ("cjh_WorkloadRatio11" <= (100)::numeric)))
)
WITH (orientation=row, compression=no);
COMMENT ON TABLE "Chenjh_TeacherOfferings11" IS '教师任课联系表';
CREATE INDEX "idx_Chenjh_TO_Tno11" ON "Chenjh_TeacherOfferings11" USING btree ("cjh_Tno11") TABLESPACE pg_default;
ALTER TABLE "Chenjh_TeacherOfferings11" ADD CONSTRAINT "pk_Chenjh_TeacherOfferings11" PRIMARY KEY ("cjh_Tno11", "cjh_OfferingNo11");

CREATE TABLE "Chenjh_Schedules11" (
    "cjh_ScheduleNo11" character varying(20) NOT NULL,
    "cjh_OfferingNo11" character varying(20) NOT NULL,
    "cjh_Weekday11" integer NOT NULL,
    "cjh_StartPeriod11" integer NOT NULL,
    "cjh_EndPeriod11" integer NOT NULL,
    "cjh_ClassroomNo11" character varying(40) NOT NULL,
    CONSTRAINT "fk_Chenjh_Schedules_Offerings11" FOREIGN KEY ("cjh_OfferingNo11") REFERENCES "Chenjh_Offerings11"("cjh_OfferingNo11"),
    CONSTRAINT "ck_Chenjh_Schedules_Period11" CHECK ((("cjh_StartPeriod11" >= 1) AND ("cjh_EndPeriod11" >= "cjh_StartPeriod11"))),
    CONSTRAINT "ck_Chenjh_Schedules_Weekday11" CHECK ((("cjh_Weekday11" >= 1) AND ("cjh_Weekday11" <= 7)))
)
WITH (orientation=row, compression=no);
COMMENT ON TABLE "Chenjh_Schedules11" IS '上课安排表';
CREATE INDEX "idx_Chenjh_Schedules_Offering11" ON "Chenjh_Schedules11" USING btree ("cjh_OfferingNo11") TABLESPACE pg_default;
ALTER TABLE "Chenjh_Schedules11" ADD CONSTRAINT "pk_Chenjh_Schedules11" PRIMARY KEY ("cjh_ScheduleNo11");

CREATE TABLE "Chenjh_EnrollmentGrades11" (
    "cjh_Sno11" character varying(20) NOT NULL,
    "cjh_OfferingNo11" character varying(20) NOT NULL,
    "cjh_EnrollTime11" timestamp without time zone DEFAULT pg_systimestamp() NOT NULL,
    "cjh_Score11" numeric(5,2),
    "cjh_GradeLevel11" character varying(10),
    "cjh_InputTime11" timestamp without time zone,
    "cjh_EnteredByTno11" character varying(20),
    CONSTRAINT "fk_Chenjh_EnrollmentGrades_Teachers11" FOREIGN KEY ("cjh_EnteredByTno11") REFERENCES "Chenjh_Teachers11"("cjh_Tno11"),
    CONSTRAINT "fk_Chenjh_EnrollmentGrades_Offerings11" FOREIGN KEY ("cjh_OfferingNo11") REFERENCES "Chenjh_Offerings11"("cjh_OfferingNo11"),
    CONSTRAINT "fk_Chenjh_EnrollmentGrades_Students11" FOREIGN KEY ("cjh_Sno11") REFERENCES "Chenjh_Students11"("cjh_Sno11"),
    CONSTRAINT "ck_Chenjh_EnrollmentGrades_Score11" CHECK ((("cjh_Score11" IS NULL) OR (("cjh_Score11" >= (0)::numeric) AND ("cjh_Score11" <= (100)::numeric))))
)
WITH (orientation=row, compression=no);
COMMENT ON TABLE "Chenjh_EnrollmentGrades11" IS '选课成绩记录表';
CREATE INDEX "idx_Chenjh_EG_Score11" ON "Chenjh_EnrollmentGrades11" USING btree ("cjh_Score11") TABLESPACE pg_default;
CREATE INDEX "idx_Chenjh_EG_Offering11" ON "Chenjh_EnrollmentGrades11" USING btree ("cjh_OfferingNo11") TABLESPACE pg_default;
CREATE INDEX "idx_Chenjh_EG_Sno11" ON "Chenjh_EnrollmentGrades11" USING btree ("cjh_Sno11") TABLESPACE pg_default;
ALTER TABLE "Chenjh_EnrollmentGrades11" ADD CONSTRAINT "pk_Chenjh_EnrollmentGrades11" PRIMARY KEY ("cjh_Sno11", "cjh_OfferingNo11");

CREATE SEQUENCE "seq_Chenjh_GradeChangeLogs11" START WITH 1 INCREMENT BY 1;

CREATE TABLE "Chenjh_GradeChangeLogs11" (
    "cjh_LogNo11" bigint DEFAULT nextval('"seq_Chenjh_GradeChangeLogs11"'::regclass) NOT NULL,
    "cjh_Sno11" character varying(20) NOT NULL,
    "cjh_OfferingNo11" character varying(20) NOT NULL,
    "cjh_OldScore11" numeric(5,2),
    "cjh_NewScore11" numeric(5,2),
    "cjh_OldGradeLevel11" character varying(10),
    "cjh_NewGradeLevel11" character varying(10),
    "cjh_OperatorTno11" character varying(20),
    "cjh_ChangeType11" character varying(20) DEFAULT '成绩修改'::character varying NOT NULL,
    "cjh_ChangedAt11" timestamp without time zone DEFAULT pg_systimestamp() NOT NULL,
    "cjh_Remark11" character varying(200),
    CONSTRAINT "fk_Chenjh_GCL_Teachers11" FOREIGN KEY ("cjh_OperatorTno11") REFERENCES "Chenjh_Teachers11"("cjh_Tno11"),
    CONSTRAINT "fk_Chenjh_GCL_Offerings11" FOREIGN KEY ("cjh_OfferingNo11") REFERENCES "Chenjh_Offerings11"("cjh_OfferingNo11"),
    CONSTRAINT "fk_Chenjh_GCL_Students11" FOREIGN KEY ("cjh_Sno11") REFERENCES "Chenjh_Students11"("cjh_Sno11")
)
WITH (orientation=row, compression=no);
ALTER TABLE "Chenjh_GradeChangeLogs11" ADD CONSTRAINT "pk_Chenjh_GradeChangeLogs11" PRIMARY KEY ("cjh_LogNo11");

CREATE SEQUENCE "seq_Chenjh_CourseStatisticsResult11" START WITH 1 INCREMENT BY 1;

CREATE TABLE "Chenjh_CourseStatisticsResult11" (
    "cjh_StatNo11" bigint DEFAULT nextval('"seq_Chenjh_CourseStatisticsResult11"'::regclass) NOT NULL,
    "cjh_OfferingNo11" character varying(20) NOT NULL,
    "cjh_CourseName11" character varying(100) NOT NULL,
    "cjh_StudentCount11" integer NOT NULL,
    "cjh_AvgScore11" numeric(5,2),
    "cjh_MaxScore11" numeric(5,2),
    "cjh_MinScore11" numeric(5,2),
    "cjh_PassRate11" numeric(5,2),
    "cjh_CreatedAt11" timestamp without time zone DEFAULT pg_systimestamp() NOT NULL,
    CONSTRAINT "fk_Chenjh_CSR_Offerings11" FOREIGN KEY ("cjh_OfferingNo11") REFERENCES "Chenjh_Offerings11"("cjh_OfferingNo11")
)
WITH (orientation=row, compression=no);
ALTER TABLE "Chenjh_CourseStatisticsResult11" ADD CONSTRAINT "pk_Chenjh_CourseStatisticsResult11" PRIMARY KEY ("cjh_StatNo11");

CREATE TABLE "Chenjh_UserAccounts11" (
    "cjh_Username11" character varying(60) NOT NULL,
    "cjh_PasswordHash11" character varying(64) NOT NULL,
    "cjh_Role11" character varying(20) NOT NULL,
    "cjh_Sno11" character varying(20),
    "cjh_Tno11" character varying(20),
    "cjh_IsEnabled11" boolean DEFAULT true NOT NULL,
    "cjh_CreatedAt11" timestamp without time zone DEFAULT pg_systimestamp() NOT NULL,
    CONSTRAINT "fk_Chenjh_UserAccounts_Teachers11" FOREIGN KEY ("cjh_Tno11") REFERENCES "Chenjh_Teachers11"("cjh_Tno11"),
    CONSTRAINT "fk_Chenjh_UserAccounts_Students11" FOREIGN KEY ("cjh_Sno11") REFERENCES "Chenjh_Students11"("cjh_Sno11"),
    CONSTRAINT "ck_Chenjh_UserAccounts_Role11" CHECK ((("cjh_Role11")::text = ANY ((ARRAY['ADMIN'::character varying, 'TEACHER'::character varying, 'STUDENT'::character varying])::text[])))
)
WITH (orientation=row, compression=no);
ALTER TABLE "Chenjh_UserAccounts11" ADD CONSTRAINT "pk_Chenjh_UserAccounts11" PRIMARY KEY ("cjh_Username11");
