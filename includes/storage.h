#pragma once

#include <map>
#include <string>

#include "scheduler.h"
#include "university.h"

namespace scheduling
{

inline constexpr const char* kDefaultDataDirectory = "data";
inline constexpr const char* kPublishedScheduleFileName = "schedule.json";

/// The university's own published exam slot for each course code.
using PublishedSchedule = std::map<std::string, int>;

/// Reads and writes the JSON files inside one directory. Missing or unreadable files load as empty.
class Storage
{
public:
    explicit Storage(std::string directory = kDefaultDataDirectory);

     const std::string& get_directory() const;

    /// Writes students.json, courses.json, registrations.json and exams.json.
    void save(const University& university) const;

    /// Fills an empty University from the files, then rebuilds course enrollment.
    void load(University& university) const;

    void save_timetable(const University& university, const ScheduleResult& schedule,
                        const std::string& strategy_name) const;

     PublishedSchedule load_published_schedule() const;

private:
    std::string m_directory;
};

}
