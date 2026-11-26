#include "student.h"

#include <algorithm>
#include <utility>

namespace scheduling
{

Student::Student(int student_id, std::string name) : m_id(student_id), m_name(std::move(name))
{
}

int Student::get_id() const
{
    return m_id;
}

const std::string& Student::get_name() const
{
    return m_name;
}

const std::vector<std::string>& Student::get_course_codes() const
{
    return m_course_codes;
}

void Student::set_name(const std::string& name)
{
    m_name = name;
}

bool Student::is_enrolled(const std::string& course_code) const
{
    return std::find(m_course_codes.begin(), m_course_codes.end(), course_code) !=
           m_course_codes.end();
}

void Student::enroll(const std::string& course_code)
{
    if (!is_enrolled(course_code))
    {
        m_course_codes.push_back(course_code);
    }
}

void Student::drop(const std::string& course_code)
{
    m_course_codes.erase(std::remove(m_course_codes.begin(), m_course_codes.end(), course_code),
                         m_course_codes.end());
}

}
