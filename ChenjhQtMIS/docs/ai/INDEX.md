# ChenjhQtMIS Codebase Map

## Application

- `src/`: Qt 6 Widgets application source. `MainWindow` owns role navigation, `AppStyle` owns global QSS, and `QueryPage` / `TablePage` render database data.
- `CourseSelectionPage` owns student term-based enrollment/drop operations; `StudentProfilePage` is the only student self-edit surface and only writes phone/address.
- `GradeEntryPage` owns teacher scoring, ranking and grade submission; `GradeSubmissionPage` is the administrator-only reopen surface.
- `resources/icons.qrc`: local Lucide SVG icon bundle. `AppIcons` loads and tints these icons for light toolbars and the dark navigation rail.
- `sql/`: application account initialization and database support scripts.
- `deploy-release.ps1`: assembles the Windows distribution under `dist/`.
- `dist/ChenjhQtMIS/`: the only retained Windows distribution. Its DLLs and plugin subdirectories are runtime dependencies and must stay beside the EXE.

## Current UI Architecture

- The production application uses scheme C: a 68px graphite icon rail, white command bar, coral primary actions, neutral workspace, compact tables, and 4-7px radii.
- Administrator navigation is grouped into overview, basic data, teaching operations, data views, grade analysis, and account/system modules. The top page selector switches pages inside the active module; command search opens a page by its Chinese title.
- Student and teacher roles use direct page icons because their page sets are small. Role filtering remains in `MainWindow`, so hidden role pages cannot be reached through command search.
- `QueryPage`, `TablePage`, and `AccountPage` use a left filter panel and a right data panel. Query filters are client-side, table filters remain database-backed, and account filters combine keyword, role, and enabled state.
- `TablePage` renders foreign keys in teaching-operation tables as `编号｜中文名称` combo boxes while preserving raw codes in the database. Offering/open-type/teacher-role/weekday fields use constrained choices; grade submission metadata and derived grade fields are read-only in generic maintenance pages.
- Administrator data views include the requirement-mandated region student count (`Chenjh_Regions11` left joined to `Chenjh_Students11`, ordered by count descending). Both administrators and students have a yearly grade aggregation based on `Chenjh_V_GradeAnalysis11`; the student query is restricted to the logged-in student number. Grade change logs and persisted course statistics use explicit Chinese SQL aliases; do not replace these projections with `SELECT *`, or internal column names will leak into the UI.
- `GradeEntryPage` keeps course selection on the left and makes only the right-side `成绩` column editable. The score column uses a fixed 120px width so its spin-box editor remains readable. Committing a cell immediately calls `proc_Chenjh_Innov_RecordGrade11`, then reloads the row so grade level, input time, teacher, credits, and logs reflect database logic.
- Grade editing is controlled by `Chenjh_Offerings11.cjh_GradeStatus11`: teachers submit only after all scores exist, submitted offerings are read-only, and only an enabled administrator can call the reopen procedure.
- Student enrollment reuses `Chenjh_EnrollmentGrades11`; a null score means selected but not graded. Enrollment/drop rules live in database procedures and must not be duplicated as client-only validation.
- `CourseSelectionPage` defaults to the newest term containing an open course eligible for the current student, not simply the newest term record. An empty available list explains how many open courses are already selected or excluded by class association.
- The live V2026 migration removed the two base grade/credit triggers. Keep only `trg_Chenjh_Innov_SetGrade11`, `trg_Chenjh_Innov_UpdateCredits11`, and `trg_Chenjh_Innov_GradeLog11`.
- openGauss procedure calls must be built with `SqlUtils::procedureCall` and escaped SQL literals. Do not use QPSQL placeholders with `CALL`; the driver converts them to an unsupported `EXECUTE (...)` statement on this database.
- `QueryPage` starts with proxy sorting disabled (`sortByColumn(-1)`) so SQL `ORDER BY` is preserved. Users can still click a header to switch ascending/descending order; the administrator student-rank query defaults to `综合排名 ASC`.
- Startup first opens the saved/default database configuration automatically. `ConnectionDialog` appears only when that attempt fails or when the user opens database settings from `LoginDialog`.
- Logout emits `MainWindow::logoutRequested` and returns to the login loop; application exit remains a separate user-menu command.

## Verification

- Qt production changes require the qmake Release build, `deploy-release.ps1`, and a launch check from `dist/ChenjhQtMIS/ChenjhQtMIS.exe`.
- Use `sql/10_verify.sql` for the retained read-only database acceptance check; development-only automated test projects and generated test binaries are not part of the final handoff.
- Manual role verification uses `admin/admin123`, a generated student account with `123456`, and a generated teacher account with `123456`.
- Build directories, generated Makefiles, test projects/binaries, and retired UI review artifacts are not retained in the final handoff. Recreate build outputs from `ChenjhQtMIS.pro` when future source changes require rebuilding.
