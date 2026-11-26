#include "exam.h"

#include <utility>

namespace scheduling
{

Exam::Exam(int exam_id, std::string course_code, int duration_minutes)
    : m_id(exam_id), m_course_code(std::move(course_code)), m_duration_minutes(duration_minutes),
      m_slot(kUnassignedSlot)
{
}

int Exam::get_id() const
{
    return m_id;
}

const std::string& Exam::get_course_code() const
{
    return m_course_code;
}

int Exam::get_duration_minutes() const
{
    return m_duration_minutes;
}

int Exam::get_slot() const
{
    return m_slot;
}

void Exam::set_course_code(const std::string& course_code)
{
    m_course_code = course_code;
}

void Exam::set_duration_minutes(int duration_minutes)
{
    m_duration_minutes = duration_minutes;
}

void Exam::set_slot(int slot)
{
    m_slot = slot;
}

}
