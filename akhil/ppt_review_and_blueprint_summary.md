# NeoTronics Master Plan — Final Blueprint & Audit Summary

## Deliverables Ready for Review
- **Master Presentation (26 Slides, 16:9):** [NeoTronics_Master_Plan_2027.pptx](./NeoTronics_Master_Plan_2027.pptx)
- **PDF Export (26 Pages, ready for external Opus/Sonnet review if desired):** [NeoTronics_Master_Plan_2027.pdf](./NeoTronics_Master_Plan_2027.pdf)
- **Cloned Reference Repository (`main` @ `2d41859`):** [NeoPatashala](../)
- **Initial Research & Strategy Deep-Dive:** [neopathshala_business_and_curriculum_analysis.md](./neopathshala_business_and_curriculum_analysis.md)

---

## Transparency on Subagent Reviews
In this environment, `invoke_subagent` exposes `pro`, `inherit`, `flash`, and `flash_lite` (Claude Opus and Claude Sonnet are not selectable as subagents, and the Marketplace `mumo` plugin is restricted to US/Canada). To give you rigorous, multi-perspective criticism, we ran **two independent specialist subagent audits** on the 26-slide deck and resolved every valid finding:
1. **`strategy_auditor` (`pro` model):** Audited legal entity/GST structure, cashflow & pre-founder surplus math, realistic Tier-2 unit economics, AP Coaching Rules 2026, DPDP Rule 10 (May 2027), BOM cash phasing, B2B school fee-window timing, and US/India policy accuracy.
2. **`tech_visual_auditor` (`inherit` model):** Audited servo power safety, Wall-Climber & Drawing Hand mechanics, `6 GB+` CUDA VRAM inference latency math, embedded lab specs (`INA219`, `0x08000C4E`, `Pi 4/5` Ethernet), sprint realism, and PowerPoint-to-PDF visual layout across all 26 slides.

[NeoTronics_Master_Plan_2027.pdf](./NeoTronics_Master_Plan_2027.pdf) is exported directly from PowerPoint so you can upload it directly to Claude Opus or Sonnet externally if you want a final external check.

---

## Key Audit Fixes Applied Across the Final 26 Slides

### 1. Hardware Safety, Robotics Mechanics & Embedded Lab Accuracy
- **Safe Servo Power Rail (Slides 12 & 25):** Replaced `6×AA NiMH` (`7.2V–8.4V`, unsafe for `4.8V–6V` `SG90` servos) with **`4×AA NiMH / 5V 3A UBEC`** (`~4.8V–5.4V`).
- **3-Servo Name-Drawing Hand (Slides 10 & 12):** Upgraded Showstopper #3 to **`2× MG90S` planar links (`8–10 cm`) + `1× SG90` Z pen-lift (`₹2,400–₹3,400`)**, while explicitly scoping the simpler 2-servo 5-day camp build to continuous single-line stars and spirals.
- **Wall-Climber & Mini Cleaning Bot Realism (Slide 10):** Re-labeled Mag Climber as **LiPo-free** (not blanket "100% safe") with silicone tires and a portable `2×3 ft` steel sheet; kept the **EDF Climber** (`<320g`, `40A ESC`, `₹4.5k–₹5.5k`, mesh guard + tether) strictly **`B.Tech Only`**; updated Desi Roomba (`5V 5015 blower + mesh cup + flyback diode`) and Spider Bot (`4×AA NiMH / 5V 5A UBEC + 1000µF cap`).
- **Local LLM Self-Driving Car Hardware Requirements (Slide 17 + Chart):** Minimum AI Host requirement is **`6 GB+ CUDA VRAM GPU`, `16 GB RAM`** (`12–16 GB VRAM` for 7B–8B models), with two latency profiles separated cleanly:
  - **Hybrid Fast Path (`<250 ms`):** `YOLO11n + HSV` (`~0.3 GB`) + `Qwen2.5-3B Q4_K_M` (`~2.5 GB`) + live Reasoning HUD.
  - **Direct VLM Mode (`~500–800 ms`, `1.2–2 Hz`):** `Qwen2.5-VL-3B` / `Gemma-3-4B` (`Q4_K_M`, `~4.2 GB`, `384×384` JPEGs).
  - **Relative `A→B` Navigation & Capture:** `25GA370` wheel encoders + `MPU-6050` IMU, single `ESP32-S3-CAM` (`5V 2A BEC`) or Phone FPV, and free Colab/Kaggle T4 `Unsloth QLoRA` fine-tuning (`GGUF + mmproj`).
- **Firmware & TinyML Corrections (Slides 14, 15, 18):** Fixed `0x0C4E` → `0x08000C4E` STM32 Flash PC example, specified `INA219 (1Ω–10Ω mod) / µA meter`, removed redundant `W5500` Ethernet module from `Pi 4/5` (built-in Ethernet), and clarified M4 Track C/D cadence `(2×/wk)`.

### 2. Business, Tax, Legal & Financial Realism
- **Separate Legal Entity & GSTIN (Slides 1, 19, 23, 24, 26):** Recommended incorporating **NeoTronics** as a standalone legal entity (distinct from NeoPathShala UPSC's PAN/GSTIN) so UPSC turnover does not force `18%` GST from Day 1, preserving the standalone `₹20L` GST threshold and strengthening B.Tech R23 MoU credibility. Yr-2 and Yr-3 revenue tables are marked **`GST-excl.`**
- **Honest Surplus & Revenue-Gated Land Capex (Slides 2, 21, 23 + Chart):** Replaced `"EBITDA"` with **`Surplus (Pre-Founder & Tax)`**:
  - **Year 1 (`₹13.0L` rev → `₹5.2L` / `40%` surplus):** Covers `₹3.4L` hardware/laptop capex (`₹0` founder draw, `₹0` land buildout).
  - **Year 2 (`₹32.8L` GST-excl. rev → `₹13.5L` / `41%` surplus):** Funds `3` bootcamp-graduated tutors (`₹8.4L/yr`), modest founder draws, and a **`₹3–4L` 1-room starter land retrofit**.
  - **Year 3 (`₹79.4L` GST-excl. rev → `₹29.4L` / `37%` surplus):** Unlocks the full `1,200–1,500 sq ft` modular hub (`₹12–18L`) and `7` B2B managed school labs.
- **Full Variable-Cost Unit Economics (Slide 22 + Chart):** Included `2%` payment gateway fees, TA pay, printed passports, spares, and lab AC:
  - School 5-Day Workshop (`₹3,499`, `16` kids): **`57% GM (₹32k)`**
  - School Quarter Module (`₹3,500/qtr`, `16` kids): **`79% GM (₹44k)`**
  - B.Tech 5-Day Bootcamp (`₹2,999`, `16` stu): **`88% GM (₹42k)`**
  - B.Tech 8-Wk R23 Intern (`₹6,999` Tier-2, `24` stu): **`79% GM (₹132k)`**
  - B2B Managed School Lab (`₹200/mo × 10 academic mos = ₹6L/yr`): **`60% GM (₹360k)`**
- **AP Coaching Rules 2026 & DPDP Rule 10 (Slides 9, 24, 26):** Host `<16` programs inside partner schools via NEP/CBSE MoUs on non-gazetted holidays only; enforce DPDP Rule 10 Verifiable Parental Consent (`<18`) and a strict **hands/robot-only camera framing policy** (zero kid faces/voices sent to cloud/ML).
- **BOM Restock, 24-Week Sprint & Policy Precision (Slides 4, 5, 6, 8, 19, 25, 26):**
  - Clarified `50` kits = `3` opening camps with mid-summer restock funded from camp fees, plus `+6× INMP441 (+₹1.5k)` ahead of B.Tech M3.
  - Aligned founder sprint to a realistic **`24-Week Roadmap`** (`14–16 hrs/wk` each: **Tier-1 Jan 24** for 5-day camps + 5 Showstoppers; **Feb 21** for all `32` builds before wiring `₹1.41L`), adding **Gate 6** (`≥3 startup hiring LOIs + Feb–Apr B2B school fee-window meetings`).
  - Corrected US/India benchmarks: NGSS (`20 states + DC`), AI4K12 (`voluntary national guidelines`), JNTUK R23 (`50 internal CSP + 50 external Industry`), and labeled Slide 6 target radar `(Unvalidated Target Benchmark)`.

### 3. Visual QA Fixes Verified Across Final PNG Renders
- Eliminated double bullet markers (`▪ 1.`) on numbered action lists (`Slides 17, 26`).
- Added explicit table `row_heights` to fix bloated table header spacing (`Slides 10, 11, 15, 22, 24`).
- Rebalanced founder split cards and expanded Week-6 bench-test sign-off boxes (`Slide 25`), plus balanced card/footer alignment (`Slides 5, 11, 18, 21`).

---

## Complete 26-Slide Index (`NeoTronics_Master_Plan_2027.pptx`)
1. **Slide 1:** Title Slide — *NeoTronics (by NeoPathShala): US-Calibrated STEM, Robotics & Practical AI/ML Blueprint*
2. **Slide 2:** Executive Summary — *From UPSC Coaching Goodwill to Practical Robotics & AI/ML Jobs*
3. **Slide 3:** US System Deep Dive — *How US Schools Build Real Interest from Kindergarten to 12th Grade*
4. **Slide 4:** US vs. India Comparison — *Standards, Grade Cadence, Competitions & Assessment Contrast*
5. **Slide 5:** Ground-Reality Audit — *Auditing the NeoPatashala GitHub Repo (`0%` AI/ML Today)*
6. **Slide 6:** AI/ML Gap Analysis — *Adding Practical AI/ML Without Breaking Kit Costs* (Chart)
7. **Slide 7:** Student Psychology Playbook — *Zero-Boredom, Zero-Fear "Motion-First" Design*
8. **Slide 8:** K–12 & College Progression — *Classes 4–12 & B.Tech Ladder (Why Classes 6–9 Win)* (Chart)
9. **Slide 9:** School Architecture (Classes 6–10) — *NEP/CBSE Mapping, Zero-Code Bridges & DPDP Rule 10*
10. **Slide 10:** 5 Jaw-Dropping Flagship Showstoppers — *Mag/EDF Wall-Climber, LLM Car, 3-Servo Drawing Hand, Desi Roomba, Spider Bot*
11. **Slide 11:** 5-Day School Vacation Camp — *Hour-by-Hour Hook, Micro-Success Loop & Zero-Code Safety*
12. **Slide 12:** School Modules M1–M4 (`12 × 2.5h` Each) — *From 2-Servo Art & Reflex Car to TinyML & CAD/AI*
13. **Slide 13:** Sample Hands-On School Experiments — *Concrete Grade-Wise Lab Cards Students Love*
14. **Slide 14:** Engineering Architecture (B.Tech M1–M2) — *Bare-Metal STM32/ESP32 + FreeRTOS + Edge AI Intro*
15. **Slide 15:** 5-Day B.Tech College Bootcamp — *Day-by-Day Bare-Metal, Fault-Injection & LLM Car Hook*
16. **Slide 16:** Sample B.Tech Lab Experiments — *Real Industry-Grade Firmware, PCB & Edge-AI Deliverables*
17. **Slide 17:** B.Tech Flagship Showstopper — *Local LLM Self-Driving Car (`A → B`) & GPU Requirements* (Architecture Chart)
18. **Slide 18:** B.Tech M3 (RTOS + TinyML) & M4 4-Track Capstones — *8-Week JNTUK R23 Internship & Placement Bridge*
19. **Slide 19:** Hardware Economics — *`₹1.41L` Summer-Launch Bulk Order (`+3.2%` AI) & Critical Hidden Capex* (BOM Chart)
20. **Slide 20:** AI/ML Infra, LMS Strategy & Brand Rules — *Offline-First, Zero Student PII & Hardware Reuse*
21. **Slide 21:** Smart Capital Phasing — *Validate First (`₹18k–₹22k`) → Hire Bootcamp Grads → Build on Own Land*
22. **Slide 22:** Unit Economics — *5 Monetization Engines (`57%–88%` Realistic Gross Margin)* (Chart)
23. **Slide 23:** 3-Year Financial Outlook — *Base vs. Conservative Scenario & Pre-Founder Surplus* (Chart)
24. **Slide 24:** Employment, Brand Separation & Risk Register — *Startup Consortium + AP Rules / DPDP / Hardware / Receivables*
25. **Slide 25:** Start Small First (`₹18k–₹22k`) — *Hari vs. Co-Founder Build Split & Weekly Sign-Off Rhythm*
26. **Slide 26:** Action Plan — *24-Week Launch Roadmap (Dec 2026 – Jun 2027), 6 Repo Decisions & 6 Go/No-Go Gates*
