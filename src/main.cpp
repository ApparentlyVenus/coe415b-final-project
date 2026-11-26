#include <iostream>
#include <optional>
#include <string>

#include "console.h"
#include "scheduler.h"
#include "storage.h"
#include "university.h"

using scheduling::OperationStatus;
using scheduling::OrderingStrategy;
using scheduling::Scheduler;
using scheduling::ScheduleResult;
using scheduling::Storage;
using scheduling::University;
namespace console = scheduling::console;

namespace
{

constexpr int kExitChoice = 0;

void print_menu()
{
    std::cout << "\n--- Students ---    1 Add   2 Rename   3 Delete\n"
                 "--- Courses ----    4 Add   5 Rename   6 Delete   7 Register student   8 Drop "
                 "student\n"
                 "--- Exams ------    9 Add   10 Edit    11 Delete\n"
                 "--- Scheduling -    12 List all   13 Generate timetable   14 Conflict report\n"
                 "                    15 Compare orderings   16 Custom order   17 Compare with "
                 "real schedule\n"
                 "0 Save & exit\n";
}

void handle_add_student(University& university)
{
    const int student_id = console::read_int("id: ");
    const OperationStatus status = university.add_student(student_id, console::read_line("name: "));
    std::cout << (status == OperationStatus::kSuccess ? "added\n" : "id exists\n");
}

void handle_rename_student(University& university)
{
    scheduling::Student* student = university.find_student(console::read_int("student id: "));
    if (student == nullptr)
    {
        std::cout << "not found\n";
        return;
    }
    student->set_name(console::read_line("new name: "));
    std::cout << "renamed\n";
}

void handle_delete_student(University& university)
{
    const OperationStatus status = university.remove_student(console::read_int("student id: "));
    std::cout << (status == OperationStatus::kSuccess ? "deleted\n" : "not found\n");
}

void handle_add_course(University& university)
{
    const std::string course_code = console::read_line("code: ");
    const OperationStatus status = university.add_course(course_code, console::read_line("name: "));
    std::cout << (status == OperationStatus::kSuccess ? "added\n" : "exists\n");
}

void handle_rename_course(University& university)
{
    scheduling::Course* course = university.find_course(console::read_line("course code: "));
    if (course == nullptr)
    {
        std::cout << "not found\n";
        return;
    }
    course->set_name(console::read_line("new name: "));
    std::cout << "renamed\n";
}

void handle_delete_course(University& university)
{
    const OperationStatus status = university.remove_course(console::read_line("course code: "));
    std::cout << (status == OperationStatus::kSuccess
                      ? "deleted (its exam and registrations are gone too)\n"
                      : "not found\n");
}

void handle_register_student(University& university)
{
    const int student_id = console::read_int("student id: ");
    const OperationStatus status =
        university.enroll(student_id, console::read_line("course code: "));
    std::cout << (status == OperationStatus::kSuccess ? "registered\n"
                                                      : "student or course not found\n");
}

void handle_drop_student(University& university)
{
    const int student_id = console::read_int("student id: ");
    const OperationStatus status = university.drop(student_id, console::read_line("course code: "));
    std::cout << (status == OperationStatus::kSuccess ? "dropped\n" : "student not found\n");
}

void handle_add_exam(University& university)
{
    const std::string course_code = console::read_line("course code: ");
    const int duration_minutes = console::read_int("duration (min): ");
    const std::optional<int> exam_id = university.add_exam(course_code, duration_minutes);
    if (!exam_id.has_value())
    {
        std::cout << "failed (no such course, or it already has an exam)\n";
        return;
    }
    std::cout << "exam id " << *exam_id << "\n";
}

void handle_edit_exam(University& university)
{
    const int exam_id = console::read_int("exam id: ");
    const std::string new_course_code = console::read_line("new course code (empty = keep): ");
    const int new_duration_minutes = console::read_int("new duration in minutes (0 = keep): ");
    const OperationStatus status =
        university.edit_exam(exam_id, new_course_code, new_duration_minutes);
    std::cout << (status == OperationStatus::kSuccess
                      ? "updated\n"
                      : "failed (no such exam, unknown course, or that course already has an "
                        "exam)\n");
}

void handle_delete_exam(University& university)
{
    const OperationStatus status = university.remove_exam(console::read_int("exam id: "));
    std::cout << (status == OperationStatus::kSuccess ? "deleted\n" : "not found\n");
}

void handle_generate_timetable(University& university, Scheduler& scheduler, const Storage& storage)
{
    scheduler.build_conflict_graph();
    const ScheduleResult schedule = scheduler.color_greedy(OrderingStrategy::kLargestDegreeFirst);
    scheduler.apply_schedule(schedule);
    storage.save_timetable(university, schedule,
                           scheduling::strategy_name(OrderingStrategy::kLargestDegreeFirst));
    console::print_timetable(university, schedule);
    std::cout << (scheduler.is_valid(schedule) ? "valid\n" : "INVALID\n");
}

}

int main()
{
    University university;
    const Storage storage;
    Scheduler scheduler(university);
    storage.load(university);

    for (;;)
    {
        print_menu();
        const int choice = console::read_int("> ");
        if (choice == kExitChoice)
        {
            storage.save(university);
            break;
        }
        switch (choice)
        {
        case 1:
            handle_add_student(university);
            break;
        case 2:
            handle_rename_student(university);
            break;
        case 3:
            handle_delete_student(university);
            break;
        case 4:
            handle_add_course(university);
            break;
        case 5:
            handle_rename_course(university);
            break;
        case 6:
            handle_delete_course(university);
            break;
        case 7:
            handle_register_student(university);
            break;
        case 8:
            handle_drop_student(university);
            break;
        case 9:
            handle_add_exam(university);
            break;
        case 10:
            handle_edit_exam(university);
            break;
        case 11:
            handle_delete_exam(university);
            break;
        case 12:
            console::print_all_records(university);
            break;
        case 13:
            handle_generate_timetable(university, scheduler, storage);
            break;
        case 14:
            console::print_conflict_report(university, scheduler);
            break;
        case 15:
            console::print_ordering_comparison(scheduler);
            break;
        case 16:
            console::run_custom_order(university, scheduler, storage);
            break;
        case 17:
            console::print_published_schedule_comparison(university, scheduler, storage);
            break;
        default:
            std::cout << "unknown option\n";
        }
    }
    return 0;
}
