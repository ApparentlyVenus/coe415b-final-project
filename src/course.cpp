#include "course.h"

#include <utility>

namespace scheduling
{

Course::Course(std::string code, std::string name)
    : m_code(std::move(code)), m_name(std::move(name))
{
}

const std::string& Course::get_code() const
{
    return m_code;
}

const std::string& Course::get_name() const
{
    return m_name;
}

const std::vector<int>& Course::get_student_ids() const
{
    return m_student_ids;
}

void Course::set_name(const std::string& name)
{
    m_name = name;
}

void Course::clear_students()
{
    m_student_ids.clear();
}

void Course::add_student(int student_id)
{
    m_student_ids.push_back(student_id);
}

}
