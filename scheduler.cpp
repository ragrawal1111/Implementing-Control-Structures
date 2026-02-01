/*
 * Employee Schedule Manager — C++ Implementation
 * ================================================
 * Demonstrates: conditionals, loops, switch/case, branching, nested control flow.
 *
 * Features:
 *   - Collects employee names and shift preferences with priority ranking (Bonus).
 *   - Enforces: max 1 shift/day, max 5 days/week, min 2 employees/shift/day.
 *   - Detects and resolves shift conflicts (bumps to next available shift/day).
 *   - Randomly fills under-staffed shifts from eligible employees.
 *   - Prints a formatted weekly schedule.
 */

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <ctime>
#include <cstdlib>
#include <numeric>
#include <set>
#include <iomanip>
#include <sstream>
#include <limits>

using namespace std;

// ─── Constants ────────────────────────────────────────────────────────────────
const int DAYS_IN_WEEK      = 7;
const int SHIFTS_PER_DAY    = 3;   // 0=Morning, 1=Afternoon, 2=Evening
const int MAX_DAYS_PER_WEEK = 5;
const int MIN_PER_SHIFT     = 2;

const string DAY_NAMES[DAYS_IN_WEEK]   = {"Monday","Tuesday","Wednesday","Thursday","Friday","Saturday","Sunday"};
const string SHIFT_NAMES[SHIFTS_PER_DAY] = {"Morning","Afternoon","Evening"};

// ─── Data Structures ──────────────────────────────────────────────────────────

struct ShiftPreference {
    int shiftIndex;   // 0, 1, or 2
    int priority;     // 1 = highest, 3 = lowest
};

struct Employee {
    string                name;
    vector<ShiftPreference> preferences;   // up to 3 entries (one per shift), each with a priority
    int                   daysWorked;      // running total for the week
};

// schedule[day][shift] = list of employee indices assigned
vector<vector<vector<int>>> schedule;

// ─── Helpers ──────────────────────────────────────────────────────────────────

// Returns true if employee is already assigned to any shift on this day
bool isAssignedOnDay(int empIdx, int day) {
    for (int s = 0; s < SHIFTS_PER_DAY; ++s) {
        for (int idx : schedule[day][s]) {
            if (idx == empIdx) return true;
        }
    }
    return false;
}

// Returns true if employee is already in the specific shift on this day
bool isInShift(int empIdx, int day, int shift) {
    for (int idx : schedule[day][shift]) {
        if (idx == empIdx) return true;
    }
    return false;
}

// Get sorted preferences for an employee (sorted by priority ascending = highest first)
vector<ShiftPreference> getSortedPrefs(const Employee& emp) {
    vector<ShiftPreference> sorted = emp.preferences;
    sort(sorted.begin(), sorted.end(), [](const ShiftPreference& a, const ShiftPreference& b) {
        return a.priority < b.priority;
    });
    return sorted;
}

// Find the next available shift for an employee starting from (day, shift).
// Wraps around within the same day first, then moves to the next day.
// Returns {day, shift} or {-1,-1} if none found.
pair<int,int> findAlternateSlot(int empIdx, int startDay, int startShift, const vector<Employee>& employees) {
    // First: try other shifts on the same day
    for (int s = 0; s < SHIFTS_PER_DAY; ++s) {
        if (s == startShift) continue;
        if (!isAssignedOnDay(empIdx, startDay) &&
            employees[empIdx].daysWorked < MAX_DAYS_PER_WEEK &&
            (int)schedule[startDay][s].size() < 20) { // soft cap to avoid overflow
            return {startDay, s};
        }
    }
    // Then: try subsequent days
    for (int d = startDay + 1; d < DAYS_IN_WEEK; ++d) {
        vector<ShiftPreference> prefs = getSortedPrefs(employees[empIdx]);
        for (auto& pref : prefs) {
            if (!isAssignedOnDay(empIdx, d) &&
                employees[empIdx].daysWorked < MAX_DAYS_PER_WEEK) {
                return {d, pref.shiftIndex};
            }
        }
    }
    return {-1, -1};  // no slot available
}

// ─── Input ────────────────────────────────────────────────────────────────────

int safeIntInput(const string& prompt, int minVal, int maxVal) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= minVal && val <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        cout << "  [!] Please enter a number between " << minVal << " and " << maxVal << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

vector<Employee> collectEmployees() {
    vector<Employee> employees;

    cout << "\n╔══════════════════════════════════════════════════════╗\n";
    cout << "║       EMPLOYEE SCHEDULE MANAGER  —  C++ Edition        ║\n";
    cout << "╚══════════════════════════════════════════════════════╝\n\n";

    int numEmployees = safeIntInput("How many employees to schedule? (min 4): ", 4, 50);

    for (int i = 0; i < numEmployees; ++i) {
        Employee emp;
        emp.daysWorked = 0;

        cout << "\n── Employee #" << (i + 1) << " ──────────────────────────────\n";
        cout << "  Name: ";
        getline(cin, emp.name);

        // Trim leading/trailing whitespace
        while (!emp.name.empty() && emp.name.front() == ' ') emp.name.erase(emp.name.begin());
        while (!emp.name.empty() && emp.name.back()  == ' ') emp.name.pop_back();
        if (emp.name.empty()) emp.name = "Employee_" + to_string(i + 1);

        cout << "  Rank your shift preferences (1=top, 3=lowest):\n";
        cout << "    [1] Morning\n    [2] Afternoon\n    [3] Evening\n";

        set<int> usedPriorities;
        vector<ShiftPreference> prefs(3);

        for (int s = 0; s < 3; ++s) {
            int pri;
            while (true) {
                cout << "    Priority for " << SHIFT_NAMES[s] << ": ";
                if (cin >> pri && pri >= 1 && pri <= 3 && usedPriorities.find(pri) == usedPriorities.end()) {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }
                cout << "      [!] Enter an unused priority (1, 2, or 3).\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            prefs[s] = {s, pri};
            usedPriorities.insert(pri);
        }

        emp.preferences = prefs;
        employees.push_back(emp);
    }

    return employees;
}

// ─── Scheduling Engine ────────────────────────────────────────────────────────

void buildInitialSchedule(vector<Employee>& employees) {
    // Initialize empty schedule
    schedule.assign(DAYS_IN_WEEK, vector<vector<int>>(SHIFTS_PER_DAY));

    // For each employee, try to place them on days according to their top preference
    for (int e = 0; e < (int)employees.size(); ++e) {
        vector<ShiftPreference> sortedPrefs = getSortedPrefs(employees[e]);

        for (int day = 0; day < DAYS_IN_WEEK && employees[e].daysWorked < MAX_DAYS_PER_WEEK; ++day) {
            // Try each preference in priority order
            bool placed = false;
            for (auto& pref : sortedPrefs) {
                int shift = pref.shiftIndex;
                if (!isAssignedOnDay(e, day) && !isInShift(e, day, shift)) {
                    schedule[day][shift].push_back(e);
                    employees[e].daysWorked++;
                    placed = true;
                    break;   // only one shift per day — branch out
                }
            }
            // If somehow not placed (shouldn't happen on first pass), skip
            if (!placed) continue;
        }
    }
}

void resolveConflictsAndFillShifts(vector<Employee>& employees) {
    srand((unsigned int)time(nullptr));

    // Phase 1: Detect under-staffed shifts and fill them
    for (int day = 0; day < DAYS_IN_WEEK; ++day) {
        for (int shift = 0; shift < SHIFTS_PER_DAY; ++shift) {
            while ((int)schedule[day][shift].size() < MIN_PER_SHIFT) {
                // Collect eligible employees: not working that day, under 5 days
                vector<int> eligible;
                for (int e = 0; e < (int)employees.size(); ++e) {
                    if (!isAssignedOnDay(e, day) && employees[e].daysWorked < MAX_DAYS_PER_WEEK) {
                        eligible.push_back(e);
                    }
                }

                if (eligible.empty()) {
                    // No one available — print a warning and break
                    cout << "  [!] WARNING: Cannot fill " << SHIFT_NAMES[shift]
                         << " on " << DAY_NAMES[day] << " — no eligible employees remain.\n";
                    break;
                }

                // Randomly pick one from eligible
                int pick = eligible[rand() % eligible.size()];
                schedule[day][shift].push_back(pick);
                employees[pick].daysWorked++;
            }
        }
    }

    // Phase 2: Conflict detection — if any employee somehow ended up on two shifts
    // in a day (shouldn't happen with our logic, but this is the safety net / demonstration
    // of conflict-resolution control flow)
    for (int day = 0; day < DAYS_IN_WEEK; ++day) {
        set<int> seenOnDay;
        for (int shift = 0; shift < SHIFTS_PER_DAY; ++shift) {
            vector<int> kept;
            for (int e : schedule[day][shift]) {
                if (seenOnDay.count(e)) {
                    // CONFLICT: employee appears twice on this day
                    cout << "  [!] CONFLICT DETECTED: " << employees[e].name
                         << " on " << DAY_NAMES[day] << " (duplicate removed from "
                         << SHIFT_NAMES[shift] << ").\n";

                    // Try to relocate them to another day
                    auto alt = findAlternateSlot(e, day + 1, 0, employees);
                    if (alt.first != -1) {
                        schedule[alt.first][alt.second].push_back(e);
                        cout << "       → Reassigned to " << SHIFT_NAMES[alt.second]
                             << " on " << DAY_NAMES[alt.first] << ".\n";
                    } else {
                        // Decrement days since we removed them and couldn't relocate
                        employees[e].daysWorked--;
                        cout << "       → No alternate slot found; removed from schedule.\n";
                    }
                } else {
                    seenOnDay.insert(e);
                    kept.push_back(e);
                }
            }
            schedule[day][shift] = kept;
        }
    }
}

// ─── Output ───────────────────────────────────────────────────────────────────

void printSchedule(const vector<Employee>& employees) {
    // Column widths
    const int dayCol   = 14;
    const int shiftCol = 30;

    cout << "\n";
    cout << "╔══════════════════════════════════════════════════════════════════════════════════════════════════════════╗\n";
    cout << "║                                      FINAL WEEKLY SCHEDULE                                             ║\n";
    cout << "╠══════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n";

    // Header
    cout << "║";
    cout << setw(dayCol) << left << "  Day";
    for (int s = 0; s < SHIFTS_PER_DAY; ++s) {
        cout << " │ " << setw(shiftCol - 3) << left << SHIFT_NAMES[s];
    }
    cout << " ║\n";

    cout << "╠══════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n";

    // Each day
    for (int day = 0; day < DAYS_IN_WEEK; ++day) {
        // Find max employees in any shift this day (for multi-line rows)
        int maxEmps = 0;
        for (int s = 0; s < SHIFTS_PER_DAY; ++s) {
            maxEmps = max(maxEmps, (int)schedule[day][s].size());
        }
        if (maxEmps == 0) maxEmps = 1;

        for (int row = 0; row < maxEmps; ++row) {
            cout << "║";
            // Day column: only print name on first row
            if (row == 0) {
                cout << "  " << setw(dayCol - 2) << left << DAY_NAMES[day];
            } else {
                cout << setw(dayCol) << " ";
            }

            for (int s = 0; s < SHIFTS_PER_DAY; ++s) {
                cout << " │ ";
                if (row < (int)schedule[day][s].size()) {
                    cout << setw(shiftCol - 3) << left << employees[schedule[day][s][row]].name;
                } else {
                    cout << setw(shiftCol - 3) << " ";
                }
            }
            cout << " ║\n";
        }

        // Row separator
        if (day < DAYS_IN_WEEK - 1) {
            cout << "╠══════════════════════════════════════════════════════════════════════════════════════════════════════════╣\n";
        }
    }

    cout << "╚══════════════════════════════════════════════════════════════════════════════════════════════════════════╝\n";

    // Summary: days worked per employee
    cout << "\n── Employee Summary ─────────────────────────────────────────\n";
    cout << "  " << setw(24) << left << "Name" << "Days Worked\n";
    cout << "  " << string(24, '-') << "-----------\n";
    for (int e = 0; e < (int)employees.size(); ++e) {
        cout << "  " << setw(24) << left << employees[e].name << employees[e].daysWorked << " / " << MAX_DAYS_PER_WEEK << "\n";
    }
    cout << "\n";
}

// ─── Main ─────────────────────────────────────────────────────────────────────

int main() {
    vector<Employee> employees = collectEmployees();

    cout << "\n  [*] Building initial schedule based on preferences...\n";
    buildInitialSchedule(employees);

    cout << "  [*] Resolving conflicts and filling under-staffed shifts...\n";
    resolveConflictsAndFillShifts(employees);

    printSchedule(employees);

    return 0;
}
