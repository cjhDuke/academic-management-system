# ChenjhMIS11 数据表与属性说明

说明：本说明依据陈俊涵 11 组高校教务管理系统建表 SQL 编写。数据库名为 `ChenjhMIS11`，表名统一采用 `Chenjh_英文表名11`，属性名统一采用 `cjh_英文属性名11`，满足课程设计个性化命名要求。

## 一、数据表总览

| 序号 | 表名 | 中文含义 | 主要作用 |
|---:|---|---|---|
| 1 | `Chenjh_Colleges11` | 学院表 | 保存学校各学院的基本信息 |
| 2 | `Chenjh_Majors11` | 专业表 | 保存各学院下设专业信息 |
| 3 | `Chenjh_Classes11` | 班级表 | 保存各专业下设班级信息 |
| 4 | `Chenjh_Regions11` | 地区表 | 保存学生生源地区信息，用于地区统计 |
| 5 | `Chenjh_Students11` | 学生表 | 保存学生基本信息 |
| 6 | `Chenjh_Teachers11` | 教师表 | 保存教师基本信息 |
| 7 | `Chenjh_Courses11` | 课程表 | 保存课程基本信息 |
| 8 | `Chenjh_TrainingPlans11` | 培养方案表 | 保存不同专业、年级的培养方案 |
| 9 | `Chenjh_PlanCourses11` | 培养方案课程表 | 表示培养方案与课程之间的多对多关系 |
| 10 | `Chenjh_Terms11` | 学期表 | 保存学年和学期信息 |
| 11 | `Chenjh_Offerings11` | 开课记录表 | 保存某课程在某学期开设的信息 |
| 12 | `Chenjh_ClassOfferings11` | 班级开课表 | 表示班级与开课记录之间的多对多关系 |
| 13 | `Chenjh_TeacherOfferings11` | 教师任课表 | 表示教师与开课记录之间的多对多关系 |
| 14 | `Chenjh_Schedules11` | 上课安排表 | 保存开课记录对应的上课时间和地点 |
| 15 | `Chenjh_EnrollmentGrades11` | 选课成绩记录表 | 保存学生选课、成绩和成绩录入信息 |

## 二、各表属性说明

### 1. `Chenjh_Colleges11` 学院表

| 属性名 | 中文含义 | 数据类型 | 约束/用途 |
|---|---|---|---|
| `cjh_CollegeNo11` | 学院编号 | `VARCHAR(20)` | 主键，唯一标识一个学院 |
| `cjh_CollegeName11` | 学院名称 | `VARCHAR(80)` | 非空且唯一，保存学院名称 |
| `cjh_OfficeLocation11` | 办公地点 | `VARCHAR(100)` | 保存学院办公地点 |

### 2. `Chenjh_Majors11` 专业表

| 属性名 | 中文含义 | 数据类型 | 约束/用途 |
|---|---|---|---|
| `cjh_MajorNo11` | 专业编号 | `VARCHAR(20)` | 主键，唯一标识一个专业 |
| `cjh_MajorName11` | 专业名称 | `VARCHAR(80)` | 非空，保存专业名称 |
| `cjh_MajorType11` | 专业类型 | `VARCHAR(40)` | 保存专业所属学科类别，如工学、管理学 |
| `cjh_GraduationReq11` | 毕业要求 | `VARCHAR(300)` | 保存毕业学分或毕业条件说明 |
| `cjh_CollegeNo11` | 所属学院编号 | `VARCHAR(20)` | 外键，引用 `Chenjh_Colleges11.cjh_CollegeNo11` |

### 3. `Chenjh_Classes11` 班级表

| 属性名 | 中文含义 | 数据类型 | 约束/用途 |
|---|---|---|---|
| `cjh_ClassNo11` | 班级编号 | `VARCHAR(20)` | 主键，唯一标识一个班级 |
| `cjh_ClassName11` | 班级名称 | `VARCHAR(80)` | 非空且唯一，保存班级名称 |
| `cjh_Grade11` | 年级 | `INTEGER` | 非空，表示入学年级；约束范围为 2000 至 2100 |
| `cjh_MajorNo11` | 所属专业编号 | `VARCHAR(20)` | 外键，引用 `Chenjh_Majors11.cjh_MajorNo11` |

### 4. `Chenjh_Regions11` 地区表

| 属性名 | 中文含义 | 数据类型 | 约束/用途 |
|---|---|---|---|
| `cjh_RegionNo11` | 地区编号 | `VARCHAR(20)` | 主键，唯一标识一个地区 |
| `cjh_RegionName11` | 地区名称 | `VARCHAR(80)` | 非空且唯一，保存地区名称，用于统计某地区学生人数 |

### 5. `Chenjh_Students11` 学生表

| 属性名 | 中文含义 | 数据类型 | 约束/用途 |
|---|---|---|---|
| `cjh_Sno11` | 学号 | `VARCHAR(20)` | 主键，唯一标识一个学生 |
| `cjh_Sname11` | 学生姓名 | `VARCHAR(60)` | 非空，保存学生姓名 |
| `cjh_Sex11` | 性别 | `VARCHAR(10)` | 非空，取值限定为“男”或“女” |
| `cjh_Age11` | 年龄 | `INTEGER` | 保存学生年龄，范围限定为 0 至 100 |
| `cjh_Hometown11` | 生源所在地 | `VARCHAR(100)` | 保存学生具体生源所在地文字说明 |
| `cjh_TotalCredits11` | 已修学分总数 | `NUMERIC(5,1)` | 非空，默认值为 0，用于统计学生已获得学分 |
| `cjh_ClassNo11` | 所在班级编号 | `VARCHAR(20)` | 外键，引用 `Chenjh_Classes11.cjh_ClassNo11` |
| `cjh_RegionNo11` | 生源地区编号 | `VARCHAR(20)` | 外键，引用 `Chenjh_Regions11.cjh_RegionNo11` |

### 6. `Chenjh_Teachers11` 教师表

| 属性名 | 中文含义 | 数据类型 | 约束/用途 |
|---|---|---|---|
| `cjh_Tno11` | 教师编号 | `VARCHAR(20)` | 主键，唯一标识一个教师 |
| `cjh_Tname11` | 教师姓名 | `VARCHAR(60)` | 非空，保存教师姓名 |
| `cjh_Sex11` | 性别 | `VARCHAR(10)` | 非空，取值限定为“男”或“女” |
| `cjh_Age11` | 年龄 | `INTEGER` | 保存教师年龄，范围限定为 18 至 100 |
| `cjh_Title11` | 职称 | `VARCHAR(40)` | 保存教师职称，如教授、副教授、讲师等 |
| `cjh_Phone11` | 联系电话 | `VARCHAR(30)` | 保存教师联系电话 |

### 7. `Chenjh_Courses11` 课程表

| 属性名 | 中文含义 | 数据类型 | 约束/用途 |
|---|---|---|---|
| `cjh_CourseNo11` | 课程编号 | `VARCHAR(20)` | 主键，唯一标识一门课程 |
| `cjh_CourseName11` | 课程名称 | `VARCHAR(100)` | 非空且唯一，保存课程名称 |
| `cjh_Credits11` | 学分 | `NUMERIC(3,1)` | 非空且大于 0，用于学分统计 |
| `cjh_Hours11` | 学时 | `INTEGER` | 非空且大于 0，表示课程总学时 |
| `cjh_AssessmentType11` | 考核方式 | `VARCHAR(20)` | 非空，取值限定为“考试”或“考查” |

### 8. `Chenjh_TrainingPlans11` 培养方案表

| 属性名 | 中文含义 | 数据类型 | 约束/用途 |
|---|---|---|---|
| `cjh_PlanNo11` | 方案编号 | `VARCHAR(20)` | 主键，唯一标识一个培养方案 |
| `cjh_PlanName11` | 方案名称 | `VARCHAR(100)` | 非空，保存培养方案名称 |
| `cjh_ApplicableGrade11` | 适用年级 | `INTEGER` | 非空，表示培养方案适用的入学年级 |
| `cjh_SchoolLength11` | 学制 | `NUMERIC(3,1)` | 保存学制，如 4.0 年 |
| `cjh_MajorNo11` | 所属专业编号 | `VARCHAR(20)` | 外键，引用 `Chenjh_Majors11.cjh_MajorNo11` |

### 9. `Chenjh_PlanCourses11` 培养方案课程表

| 属性名 | 中文含义 | 数据类型 | 约束/用途 |
|---|---|---|---|
| `cjh_PlanNo11` | 方案编号 | `VARCHAR(20)` | 联合主键之一，外键，引用 `Chenjh_TrainingPlans11.cjh_PlanNo11` |
| `cjh_CourseNo11` | 课程编号 | `VARCHAR(20)` | 联合主键之一，外键，引用 `Chenjh_Courses11.cjh_CourseNo11` |
| `cjh_CourseNature11` | 课程性质 | `VARCHAR(40)` | 非空，表示公共基础课、专业核心课、选修课等 |
| `cjh_SuggestedTerm11` | 建议学期 | `VARCHAR(20)` | 保存课程建议修读学期 |
| `cjh_IsCore11` | 是否核心课 | `BOOLEAN` | 非空，默认 `FALSE`，用于标记课程是否为核心课程 |

### 10. `Chenjh_Terms11` 学期表

| 属性名 | 中文含义 | 数据类型 | 约束/用途 |
|---|---|---|---|
| `cjh_TermNo11` | 学期编号 | `VARCHAR(20)` | 主键，唯一标识一个学期 |
| `cjh_AcademicYear11` | 学年 | `VARCHAR(20)` | 非空，保存学年，如 `2024-2025` |
| `cjh_TermOrder11` | 学期号 | `INTEGER` | 非空，取值限定为 1、2 或 3 |

### 11. `Chenjh_Offerings11` 开课记录表

| 属性名 | 中文含义 | 数据类型 | 约束/用途 |
|---|---|---|---|
| `cjh_OfferingNo11` | 开课编号 | `VARCHAR(20)` | 主键，唯一标识一次开课 |
| `cjh_CourseNo11` | 课程编号 | `VARCHAR(20)` | 外键，引用 `Chenjh_Courses11.cjh_CourseNo11` |
| `cjh_TermNo11` | 学期编号 | `VARCHAR(20)` | 外键，引用 `Chenjh_Terms11.cjh_TermNo11` |
| `cjh_OpenType11` | 开课类型 | `VARCHAR(40)` | 保存必修课、选修课、公共课等类型 |
| `cjh_CapacityLimit11` | 容量上限 | `INTEGER` | 非空且大于 0，表示该开课记录可容纳学生人数 |
| `cjh_OfferingStatus11` | 开课状态 | `VARCHAR(20)` | 非空，默认“计划中”，可表示计划中、开放选课、已结束、已取消 |

### 12. `Chenjh_ClassOfferings11` 班级开课表

| 属性名 | 中文含义 | 数据类型 | 约束/用途 |
|---|---|---|---|
| `cjh_ClassNo11` | 班级编号 | `VARCHAR(20)` | 联合主键之一，外键，引用 `Chenjh_Classes11.cjh_ClassNo11` |
| `cjh_OfferingNo11` | 开课编号 | `VARCHAR(20)` | 联合主键之一，外键，引用 `Chenjh_Offerings11.cjh_OfferingNo11` |

### 13. `Chenjh_TeacherOfferings11` 教师任课表

| 属性名 | 中文含义 | 数据类型 | 约束/用途 |
|---|---|---|---|
| `cjh_Tno11` | 教师编号 | `VARCHAR(20)` | 联合主键之一，外键，引用 `Chenjh_Teachers11.cjh_Tno11` |
| `cjh_OfferingNo11` | 开课编号 | `VARCHAR(20)` | 联合主键之一，外键，引用 `Chenjh_Offerings11.cjh_OfferingNo11` |
| `cjh_TeacherRole11` | 教师角色 | `VARCHAR(40)` | 非空，默认“主讲”，表示主讲、辅导、实验等角色 |
| `cjh_WorkloadRatio11` | 工作量比例 | `NUMERIC(5,2)` | 非空，默认 100，范围为 0 到 100，用于分配教学工作量 |

### 14. `Chenjh_Schedules11` 上课安排表

| 属性名 | 中文含义 | 数据类型 | 约束/用途 |
|---|---|---|---|
| `cjh_ScheduleNo11` | 安排编号 | `VARCHAR(20)` | 主键，唯一标识一条上课安排 |
| `cjh_OfferingNo11` | 开课编号 | `VARCHAR(20)` | 外键，引用 `Chenjh_Offerings11.cjh_OfferingNo11` |
| `cjh_Weekday11` | 星期 | `INTEGER` | 非空，取值范围为 1 至 7 |
| `cjh_StartPeriod11` | 起始节次 | `INTEGER` | 非空，表示课程开始节次 |
| `cjh_EndPeriod11` | 结束节次 | `INTEGER` | 非空，必须大于等于起始节次 |
| `cjh_ClassroomNo11` | 教室编号 | `VARCHAR(40)` | 非空，保存上课教室编号 |

### 15. `Chenjh_EnrollmentGrades11` 选课成绩记录表

| 属性名 | 中文含义 | 数据类型 | 约束/用途 |
|---|---|---|---|
| `cjh_Sno11` | 学号 | `VARCHAR(20)` | 联合主键之一，外键，引用 `Chenjh_Students11.cjh_Sno11` |
| `cjh_OfferingNo11` | 开课编号 | `VARCHAR(20)` | 联合主键之一，外键，引用 `Chenjh_Offerings11.cjh_OfferingNo11` |
| `cjh_EnrollTime11` | 选课时间 | `TIMESTAMP` | 非空，默认当前时间，记录学生选课时间 |
| `cjh_Score11` | 成绩 | `NUMERIC(5,2)` | 可为空，成绩录入后取值范围为 0 至 100 |
| `cjh_GradeLevel11` | 等级成绩 | `VARCHAR(10)` | 可为空，保存优、良、中、及格、不及格等等级 |
| `cjh_InputTime11` | 成绩录入时间 | `TIMESTAMP` | 可为空，记录成绩录入时间 |
| `cjh_EnteredByTno11` | 录入教师编号 | `VARCHAR(20)` | 外键，引用 `Chenjh_Teachers11.cjh_Tno11`，表示成绩录入教师 |

## 三、主要外键关系说明

| 关系 | 实现方式 | 含义 |
|---|---|---|
| 学院 - 专业 | `Chenjh_Majors11.cjh_CollegeNo11` 外键 | 一个学院可以设置多个专业 |
| 专业 - 班级 | `Chenjh_Classes11.cjh_MajorNo11` 外键 | 一个专业可以开设多个班级 |
| 班级 - 学生 | `Chenjh_Students11.cjh_ClassNo11` 外键 | 一个班级包含多个学生 |
| 地区 - 学生 | `Chenjh_Students11.cjh_RegionNo11` 外键 | 一个地区可以对应多个学生生源 |
| 专业 - 培养方案 | `Chenjh_TrainingPlans11.cjh_MajorNo11` 外键 | 一个专业可以制定多个培养方案 |
| 培养方案 - 课程 | `Chenjh_PlanCourses11` 中间表 | 培养方案和课程为多对多关系 |
| 课程 - 开课记录 | `Chenjh_Offerings11.cjh_CourseNo11` 外键 | 一门课程可以在不同学期开设多次 |
| 学期 - 开课记录 | `Chenjh_Offerings11.cjh_TermNo11` 外键 | 一个学期可以安排多条开课记录 |
| 班级 - 开课记录 | `Chenjh_ClassOfferings11` 中间表 | 一个班级可以对应多门课，一门课也可面向多个班级 |
| 教师 - 开课记录 | `Chenjh_TeacherOfferings11` 中间表 | 一个教师可任多门课，一门课也可由多个教师承担 |
| 开课记录 - 上课安排 | `Chenjh_Schedules11.cjh_OfferingNo11` 外键 | 一条开课记录可以有多条上课安排 |
| 学生 - 选课成绩记录 | `Chenjh_EnrollmentGrades11.cjh_Sno11` 外键 | 一个学生可以产生多条选课成绩记录 |
| 开课记录 - 选课成绩记录 | `Chenjh_EnrollmentGrades11.cjh_OfferingNo11` 外键 | 一次开课可被多个学生选课 |
| 教师 - 成绩录入 | `Chenjh_EnrollmentGrades11.cjh_EnteredByTno11` 外键 | 记录成绩由哪位教师录入 |
