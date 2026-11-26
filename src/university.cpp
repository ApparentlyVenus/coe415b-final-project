#include "university.h"

namespace scheduling
{

const std::map<int, Student>& University::get_students() const
{
    return m_students;
}

const std::map<std::string, Course>& University::get_courses() const
{
    return m_courses;
}

const std::map<int, Exam>& University::get_exams() const
{
    return m_exams;
}

Student* University::find_student(int student_id)
{
    const auto match = m_students.find(student_id);
    return match == m_students.end() ? nullptr : &match->second;
}

const Student* University::find_student(int student_id) const
{
    const auto match = m_students.find(student_id);
    return match == m_students.end() ? nullptr : &match->second;
}

Course* University::find_course(const std::string& course_code)
{
    const auto match = m_courses.find(course_code);
    return match == m_courses.end() ? nullptr : &match->second;
}

const Course* University::find_course(const std::string& course_code) const
{
    const auto match = m_courses.find(course_code);
    return match == m_courses.end() ? nullptr : &match->second;
}

Exam* University::find_exam(int exam_id)
{
    const auto match = m_exams.find(exam_id);
    return match == m_exams.end() ? nullptr : &match->second;
}

const Exam* University::find_exam(int exam_id) const
{
    const auto match = m_exams.find(exam_id);
    return match == m_exams.end() ? nullptr : &match->second;
}

int University::get_next_exam_id() const
{
    return m_next_exam_id;
}

void University::set_next_exam_id(int next_exam_id)
{
    m_next_exam_id = next_exam_id;
}

OperationStatus University::add_student(int student_id, const std::string& name)
{
    const bool is_inserted = m_students.emplace(student_id, Student(student_id, name)).second;
    return is_inserted ? OperationStatus::kSuccess : OperationStatus::kAlreadyExists;
}

OperationStatus University::remove_student(int student_id)
{
    if (m_students.erase(student_id) == 0)
    {
        return OperationStatus::kNotFound;
    }
    rebuild_enrollment();
    return OperationStatus::kSuccess;
}

OperationStatus University::add_course(const std::string& course_code, const std::string& name)
{
    const bool is_inserted = m_courses.emplace(course_code, Course(course_code, name)).second;
    return is_inserted ? OperationStatus::kSuccess : OperationStatus::kAlreadyExists;
}

OperationStatus University::remove_course(const std::string& course_code)
{
    if (m_courses.erase(course_code) == 0)
    {
        return OperationStatus::kNotFound;
    }
    for (auto& student_entry : m_students)
    {
        student_entry.second.drop(course_code);
    }
    for (auto exam_entry = m_exams.begin(); exam_entry != m_exams.end();)
    {
        if (exam_entry->second.get_course_code() == course_code)
        {
            exam_entry = m_exams.erase(exam_entry);
        }
        else
        {
            ++exam_entry;
        }
    }
    rebuild_enrollment();
    return OperationStatus::kSuccess;
}

std::optional<int> University::add_exam(const std::string& course_code, int duration_minutes)
{
    if (find_course(course_code) == nullptr || has_exam_for_course(course_code))
    {
        return std::nullopt;
    }
    const int exam_id = m_next_exam_id++;
    m_exams.emplace(exam_id, Exam(exam_id, course_code, duration_minutes));
    return exam_id;
}

void University::restore_exam(const Exam& exam)
{
    m_exams.insert_or_assign(exam.get_id(), exam);
}

OperationStatus University::remove_exam(int exam_id)
{
    return m_exams.erase(exam_id) > 0 ? OperationStatus::kSuccess : OperationStatus::kNotFound;
}

OperationStatus University::edit_exam(int exam_id, const std::string& new_course_code,
                                      int new_duration_minutes)
{
    Exam* exam = find_exam(exam_id);
    if (exam == nullptr)
    {
        return OperationStatus::kNotFound;
    }
    if (!new_course_code.empty() && new_course_code != exam->get_course_code())
    {
        if (find_course(new_course_code) == nullptr ||
            has_exam_for_course(new_course_code, exam_id))
        {
            return OperationStatus::kRejected;
        }
        exam->set_course_code(new_course_code);
    }
    if (new_duration_minutes > 0)
    {
        exam->set_duration_minutes(new_duration_minutes);
    }
    return OperationStatus::kSuccess;
}

OperationStatus University::enroll(int student_id, const std::string& course_code)
{
    Student* student = find_student(student_id);
    if (student == nullptr || find_course(course_code) == nullptr)
    {
        return OperationStatus::kNotFound;
    }
    student->enroll(course_code);
    rebuild_enrollment();
    return OperationStatus::kSuccess;
}

OperationStatus University::drop(int student_id, const std::string& course_code)
{
    Student* student = find_student(student_id);
    if (student == nullptr)
    {
        return OperationStatus::kNotFound;
    }
    student->drop(course_code);
    rebuild_enrollment();
    return OperationStatus::kSuccess;
}

void University::rebuild_enrollment()
{
    for (auto& course_entry : m_courses)
    {
        course_entry.second.clear_students();
    }
    for (const auto& [student_id, student] : m_students)
    {
        for (const std::string& course_code : student.get_course_codes())
        {
            Course* course = find_course(course_code);
            if (course != nullptr)
            {
                course->add_student(student_id);
            }
        }
    }
}

bool University::has_exam_for_course(const std::string& course_code,
                                     std::optional<int> excluded_exam_id) const
{
    for (const auto& [exam_id, exam] : m_exams)
    {
        if (exam_id != excluded_exam_id && exam.get_course_code() == course_code)
        {
            return true;
        }
    }
    return false;
}

}
