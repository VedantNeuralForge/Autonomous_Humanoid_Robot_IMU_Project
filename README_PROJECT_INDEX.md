# Autonomous Humanoid Robot — 3-Axis Smart IMU & Servo Control Archive

**Institution:** Centre for Artificial Intelligence, MITS (Deemed to be University), Gwalior  
**Team:** Prashant Kushwaha (`BTAI26O1091`), Vedant Ramje (`BTAI26O1148`), Priyanshu Gour (`BTAI26O1093`)  
**Mentor:** Dr. Tej Singh | **Academic Session:** July–Dec 2026

---

## 📁 Folder Map (Everything in One Place)

| Folder / File | Purpose & Format |
| :--- | :--- |
| **`01_Arduino_Code\Smart_3Axis_IMU_Gimbal\Smart_3Axis_IMU_Gimbal.ino`** | **Latest Final 3-Axis Arduino Code** (`Pins 9, 10, 11`, `±25°`, instant `(0,0,0)` origin lock, `1.5s` auto-return to `90°`, `4 Hz` serial output @ `115200` baud). Double-click to open directly in Arduino IDE. |
| **`02_Project_Report\Project_Report_MITS_SDMS.pdf`** | **Ready-to-Submit 15-Page MITS SDMS PDF Report** (with MITS seal, team details, Dr. Tej Singh, Chapters 1–9, and all 3 cleaned student signatures). |
| **`02_Project_Report\Project_Report_MITS_SDMS.html`** | Editable HTML source of the 15-page report. |
| **`02_Project_Report\SDMS_Portal_Copy_Paste_Answers.txt`** | All 23 SDMS online form answers (`1.1`–`8.1`) formatted within portal word limits in human-written style. |
| **`02_Project_Report\Project_Report_Detailed_Markdown.md`** | Technical project documentation in Markdown. |
| **`03_Expo_Presentation_PPT\Interactive_Expo_Presentation.html`** | **Interactive 6-Slide Expo PPT** (100% offline: animated hierarchy, PWM oscilloscope, 3-axis interactive schematic, zero-tare lab, independent 3D gimbal simulator, Viva Q&A). Open in Chrome & press `F11`. |
| **`03_Expo_Presentation_PPT\Viva_Coding_QA_CheatSheet.md`** | Short plain-English + detailed technical answers for external examiner Viva questions. |
| **`04_A2_Poster\A2_Landscape_3D_Poster_MITS.pdf`** | **ISO A2 Landscape 3D Expo Poster PDF** (`594mm × 420mm`) featuring custom 3D humanoid gimbal render, wiring schematic, and transfer curve. |
| **`04_A2_Poster\A2_Landscape_3D_Poster_MITS.png`** | **High-Resolution PNG Image** of the 3D A2 Landscape poster. |
| **`04_A2_Poster\A2_Landscape_3D_Poster_MITS.html`** | Editable HTML source of the 3D A2 Landscape poster. |
| **`04_A2_Poster\A2_Showcase_Poster_MITS.pdf`** | **Exact ISO A2 Portrait Print-Ready Expo Poster PDF** (`420mm × 594mm`) with MITS Gwalior banner, team info, external 5V wiring, register map, and ±25° response curve. |
| **`04_A2_Poster\A2_Showcase_Poster_MITS.png`** | **High-Resolution PNG Image** of the A2 poster for easy previewing/printing. |
| **`04_A2_Poster\A2_Showcase_Poster_MITS.html`** | Editable HTML source of the A2 poster. |
| **`04_A3_Poster\A3_Showcase_Poster_MITS.pdf`** | **Exact ISO A3 Print-Ready Poster PDF** (`297mm × 420mm`) with MITS Gwalior header banner and zero animations. |
| **`04_A3_Poster\A3_Showcase_Poster_MITS.png`** | **High-Resolution PNG Image** of the A3 poster for easy viewing/sharing. |
| **`04_A3_Poster\A3_Showcase_Poster_MITS.html`** | Editable HTML source of the A3 poster. |
| **`05_Assets_And_Context\PROJECT_MASTER_CONTEXT.md`** | Complete compressed technical specification (paste into any future AI chat to resume instantly). |
| **`05_Assets_And_Context\*.png`** | Clean MITS banner, cropped circular seal, and transparent PNG signatures (`Prashant`, `Vedant`, `Priyanshu`). |

---

## 💻 Localhost Command (Optional, to run PPT/Poster via HTTP)
Run in PowerShell or Command Prompt:
```powershell
python -m http.server 8000 -d "D:\Autonomous_Humanoid_Robot_IMU_Project"
```
Then open in Chrome:
* PPT: `http://localhost:8000/03_Expo_Presentation_PPT/Interactive_Expo_Presentation.html`
* Poster: `http://localhost:8000/04_A3_Poster/A3_Showcase_Poster_MITS.html`
* Report: `http://localhost:8000/02_Project_Report/Project_Report_MITS_SDMS.html`
