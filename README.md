# Smart University Exam Scheduling System

A command-line tool, written in C++17, that builds a conflict-free final exam timetable. Exams are
vertices of a graph, two exams are connected when at least one student sits both, and a greedy
graph colouring gives each exam a time slot. Exams with the same colour can run at the same time.

Group members: Mohamad Amin Al Hajj, Nazha Al Rajab, Omar Dana.

## Build and run

Requirements: a C++17 compiler (g++ or clang++) and `make`. The JSON library
([nlohmann/json](https://github.com/nlohmann/json), single header, MIT) is already in
`third_party/nlohmann/`.

```
make          # builds ./exams
./exams       # run from the project root, it reads and writes ./data
make re       # clean rebuild
```

Warnings are errors (`-Wall -Wextra -Werror`). Object files go to `obj/`.

## Menu

| Option | Action |
|---|---|
| 1 / 2 / 3 | Add, rename, delete a student |
| 4 / 5 / 6 | Add, rename, delete a course (deleting a course also deletes its exam and registrations) |
| 7 / 8 | Register a student in a course, drop a student from a course |
| 9 / 10 / 11 | Add, edit, delete an exam (one exam per course) |
| 12 | List all students, courses and exams |
| 13 | Generate the timetable (largest degree first), validate it, write `timetable.json` |
| 14 | Conflict report: every pair of exams that share a student, and who the students are |
| 15 | Compare orderings: slot count for each ordering strategy |
| 16 | Custom order: type your own exam order, see the result, optionally apply it |
| 17 | Compare with the university's published schedule (`schedule.json`) |
| 0 | Save and exit |

Changes are only written to disk on option 0. Option 13 and option 16 also write `timetable.json`
immediately.

## Data files (`data/`)

| File | Content |
|---|---|
| `students.json` | `[{"id": 1, "name": "..."}]` |
| `courses.json` | `[{"code": "COE414", "name": "Operating Systems"}]` |
| `registrations.json` | `[{"student": 1, "course": "COE414"}]`, one entry per registration |
| `exams.json` | `{"nextId": 8, "exams": [{"id": 1, "course": "COE414", "duration": 120, "slot": -1}]}`; `slot` is -1 until a timetable is applied |
| `timetable.json` | Output of option 13 or 16: `strategy`, `slotsUsed`, and one `{exam, course, slot}` per exam |
| `schedule.json` | The university's published slots, `{"COE414": 3, ...}`. Same number means same date and time. Used only by option 17 |

Slot `n` is printed as `Day (n / 2 + 1)` AM for even `n` and PM for odd `n`.

## How the scheduling works

1. `Scheduler::build_conflict_graph` creates one vertex per exam. For every student, every pair of
   that student's exams becomes an edge, and the student is recorded as the cause of that edge.
2. `Scheduler::make_order` decides the order in which exams are coloured:
   as entered, largest degree first, smallest degree first, or a seeded random shuffle.
3. `Scheduler::color_greedy` takes the exams in that order and gives each the smallest slot not
   used by a neighbour. The slot count is the highest slot plus one.
4. `Scheduler::is_valid` re-checks every edge, so a bug in the colouring cannot produce a clash
   silently.

Greedy colouring is fast and never needs more than (highest degree + 1) slots, but it is not
guaranteed to be optimal, and the order changes the result. That is why options 15 and 16 exist.

## Source layout

| File | Role |
|---|---|
| `student`, `course`, `exam` | Plain data classes |
| `graph` | Undirected graph over `0 .. n-1` |
| `university` | Owns students, courses and exams, keeps registrations consistent |
| `scheduler` | Conflict graph, ordering strategies, greedy colouring, validation |
| `storage` | The only place that touches JSON |
| `console` | Input helpers and everything that prints |
| `main.cpp` | Menu loop |

Everything lives in `namespace scheduling`; each file is `includes/<name>.h` plus `src/<name>.cpp`.
