# Algorithm Analysis Group Project — Greedy Algorithms & Dynamic Programming

## Folder Structure
- `src/` — Standard C++17 implementations of all 4 algorithms:
  - `prims.cpp` (Greedy 1: Prim's Algorithm)
  - `kruskals.cpp` (Greedy 2: Kruskal's Algorithm with Union-Find)
  - `coin_change.cpp` (DP 1: Making Money Change + Greedy comparison)
  - `fibonacci.cpp` (DP 2: Fibonacci Tabulation, Space-Optimized & Naive Recursion benchmark)
- `bin/` — Pre-compiled Windows executables (`prims.exe`, `kruskals.exe`, `coin_change.exe`, `fibonacci.exe`)
- `output/` — Captured text outputs & high-DPI terminal screenshots embedded in the report/slides
- `demo/interactive_visualizer.html` — **Bonus** interactive HTML5/SVG algorithm visualizer (open in Chrome/Edge)
- `docs/` — Editable HTML sources and PDF build scripts (`build_report.js`, `build_slides.js`)
- `G1_Report.pdf` — Ready-to-submit Report PDF (all 7 required sections)
- `G1_Slides.pdf` — Ready-to-submit 21-slide Presentation PDF
- `VIDEO_PRESENTATION_SCRIPT.md` — 12-minute speaking script split across 4 group members
- `build_and_run.bat` — Recompiles and runs all 4 C++ programs

## Before Submitting to ULearn
1. **Edit your Group Number, Member Names, Matric Numbers, and Video Link:**
   - Open `docs/build_report.js` and `docs/build_slides.js`
   - Replace `G1`, `[Member 1 Full Name]`, `[Matric No. 1]`, etc., and `[PASTE YOUR PUBLIC/UNLISTED VIDEO LINK HERE BEFORE SUBMITTING TO ULEARN]`
   - Re-run:
     ```powershell
     node docs\build_report.js
     node docs\build_slides.js
     ```
   - Rename `G1_Report.pdf` and `G1_Slides.pdf` to match your group number (e.g., `G3_Report.pdf`, `G3_Slides.pdf`).
2. **Record your 10–15 minute video** following `VIDEO_PRESENTATION_SCRIPT.md` (with faces visible + running the `.exe` programs live + showing `demo/interactive_visualizer.html`).
3. **Upload video** to YouTube (Unlisted) or Google Drive (Anyone with link can view), paste the link on the Report cover page (rebuild PDF) and in the ULearn submission text, and upload both PDFs before **27 December 2026, 11:59 p.m.**
