# NeoPathShala Robotics

A hands-on STEM maker lab in Rajahmundry for **school students (classes 8–10)** and **B.Tech students (2nd–3rd year)**.

Every pathway follows the same order. First **we plan and prepare** (Dec 2026 – Mar 2027). Then we run a **5-session workshop** that builds trust. Then students join a **one-year course** of four 3-month modules, each ending in a showcase.

> New here? Read this page, then follow the [reading order](#reading-order). A printable version of this guide is [00 START HERE.pdf](00%20START%20HERE.pdf).

## Roadmap

```mermaid
flowchart LR
    P["<b>01 The Plan</b><br/>Prep Dec 2026 – Mar 2027<br/>kits · money · calendar"]
    P --> SW
    P --> CW
    subgraph S["02 Schools · classes 8–10"]
        SW["<b>Inventor's Week</b><br/>5 mornings · 5 builds<br/>take-home kit · Apr–May 2027"] --> SC["<b>Full course</b><br/>M1 Inventor → M2 Robotics<br/>→ M3 IoT → M4 Innovator<br/>Jun 2027 – May 2028"] --> SS["Showcases +<br/>competitions"]
    end
    subgraph C["03 Colleges · B.Tech"]
        CW["<b>Under the Hood</b><br/>5-day embedded bootcamp<br/>Apr–Jun 2027"] --> CC["<b>Full course</b><br/>M1 Bare-metal → M2 Protocols<br/>→ M3 RTOS → M4 Capstone<br/>Jul 2027 – May 2028"] --> CI["8-week<br/>internship"]
    end
    L["04 Running the Lab<br/>checklists · kits · slides"] -.supports.-> S
    L -.supports.-> C
```

| At a glance | |
|---|---|
| Take-home Inventor Kit per school student | **₹1,191** (cap ₹1,500) |
| Cash for the February 2027 bulk kit order | **≈ ₹1.37 lakh** |
| First paid school workshops | **April 2027**, after board and annual exams |

## Reading order

| # | Document | Why read it | Time |
|---|---|---|---|
| 1 | This README (or [00 START HERE.pdf](00%20START%20HERE.pdf)) | What each document is and how they connect | 5 min |
| 2 | [1.2 Course Overview](01%20The%20Plan/1.2%20Course%20Overview%20-%20Schools%20and%20Colleges.pdf) | The whole venture on 10 illustrated pages. Best first read for anyone new | 10 min |
| 3 | [1.1 Master Plan 2027](01%20The%20Plan/1.1%20Master%20Plan%202027.pdf) | The rulebook. Start with sections 1, 2 and 9 (summary, prep timeline, founder decisions); section 5 has every cost. **If another document disagrees, this one wins** | 30 min |
| 4 | **Schools lane:** [2.1 Parent Brochure](02%20Schools%20-%20Classes%208%20to%2010/2.1%20Parent%20Brochure%20-%20Inventors%20Week.pdf) → [2.2 Session Plans](02%20Schools%20-%20Classes%208%20to%2010/2.2%20Workshop%20Session%20Plans%20-%20Inventors%20Week.pdf) → [2.3 Slide Scripts](02%20Schools%20-%20Classes%208%20to%2010/2.3%20Workshop%20Slide%20Scripts%20-%20Inventors%20Week.pdf) → [2.4 Full Course](02%20Schools%20-%20Classes%208%20to%2010/2.4%20Full%20Course%20-%20School%20Modules%20M1%20to%20M4.pdf) | What parents see → how the 5 sessions run → what we say on each slide → what students learn next | 2–3 h |
| 5 | **Colleges lane:** [3.1 Bootcamp Brochure](03%20Colleges%20-%20BTech/3.1%20Bootcamp%20Brochure%20-%20Under%20the%20Hood.pdf) → [3.2 Session Plans](03%20Colleges%20-%20BTech/3.2%20Workshop%20Session%20Plans%20-%20Under%20the%20Hood.pdf) → [3.3 Slide Scripts](03%20Colleges%20-%20BTech/3.3%20Workshop%20Slide%20Scripts%20-%20Under%20the%20Hood.pdf) → [3.4 Full Course](03%20Colleges%20-%20BTech/3.4%20Full%20Course%20-%20Engineering%20Modules%20M1%20to%20M4.pdf) | What students and HoDs see → the 5 days → slide scripts → the four engineering modules and the internship | 2–3 h |
| 6 | [4.1 Setup Checklists](04%20Running%20the%20Lab/4.1%20Setup%20Checklists%20-%20Both%20Workshops.pdf) → [4.2 Kits and Price List](04%20Running%20the%20Lab/4.2%20Kits%20and%20Price%20List.pdf) → [4.3 Slide Outlines](04%20Running%20the%20Lab/4.3%20Slide%20Outlines%20-%20All%2010%20Sessions.pdf) | Read before buying anything or running a dry run | 1 h |
| 7 | [1.3 Pathway and Calendar](01%20The%20Plan/1.3%20Pathway%20and%20Calendar%202027-28.pdf) | Month-by-month 2027–28 calendar with sources | 20 min |
| 8 | [2.5 Arduino Code](02%20Schools%20-%20Classes%208%20to%2010/2.5%20Arduino%20Code) · [3.5 Firmware Code](03%20Colleges%20-%20BTech/3.5%20Firmware%20Code) | Starter code for every build, for the January dry runs | – |

## Short paths

| If you need to… | Read |
|---|---|
| Get a first look (15 min) | This README → 1.2 Course Overview → 2.1 Parent Brochure → 3.1 Bootcamp Brochure |
| Meet a school principal | 1.2 Course Overview (cards 3–5, 10) → 2.1 Parent Brochure (leave a printed copy) |
| Meet a college HoD or TPO | 1.2 Course Overview (cards 6–7) → 3.1 Bootcamp Brochure (card 7: R23 fit) |
| Order kits | 1.1 Master Plan §5 → 4.2 Kits and Price List → 1.1 Master Plan §8 (checks before buying) |
| Teach the school workshop | 2.2 Session Plans → 2.3 Slide Scripts → 4.1 Setup Checklists → 2.5 Arduino Code |
| Teach the engineering bootcamp | 3.2 Session Plans → 3.3 Slide Scripts → 4.1 Setup Checklists → 3.5 Firmware Code |

## Folder map

```
01 The Plan/
   1.1 Master Plan 2027.pdf                      the rulebook: timeline, workshops, kits and money, course, pricing, risks, decisions
   1.2 Course Overview - Schools and Colleges.pdf  10 illustrated pages, for founders and partners
   1.3 Pathway and Calendar 2027-28.pdf          month-by-month calendar with sources
02 Schools - Classes 8 to 10/
   2.1 Parent Brochure - Inventors Week.pdf      illustrated, for parents (placeholders to fill)
   2.2 Workshop Session Plans - Inventors Week.pdf
   2.3 Workshop Slide Scripts - Inventors Week.pdf
   2.4 Full Course - School Modules M1 to M4.pdf
   2.5 Arduino Code/                             13 sketches: 5 builds, warm-ups, home missions, kit check
03 Colleges - BTech/
   3.1 Bootcamp Brochure - Under the Hood.pdf    illustrated, for students and HoDs (placeholders to fill)
   3.2 Workshop Session Plans - Under the Hood.pdf  includes the 8-week internship plan
   3.3 Workshop Slide Scripts - Under the Hood.pdf
   3.4 Full Course - Engineering Modules M1 to M4.pdf
   3.5 Firmware Code/                            6 PlatformIO projects (STM32F411 Black Pill, ESP32)
04 Running the Lab/
   4.1 Setup Checklists - Both Workshops.pdf
   4.2 Kits and Price List.pdf                   every part, price, supplier link, check date
   4.3 Slide Outlines - All 10 Sessions.pdf
05 Archive/                                      superseded or raw files; do not work from these
```

## How the documents connect

- **One rulebook.** 1.1 Master Plan settles every number and decision; the rest is the detail behind it. Each converted document opens with a box listing what the Master Plan has since settled.
- **Outside vs inside.** Brochures (1.2, 2.1, 3.1) are for parents, principals, students and HoDs. Session plans, slide scripts, checklists and code are for the instructors.
- **Workshop → course.** The last session of each workshop invites students into Module 1 (2.4 or 3.4).
- **Plan → order → dry run → launch.** 1.1 timeline → order from 4.2 → dry runs with 4.1 and the code → first batch in April 2027.

## Still open

- **Code is untested.** Every sketch and project was checked by reading only. Compiling and running it on real boards in the January 2027 dry runs is mandatory.
- **Prices are snapshots** from 10–11 Dec 2026, many from cached supplier pages. Re-check them before ordering.
- **Dates are tentative** until the AP 2027-28 school calendar and the college calendars are published.
- **Brochures have placeholders:** [fee], [dates], [venue], [phone], [email].
- **Six founder decisions** are waiting in 1.1 Master Plan, section 9.
- **Fees are proposals** to test with the first families, not final prices.
