# Employee Schedule Manager
**Assignment 4 — Control Structures in Multiple Languages**

Two fully independent implementations of an employee weekly schedule manager, written in **C++** (command-line) and **JavaScript** (single-file GUI). Both enforce identical business rules and demonstrate conditionals, loops, switch/branching, nested control flow, and conflict resolution.

---

## Table of Contents
1. [Project Structure](#project-structure)
2. [Business Rules](#business-rules)
3. [C++ Implementation](#c-implementation)
4. [JavaScript Implementation](#javascript-implementation)
5. [Bonus Feature — Priority Ranking](#bonus-feature--priority-ranking)
6. [Control Structures Demonstrated](#control-structures-demonstrated)
7. [Design Decisions & Language Contrast](#design-decisions--language-contrast)

---

## Project Structure

```
employee-schedule-manager/
├── cpp/
│   └── scheduler.cpp          # Full C++ CLI application
├── js/
│   └── scheduler.html         # Full JS GUI (single HTML file, no dependencies)
└── README.md                  # This file
```

---

## Business Rules

Both implementations enforce the same constraints:

| Rule | Detail |
|---|---|
| One shift per day | An employee cannot be assigned to more than one shift on any given day. |
| Max 5 days/week | No employee works more than 5 days in the 7-day week. |
| Min 2 per shift | Every shift on every day must have at least 2 employees. If fewer are available after initial placement, the app randomly assigns eligible employees to fill gaps. |
| Conflict resolution | If an employee's preferred shift is full or a scheduling conflict is detected, the employee is reassigned to another available shift on the same day, or bumped to the next available day. |
| Priority ranking (Bonus) | Employees rank all three shifts (Morning, Afternoon, Evening) with priorities 1–3. The scheduler honors top preferences first during initial placement. |

---

## C++ Implementation

### Requirements
- A C++ compiler supporting C++17 (e.g., `g++`, `clang++`, MSVC 2019+).

### How to Compile

```bash
cd cpp
g++ -std=c++17 -o scheduler scheduler.cpp
```

### How to Run

```bash
./scheduler
```
On Windows (if compiled with MinGW):
```bash
.\scheduler.exe
```

### Usage Flow
1. Enter the number of employees (minimum 4).
2. For each employee, enter their name, then rank each of the three shifts with a unique priority (1, 2, or 3). Each number must be used exactly once.
3. The application automatically builds the schedule, resolves conflicts, fills under-staffed shifts, and prints the formatted weekly table.

### Key Points
- Input validation loops re-prompt on bad input (non-numeric, out-of-range, duplicate priorities).
- The schedule table uses box-drawing characters for a clean terminal display.
- Warnings are printed to stdout when a shift cannot be filled (e.g., all employees have hit their 5-day cap).

---

## JavaScript Implementation

### Requirements
- Any modern web browser (Chrome, Firefox, Safari, Edge). **No server or build step required.**

### How to Run
Simply open `js/scheduler.html` in a browser by double-clicking it or dragging it into a browser window.

### Usage Flow
1. **Add Employees** — Type a name, set the three shift priority dropdowns (each must be a unique value 1–3), and click **+ Add Employee**. Repeat for at least 4 employees.
2. **Generate Schedule** — Click **⚡ Generate Schedule**. The app runs the full scheduling engine and displays the weekly table below.
3. **Review** — The schedule table color-codes shifts (blue = Morning, amber = Afternoon, purple = Evening). Any shift with fewer than 2 employees is flagged with an ⚠ warning. An employee summary card grid shows days worked.
4. **Reset** — Click **↺ Reset Everything** to clear all data and start over.

### Key Points
- The entire application is a single `.html` file with embedded CSS and JavaScript — no frameworks, no npm, no bundler.
- The GUI validates that priorities are a permutation of {1, 2, 3} before adding an employee.
- The scheduling logic mirrors the C++ version exactly, making the two implementations directly comparable.
- A scrollable log panel shows every decision the scheduler makes (placements, conflicts, reassignments).

---

## Bonus Feature — Priority Ranking

Both implementations include the optional priority-ranking bonus:

- **Input:** Each employee assigns a priority of 1 (top choice), 2, or 3 (lowest) to each of the three shifts. All three values must be used.
- **Scheduling:** During initial placement, employees are assigned to their **highest-priority available shift** on each day. The sorted preference list drives the inner loop of the placement algorithm.
- **Conflict fallback:** When a conflict forces reassignment, the alternate slot search also respects the employee's preference order — it tries their #1 shift first on the next available day, then #2, then #3.

---

## Control Structures Demonstrated

| Structure | Where It Appears |
|---|---|
| **`for` loops** | Iterating over days, shifts, employees, and preference lists in both languages. |
| **`while` loops** | Input validation re-prompt loops (C++); shift-filling loops that repeat until `MIN_PER_SHIFT` is met (both). |
| **`if / else if / else`** | Placement eligibility checks, conflict detection, warning conditions, and UI state rendering. |
| **`switch` / ternary** | Shift-class mapping in JS rendering; priority validation branching. |
| **`break` / `continue`** | Breaking out of the preference loop after a successful placement (one shift per day); continuing to the next day when an employee is already assigned. |
| **Nested loops** | The core scheduling engine: `for day → for employee → for preference → place or skip`. |
| **Early return / guard clauses** | Input validation functions in both languages return early on invalid input. |
| **Random selection** | `rand()` (C++) and `Math.random()` (JS) used to randomly fill under-staffed shifts from the eligible pool. |

---

## Design Decisions & Language Contrast

| Aspect | C++ | JavaScript |
|---|---|---|
| **Paradigm** | Compiled, statically typed, manual memory layout. | Interpreted, dynamically typed, garbage-collected. |
| **I/O Model** | Terminal stdin/stdout with formatted box-drawing output. | Single-page GUI with live DOM updates; no page reloads. |
| **Data Structures** | `struct` for Employee/ShiftPreference; nested `vector<vector<vector<int>>>` for the schedule grid. | Plain objects and nested arrays; state held in module-scoped variables. |
| **Error Handling** | Input validation via `while(true)` loops with `cin.clear()` / `cin.ignore()`. | DOM-driven validation with log messages; no exceptions needed for this scope. |
| **Random Fill** | `srand` + `rand` seeded on current time. | `Math.random()` (no seeding required). |
| **GUI** | N/A — console only. | Full interactive GUI with color-coded schedule, animated employee cards, and a decision log. |

The two languages were chosen to maximize contrast: C++ forces explicit control over types, memory, and I/O formatting, while JavaScript enables rapid GUI development in a single file with no tooling. The scheduling *logic* is identical, making the structural and syntactic differences between the languages clearly visible.
