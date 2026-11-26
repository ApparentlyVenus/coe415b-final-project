#pragma once

#include <string>

namespace scheduling
{

inline constexpr int kDefaultExamDurationMinutes = 120;
inline constexpr int kUnassignedSlot = -1;

/// The final exam of one course. A slot is a zero-based time-slot index, or kUnassignedSlot
/// until a timetable has been applied.
class Exam
{
public:
    Exam(int exam_id, std::string course_code, int duration_minutes = kDefaultExamDurationMinutes);

    int get_id() const;
    const std::string& get_course_code() const;
    int get_duration_minutes() const;
    int get_slot() const;

    void set_course_code(const std::string& course_code);
    void set_duration_minutes(int duration_minutes);
    void set_slot(int slot);

private:
    int m_id;
    std::string m_course_code;
    int m_duration_minutes;
    int m_slot;
};

}
