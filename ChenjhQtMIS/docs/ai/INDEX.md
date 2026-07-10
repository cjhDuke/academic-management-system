# ChenjhQtMIS Codebase Map

## Application

- `src/`: Qt 6 Widgets application source. `MainWindow` owns role navigation, `AppStyle` owns global QSS, and `QueryPage` / `TablePage` render database data.
- `resources/icons.qrc`: local Lucide SVG icon bundle. `AppIcons` loads and tints these icons for light toolbars and the dark navigation rail.
- `sql/`: application account initialization and database support scripts.
- `tests/`: Qt Test coverage for roles, settings, filtering helpers, security, and database driver availability.
- `deploy-release.ps1`: assembles the Windows distribution under `dist/`.

## UI Review Demos

- Entry: `ui-demos/index.html`.
- Shared behavior and base styling: `ui-demos/shared.js`, `ui-demos/shared.css`.
- `demo-a-campus-portal.html`: top-level campus portal navigation with a wide data workspace.
- `demo-b-data-workbench.html`: grouped sidebar and dense administrative data workbench.
- `demo-c-focus-console.html`: compact icon rail with a dedicated filtering panel.

The demos are standalone review artifacts. They do not participate in the Qt build and must not be treated as the final application implementation. After the user selects a direction, migrate its layout and visual tokens into the Qt Widgets source while preserving the existing role and database flows.

## Current UI Architecture

- The production application uses scheme C: a 68px graphite icon rail, white command bar, coral primary actions, neutral workspace, compact tables, and 4-7px radii.
- Administrator navigation is grouped into overview, basic data, teaching operations, data views, grade analysis, and account/system modules. The top page selector switches pages inside the active module; command search opens a page by its Chinese title.
- Student and teacher roles use direct page icons because their page sets are small. Role filtering remains in `MainWindow`, so hidden role pages cannot be reached through command search.
- `QueryPage`, `TablePage`, and `AccountPage` use a left filter panel and a right data panel. Query filters are client-side, table filters remain database-backed, and account filters combine keyword, role, and enabled state.
- `GradeEntryPage` keeps course selection on the left and makes only the right-side `成绩` column editable. Committing a cell immediately calls `proc_Chenjh_Innov_RecordGrade11`, then reloads the row so grade level, input time, teacher, credits, and logs reflect database logic.
- openGauss procedure calls must be built with `SqlUtils::procedureCall` and escaped SQL literals. Do not use QPSQL placeholders with `CALL`; the driver converts them to an unsupported `EXECUTE (...)` statement on this database.
- `QueryPage` starts with proxy sorting disabled (`sortByColumn(-1)`) so SQL `ORDER BY` is preserved. Users can still click a header to switch ascending/descending order; the administrator student-rank query defaults to `综合排名 ASC`.
- Startup first opens the saved/default database configuration automatically. `ConnectionDialog` appears only when that attempt fails or when the user opens database settings from `LoginDialog`.
- Logout emits `MainWindow::logoutRequested` and returns to the login loop; application exit remains a separate user-menu command.

## Verification

- Run `node --check ui-demos/shared.js` after changing demo interactions.
- Open `ui-demos/index.html` locally to compare all three concepts.
- Qt production changes require the qmake Release build, `tests/release/tst_core.exe`, `deploy-release.ps1`, and a launch check from `dist/ChenjhQtMIS/ChenjhQtMIS.exe`.
- Manual role verification uses `admin/admin123`, a generated student account with `123456`, and a generated teacher account with `123456`.
- Core tests include openGauss procedure-call generation and currently expect 9 passing tests.
