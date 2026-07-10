# ChenjhQtMIS Codebase Map

## Application

- `src/`: Qt 6 Widgets application source. `MainWindow` owns role navigation, `AppStyle` owns global QSS, and `QueryPage` / `TablePage` render database data.
- `resources/icons.qrc`: local Lucide SVG icon bundle. `AppIcons` loads and tints these icons for light toolbars and the dark navigation rail.
- `sql/`: application account initialization and database support scripts.
- `deploy-release.ps1`: assembles the Windows distribution under `dist/`.
- `dist/ChenjhQtMIS/`: the only retained Windows distribution. Its DLLs and plugin subdirectories are runtime dependencies and must stay beside the EXE.

## Current UI Architecture

- The production application uses scheme C: a 68px graphite icon rail, white command bar, coral primary actions, neutral workspace, compact tables, and 4-7px radii.
- Administrator navigation is grouped into overview, basic data, teaching operations, data views, grade analysis, and account/system modules. The top page selector switches pages inside the active module; command search opens a page by its Chinese title.
- Student and teacher roles use direct page icons because their page sets are small. Role filtering remains in `MainWindow`, so hidden role pages cannot be reached through command search.
- `QueryPage`, `TablePage`, and `AccountPage` use a left filter panel and a right data panel. Query filters are client-side, table filters remain database-backed, and account filters combine keyword, role, and enabled state.
- Administrator data views include the requirement-mandated region student count (`Chenjh_Regions11` left joined to `Chenjh_Students11`, ordered by count descending). Both administrators and students have a yearly grade aggregation based on `Chenjh_V_GradeAnalysis11`; the student query is restricted to the logged-in student number. Grade change logs and persisted course statistics use explicit Chinese SQL aliases; do not replace these projections with `SELECT *`, or internal column names will leak into the UI.
- `GradeEntryPage` keeps course selection on the left and makes only the right-side `成绩` column editable. Committing a cell immediately calls `proc_Chenjh_Innov_RecordGrade11`, then reloads the row so grade level, input time, teacher, credits, and logs reflect database logic.
- openGauss procedure calls must be built with `SqlUtils::procedureCall` and escaped SQL literals. Do not use QPSQL placeholders with `CALL`; the driver converts them to an unsupported `EXECUTE (...)` statement on this database.
- `QueryPage` starts with proxy sorting disabled (`sortByColumn(-1)`) so SQL `ORDER BY` is preserved. Users can still click a header to switch ascending/descending order; the administrator student-rank query defaults to `综合排名 ASC`.
- Startup first opens the saved/default database configuration automatically. `ConnectionDialog` appears only when that attempt fails or when the user opens database settings from `LoginDialog`.
- Logout emits `MainWindow::logoutRequested` and returns to the login loop; application exit remains a separate user-menu command.

## Verification

- Qt production changes require the qmake Release build, `deploy-release.ps1`, and a launch check from `dist/ChenjhQtMIS/ChenjhQtMIS.exe`.
- Manual role verification uses `admin/admin123`, a generated student account with `123456`, and a generated teacher account with `123456`.
- Build directories, generated Makefiles, the retired UI review demos, and the standalone Qt test project are intentionally not retained in the cleaned course-design source tree.
