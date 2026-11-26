#include "console.h"

#include <cstdlib>

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <vector>

namespace scheduling::console
{

namespace
{

constexpr int kSlotsPerDay = 2;
constexpr int kSlotLabelWidth = 10;
constexpr int kOrderingLabelWidth = 24;
constexpr unsigned kRandomTrialCount = 200;

void print_ordering_line(const std::string& label, int slots_used)
{
    std::cout << std::setw(kOrderingLabelWidth) << std::left << label << slots_used << " slots\n";
}

}

std::string slot_label(int slot_index)
{
    const std::string day_label = "Day " + std::to_string(slot_index / kSlotsPerDay + 1);
    return day_label + (slot_index % kSlotsPerDay == 0 ? " AM" : " PM");
}

int read_int(const std::string& prompt)
{
    int parsed_number = 0;
    std::cout << prompt;
    while (!(std::cin >> parsed_number))
    {
        if (std::cin.eof())
        {
            std::exit(0);
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "number: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return parsed_number;
}

std::string read_line(const std::string& prompt)
{
    std::string line;
    std::cout << prompt;
    std::getline(std::cin, line);
    return line;
}

void print_timetable(const University& university, const ScheduleResult& schedule)
{
    std::map<int, std::vector<std::string>> course_codes_by_slot;
    for (const auto& [exam_id, slot] : schedule.slot_by_exam_id)
    {
        course_codes_by_slot[slot].push_back(university.get_exams().at(exam_id).get_course_code());
    }
    for (const auto& [slot, course_codes] : course_codes_by_slot)
    {
        std::cout << std::setw(kSlotLabelWidth) << std::left << slot_label(slot) << ": ";
        for (const std::string& course_code : course_codes)
        {
            std::cout << course_code << "  ";
        }
        std::cout << "\n";
    }
    std::cout << "Total time slots required: " << schedule.slots_used << "\n";
}

void print_all_records(const University& university)
{
    for (const auto& [student_id, student] : university.get_students())
    {
        std::cout << student_id << " " << student.get_name() << ": ";
        for (const std::string& course_code : student.get_course_codes())
        {
            std::cout << course_code << " ";
        }
        std::cout << "\n";
    }
    for (const auto& [course_code, course] : university.get_courses())
    {
        std::cout << course_code << " " << course.get_name() << " ("
                  << course.get_student_ids().size() << " students)\n";
    }
    for (const auto& [exam_id, exam] : university.get_exams())
    {
        std::cout << "exam " << exam_id << " " << exam.get_course_code() << " "
                  << exam.get_duration_minutes() << "min slot " << exam.get_slot() << "\n";
    }
}

void print_conflict_report(const University& university, Scheduler& scheduler)
{
    scheduler.build_conflict_graph();
    if (scheduler.get_conflicts().empty())
    {
        std::cout << "No conflicts.\n";
        return;
    }
    for (const ExamConflict& conflict : scheduler.get_conflicts())
    {
        std::cout << university.get_exams().at(conflict.first_exam_id).get_course_code() << " <-> "
                  << university.get_exams().at(conflict.second_exam_id).get_course_code()
                  << "  shared by: ";
        for (const int student_id : conflict.shared_student_ids)
        {
            std::cout << university.get_students().at(student_id).get_name() << " ";
        }
        std::cout << "\n";
    }
}

void print_ordering_comparison(Scheduler& scheduler)
{
    scheduler.build_conflict_graph();
    print_ordering_line("As entered",
                        scheduler.color_greedy(OrderingStrategy::kAsEntered).slots_used);
    print_ordering_line("Largest degree first",
                        scheduler.color_greedy(OrderingStrategy::kLargestDegreeFirst).slots_used);
    print_ordering_line("Smallest degree first",
                        scheduler.color_greedy(OrderingStrategy::kSmallestDegreeFirst).slots_used);
    print_ordering_line(
        "Random (seed 1)",
        scheduler.color_greedy(OrderingStrategy::kRandom, kDefaultRandomSeed).slots_used);

    int fewest_slots = std::numeric_limits<int>::max();
    for (unsigned seed = 1; seed <= kRandomTrialCount; ++seed)
    {
        fewest_slots = std::min(fewest_slots,
                                scheduler.color_greedy(OrderingStrategy::kRandom, seed).slots_used);
    }
    print_ordering_line("Best of " + std::to_string(kRandomTrialCount) + " random", fewest_slots);
}

void print_published_schedule_comparison(const University& university, Scheduler& scheduler,
                                         const Storage& storage)
{
    const PublishedSchedule published_schedule = storage.load_published_schedule();
    if (published_schedule.empty())
    {
        std::cout << "No " << storage.get_directory() << "/" << kPublishedScheduleFileName
                  << " found.\n";
        return;
    }
    scheduler.build_conflict_graph();
    const ScheduleResult generated_schedule =
        scheduler.color_greedy(OrderingStrategy::kLargestDegreeFirst);

    std::set<int> published_slots;
    for (const auto& [exam_id, exam] : university.get_exams())
    {
        const auto published_match = published_schedule.find(exam.get_course_code());
        if (published_match != published_schedule.end())
        {
            published_slots.insert(published_match->second);
        }
    }
    std::cout << "Our timetable uses " << generated_schedule.slots_used
              << " slots, the university's uses " << published_slots.size()
              << " distinct slots for these exams.\n";

    int clash_count = 0;
    for (const ExamConflict& conflict : scheduler.get_conflicts())
    {
        const std::string& first_code =
            university.get_exams().at(conflict.first_exam_id).get_course_code();
        const std::string& second_code =
            university.get_exams().at(conflict.second_exam_id).get_course_code();
        const auto first_match = published_schedule.find(first_code);
        const auto second_match = published_schedule.find(second_code);
        if (first_match != published_schedule.end() && second_match != published_schedule.end() &&
            first_match->second == second_match->second)
        {
            std::cout << "Real schedule clash: " << first_code << " and " << second_code << "\n";
            ++clash_count;
        }
    }
    std::cout << clash_count << " clash(es) in the real schedule.\n";
}

void run_custom_order(const University& university, Scheduler& scheduler, const Storage& storage)
{
    scheduler.build_conflict_graph();
    const std::vector<int>& known_exam_ids = scheduler.get_exam_ids();
    if (known_exam_ids.empty())
    {
        std::cout << "No exams.\n";
        return;
    }
    std::cout << "Exams:";
    for (const int exam_id : known_exam_ids)
    {
        std::cout << "  " << exam_id << "=" << university.get_exams().at(exam_id).get_course_code();
    }
    std::cout << "\n";

    std::istringstream order_stream(
        read_line("Order to color them in (exam ids separated by spaces): "));
    std::vector<int> requested_order;
    int requested_exam_id = 0;
    while (order_stream >> requested_exam_id)
    {
        requested_order.push_back(requested_exam_id);
    }

    const std::set<int> requested_set(requested_order.begin(), requested_order.end());
    const std::set<int> known_set(known_exam_ids.begin(), known_exam_ids.end());
    if (!order_stream.eof() || requested_order.size() != known_exam_ids.size() ||
        requested_set != known_set)
    {
        std::cout << "Invalid: list every exam id exactly once.\n";
        return;
    }

    const ScheduleResult schedule = scheduler.color_greedy(requested_order);
    print_timetable(university, schedule);
    std::cout << (scheduler.is_valid(schedule) ? "valid\n" : "INVALID\n");
    if (read_int("Use this as the timetable? (1 = yes, 0 = no): ") == 1)
    {
        scheduler.apply_schedule(schedule);
        storage.save_timetable(university, schedule, kCustomStrategyName);
        std::cout << "applied, timetable.json written\n";
    }
}

}
