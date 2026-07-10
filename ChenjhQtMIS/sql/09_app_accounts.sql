/*
  Qt 应用账号表补充脚本。
  本脚本只新增应用登录表，不重建 ChenjhMIS11，不修改原有 15 张基础表和创新点对象。
*/

CREATE TABLE IF NOT EXISTS "cjh_mis11"."Chenjh_UserAccounts11" (
    "cjh_Username11"     VARCHAR(60) NOT NULL,
    "cjh_PasswordHash11" VARCHAR(64) NOT NULL,
    "cjh_Role11"         VARCHAR(20) NOT NULL,
    "cjh_Sno11"          VARCHAR(20),
    "cjh_Tno11"          VARCHAR(20),
    "cjh_IsEnabled11"    BOOLEAN NOT NULL DEFAULT TRUE,
    "cjh_CreatedAt11"    TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    CONSTRAINT "pk_Chenjh_UserAccounts11" PRIMARY KEY ("cjh_Username11"),
    CONSTRAINT "ck_Chenjh_UserAccounts_Role11" CHECK ("cjh_Role11" IN ('ADMIN', 'TEACHER', 'STUDENT')),
    CONSTRAINT "fk_Chenjh_UserAccounts_Students11"
        FOREIGN KEY ("cjh_Sno11")
        REFERENCES "cjh_mis11"."Chenjh_Students11" ("cjh_Sno11"),
    CONSTRAINT "fk_Chenjh_UserAccounts_Teachers11"
        FOREIGN KEY ("cjh_Tno11")
        REFERENCES "cjh_mis11"."Chenjh_Teachers11" ("cjh_Tno11")
);

/* admin / admin123 */
INSERT INTO "cjh_mis11"."Chenjh_UserAccounts11"
("cjh_Username11", "cjh_PasswordHash11", "cjh_Role11")
SELECT
    'admin',
    '240be518fabd2724ddb6f04eeb1da5967448d7e831c08c8fa822809f74c720a9',
    'ADMIN'
WHERE NOT EXISTS (
    SELECT 1 FROM "cjh_mis11"."Chenjh_UserAccounts11"
    WHERE "cjh_Username11" = 'admin'
);

/* 学生默认：学号 / 123456 */
INSERT INTO "cjh_mis11"."Chenjh_UserAccounts11"
("cjh_Username11", "cjh_PasswordHash11", "cjh_Role11", "cjh_Sno11")
SELECT
    s."cjh_Sno11",
    '8d969eef6ecad3c29a3a629280e686cf0c3f5d5a86aff3ca12020c923adc6c92',
    'STUDENT',
    s."cjh_Sno11"
FROM "cjh_mis11"."Chenjh_Students11" s
WHERE NOT EXISTS (
    SELECT 1 FROM "cjh_mis11"."Chenjh_UserAccounts11" u
    WHERE u."cjh_Username11" = s."cjh_Sno11"
);

/* 教师默认：教师编号 / 123456 */
INSERT INTO "cjh_mis11"."Chenjh_UserAccounts11"
("cjh_Username11", "cjh_PasswordHash11", "cjh_Role11", "cjh_Tno11")
SELECT
    t."cjh_Tno11",
    '8d969eef6ecad3c29a3a629280e686cf0c3f5d5a86aff3ca12020c923adc6c92',
    'TEACHER',
    t."cjh_Tno11"
FROM "cjh_mis11"."Chenjh_Teachers11" t
WHERE NOT EXISTS (
    SELECT 1 FROM "cjh_mis11"."Chenjh_UserAccounts11" u
    WHERE u."cjh_Username11" = t."cjh_Tno11"
);

