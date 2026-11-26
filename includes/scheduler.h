#pragma once

#include <map>
#include <vector>

#include "graph.h"
#include "university.h"

namespace scheduling
{

inline constexpr unsigned kDefaultRandomSeed = 1;
inline constexpr const char* kCustomStrategyName = "CUSTOM";

enum class OrderingStrategy
{
    kAsEntered,
    kLargestDegreeFirst,
    kSmallestDegreeFirst,
    kRandom
};

/// Two exams that share at least one student, and those students' ids.
struct ExamConflict
{
    int first_exam_id;
    int second_exam_id;
    std::vector<int> shared_student_ids;
};

/// Slot assigned to every exam, and how many distinct slots that takes.
struct ScheduleResult
{
    std::map<int, int> slot_by_exam_id;
    int slots_used = 0;
};

 const char* strategy_name(OrderingStrategy strategy);

/// Builds the exam conflict graph and colours it greedily: exams are vertices, a shared student
/// is an edge, and a colour is a time slot.
/// Does not own the University; the University must outlive the Scheduler.
class Scheduler
{
public:
    explicit Scheduler(University& university);

    /// Rebuilds the graph and conflict list from the current University state.
    /// Must be called before any other method whenever exams or registrations change.
    void build_conflict_graph();

    /// Exam ids sorted for colouring. The seed only matters for OrderingStrategy::kRandom.
     std::vector<int> make_order(OrderingStrategy strategy,
                                              unsigned seed = kDefaultRandomSeed) const;

     ScheduleResult color_greedy(OrderingStrategy strategy,
                                              unsigned seed = kDefaultRandomSeed) const;

    /// Gives each exam, in the order listed, the smallest slot not used by a conflicting exam.
    /// exam_order must contain every exam id of the last build exactly once.
     ScheduleResult color_greedy(const std::vector<int>& exam_order) const;

    /// Writes the slots into the University's exams. Exams missing from the schedule are unassigned.
    void apply_schedule(const ScheduleResult& schedule);

    /// True when no two conflicting exams share a slot.
     bool is_valid(const ScheduleResult& schedule) const;

     const Graph& get_graph() const;
     const std::vector<ExamConflict>& get_conflicts() const;
     const std::vector<int>& get_exam_ids() const;

private:
    University& m_university;
    Graph m_graph;
    std::vector<int> m_exam_ids;
    std::map<int, int> m_vertex_by_exam_id;
    std::vector<ExamConflict> m_conflicts;
};

}
