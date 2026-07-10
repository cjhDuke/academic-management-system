/*
  陈俊涵（Chen Jun Han）11组
  文件 05：增删改查 CRUD

  截图建议：
  1. 截 INSERT 新增教师。
  2. 截 UPDATE 修改教师电话。
  3. 截 DELETE 删除测试教师。
  4. 截 SELECT 查询结果。
*/

DELETE FROM "cjh_mis11"."Chenjh_Teachers11"
WHERE "cjh_Tno11" = 'T999';

SELECT
    "cjh_Tno11" AS "教师编号",
    "cjh_Tname11" AS "教师姓名",
    "cjh_Title11" AS "职称",
    "cjh_Phone11" AS "联系电话"
FROM "cjh_mis11"."Chenjh_Teachers11"
ORDER BY "cjh_Tno11";

INSERT INTO "cjh_mis11"."Chenjh_Teachers11"
("cjh_Tno11", "cjh_Tname11", "cjh_Sex11", "cjh_Age11", "cjh_Title11", "cjh_Phone11")
VALUES
('T999', '测试教师', '男', 35, '讲师', '13900009999');

SELECT
    "cjh_Tno11" AS "教师编号",
    "cjh_Tname11" AS "教师姓名",
    "cjh_Title11" AS "职称",
    "cjh_Phone11" AS "新增后的联系电话"
FROM "cjh_mis11"."Chenjh_Teachers11"
WHERE "cjh_Tno11" = 'T999';

UPDATE "cjh_mis11"."Chenjh_Teachers11"
SET "cjh_Phone11" = '13900008888',
    "cjh_Title11" = '副教授'
WHERE "cjh_Tno11" = 'T999';

SELECT
    "cjh_Tno11" AS "教师编号",
    "cjh_Tname11" AS "教师姓名",
    "cjh_Title11" AS "修改后的职称",
    "cjh_Phone11" AS "修改后的联系电话"
FROM "cjh_mis11"."Chenjh_Teachers11"
WHERE "cjh_Tno11" = 'T999';

DELETE FROM "cjh_mis11"."Chenjh_Teachers11"
WHERE "cjh_Tno11" = 'T999';

SELECT
    COUNT(*) AS "删除后T999记录数"
FROM "cjh_mis11"."Chenjh_Teachers11"
WHERE "cjh_Tno11" = 'T999';

SELECT
    s."cjh_Sno11" AS "学号",
    s."cjh_Sname11" AS "姓名",
    cls."cjh_ClassName11" AS "班级",
    r."cjh_RegionName11" AS "地区"
FROM "cjh_mis11"."Chenjh_Students11" s
JOIN "cjh_mis11"."Chenjh_Classes11" cls
    ON s."cjh_ClassNo11" = cls."cjh_ClassNo11"
JOIN "cjh_mis11"."Chenjh_Regions11" r
    ON s."cjh_RegionNo11" = r."cjh_RegionNo11"
ORDER BY s."cjh_Sno11"
LIMIT 20;
