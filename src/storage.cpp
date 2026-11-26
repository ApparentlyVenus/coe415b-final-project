#include "storage.h"

#include <fstream>
#include <map>
#include <string>
#include <utility>

#include <nlohmann/json.hpp>

#include "exam.h"
#include "student.h"

namespace scheduling
{

namespace
{

using Json = nlohmann::json;

constexpr const char* kStudentsFileName = "students.json";
constexpr const char* kCoursesFileName = "courses.json";
constexpr const char* kRegistrationsFileName = "registrations.json";
constexpr const char* kExamsFileName = "exams.json";
constexpr const char* kTimetableFileName = "timetable.json";
constexpr int kJsonIndentWidth = 2;

Json read_json_file(const std::string& path)
{
    std::ifstream input_stream(path);
    if (!input_stream)
    {
        return Json();
    }
    try
    {
        return Json::parse(input_stream);
    }
    catch (const Json::parse_error&)
    {
        return Json();
    }
}

void write_json_file(const std::string& path, const Json& document)
{
    std::ofstream output_stream(path);
    output_stream << document.dump(kJsonIndentWidth);
}

}

Storage::Storage(std::string directory) : m_directory(std::move(directory))
{
}

const std::string& Storage::get_directory() const
{
    return m_directory;
}

void Storage::save(const University& university) const
{
    Json students_json = Json::array();
    Json registrations_json = Json::array();
    for (const auto& [student_id, student] : university.get_students())
    {
        students_json.push_back({{"id", student_id}, {"name", student.get_name()}});
        for (const std::string& course_code : student.get_course_codes())
        {
            registrations_json.push_back({{"student", student_id}, {"course", course_code}});
        }
    }

    Json courses_json = Json::array();
    for (const auto& course_entry : university.get_courses())
    {
        courses_json.push_back(
            {{"code", course_entry.second.get_code()}, {"name", course_entry.second.get_name()}});
    }

    Json exam_list_json = Json::array();
    for (const auto& [exam_id, exam] : university.get_exams())
    {
        exam_list_json.push_back({{"id", exam_id},
                                  {"course", exam.get_course_code()},
                                  {"duration", exam.get_duration_minutes()},
                                  {"slot", exam.get_slot()}});
    }
    Json exams_document;
    exams_document["nextId"] = university.get_next_exam_id();
    exams_document["exams"] = exam_list_json;

    write_json_file(m_directory + "/" + kStudentsFileName, students_json);
    write_json_file(m_directory + "/" + kCoursesFileName, courses_json);
    write_json_file(m_directory + "/" + kRegistrationsFileName, registrations_json);
    write_json_file(m_directory + "/" + kExamsFileName, exams_document);
}

void Storage::load(University& university) const
{
    const Json courses_json = read_json_file(m_directory + "/" + kCoursesFileName);
    for (const Json& course_json : courses_json)
    {
        static_cast<void>(
            university.add_course(course_json.value("code", ""), course_json.value("name", "")));
    }

    const Json students_json = read_json_file(m_directory + "/" + kStudentsFileName);
    for (const Json& student_json : students_json)
    {
        static_cast<void>(university.add_student(student_json.at("id").get<int>(),
                                                 student_json.value("name", "")));
    }

    const Json registrations_json = read_json_file(m_directory + "/" + kRegistrationsFileName);
    for (const Json& registration_json : registrations_json)
    {
        Student* student = university.find_student(registration_json.at("student").get<int>());
        if (student != nullptr)
        {
            student->enroll(registration_json.at("course").get<std::string>());
        }
    }

    const Json exams_document = read_json_file(m_directory + "/" + kExamsFileName);
    if (exams_document.is_object())
    {
        for (const Json& exam_json : exams_document.value("exams", Json::array()))
        {
            Exam exam(exam_json.at("id").get<int>(), exam_json.at("course").get<std::string>(),
                      exam_json.value("duration", kDefaultExamDurationMinutes));
            exam.set_slot(exam_json.value("slot", kUnassignedSlot));
            university.restore_exam(exam);
        }
        university.set_next_exam_id(exams_document.value("nextId", 1));
    }
    university.rebuild_enrollment();
}

void Storage::save_timetable(const University& university, const ScheduleResult& schedule,
                             const std::string& strategy_name) const
{
    Json assignments_json = Json::array();
    for (const auto& [exam_id, slot] : schedule.slot_by_exam_id)
    {
        assignments_json.push_back(
            {{"exam", exam_id},
             {"course", university.get_exams().at(exam_id).get_course_code()},
             {"slot", slot}});
    }
    Json timetable_json;
    timetable_json["strategy"] = strategy_name;
    timetable_json["slotsUsed"] = schedule.slots_used;
    timetable_json["assignments"] = assignments_json;
    write_json_file(m_directory + "/" + kTimetableFileName, timetable_json);
}

PublishedSchedule Storage::load_published_schedule() const
{
    PublishedSchedule published_schedule;
    const Json schedule_json = read_json_file(m_directory + "/" + kPublishedScheduleFileName);
    if (schedule_json.is_object())
    {
        for (const auto& [course_code, slot_json] : schedule_json.items())
        {
            published_schedule[course_code] = slot_json.get<int>();
        }
    }
    return published_schedule;
}

}
