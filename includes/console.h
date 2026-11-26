#pragma once

#include <string>

#include "scheduler.h"
#include "storage.h"
#include "university.h"

namespace scheduling::console
{

std::string slot_label(int slot_index);

/// Prompts until a whole number is typed. Exits the process with status 0 on end of input.
int read_int(const std::string& prompt);
std::string read_line(const std::string& prompt);

void print_timetable(const University& university, const ScheduleResult& schedule);
void print_all_records(const University& university);

/// Rebuilds the conflict graph, then lists every conflicting exam pair with its students.
void print_conflict_report(const University& university, Scheduler& scheduler);

/// Rebuilds the conflict graph, then prints the slot count for every ordering strategy.
void print_ordering_comparison(Scheduler& scheduler);

/// Compares the generated timetable with schedule.json and reports published-slot clashes.
void print_published_schedule_comparison(const University& university, Scheduler& scheduler,
                                         const Storage& storage);

/// Asks for an exam order, colours in that order and optionally applies and saves the result.
void run_custom_order(const University& university, Scheduler& scheduler, const Storage& storage);

}
