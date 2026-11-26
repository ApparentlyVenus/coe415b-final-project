#include "scheduler.h"

#include <algorithm>
#include <random>
#include <set>
#include <string>
#include <utility>

namespace scheduling
{

const char* strategy_name(OrderingStrategy strategy)
{
    switch (strategy)
    {
    case OrderingStrategy::kAsEntered:
        return "AS_ENTERED";
    case OrderingStrategy::kLargestDegreeFirst:
        return "LARGEST_DEGREE_FIRST";
    case OrderingStrategy::kSmallestDegreeFirst:
        return "SMALLEST_DEGREE_FIRST";
    case OrderingStrategy::kRandom:
        return "RANDOM";
    }
    return "";
}

Scheduler::Scheduler(University& university) : m_university(university)
{
}

void Scheduler::build_conflict_graph()
{
    m_exam_ids.clear();
    m_vertex_by_exam_id.clear();
    m_conflicts.clear();

    std::map<std::string, int> exam_id_by_course_code;
    for (const auto& [exam_id, exam] : m_university.get_exams())
    {
        m_vertex_by_exam_id[exam_id] = static_cast<int>(m_exam_ids.size());
        m_exam_ids.push_back(exam_id);
        exam_id_by_course_code[exam.get_course_code()] = exam_id;
    }

    m_graph = Graph(static_cast<int>(m_exam_ids.size()));
    std::map<std::pair<int, int>, std::vector<int>> shared_student_ids_by_pair;

    for (const auto& [student_id, student] : m_university.get_students())
    {
        std::vector<int> student_exam_ids;
        for (const std::string& course_code : student.get_course_codes())
        {
            const auto exam_match = exam_id_by_course_code.find(course_code);
            if (exam_match != exam_id_by_course_code.end())
            {
                student_exam_ids.push_back(exam_match->second);
            }
        }
        for (std::size_t first_index = 0; first_index < student_exam_ids.size(); ++first_index)
        {
            for (std::size_t second_index = first_index + 1; second_index < student_exam_ids.size();
                 ++second_index)
            {
                const int lower_exam_id =
                    std::min(student_exam_ids[first_index], student_exam_ids[second_index]);
                const int higher_exam_id =
                    std::max(student_exam_ids[first_index], student_exam_ids[second_index]);
                m_graph.add_edge(m_vertex_by_exam_id.at(lower_exam_id),
                                 m_vertex_by_exam_id.at(higher_exam_id));
                shared_student_ids_by_pair[{lower_exam_id, higher_exam_id}].push_back(student_id);
            }
        }
    }

    for (const auto& [exam_pair, shared_student_ids] : shared_student_ids_by_pair)
    {
        m_conflicts.push_back({exam_pair.first, exam_pair.second, shared_student_ids});
    }
}

std::vector<int> Scheduler::make_order(OrderingStrategy strategy, unsigned seed) const
{
    std::vector<int> processing_order = m_exam_ids;

    if (strategy == OrderingStrategy::kLargestDegreeFirst ||
        strategy == OrderingStrategy::kSmallestDegreeFirst)
    {
        const bool should_put_largest_first = strategy == OrderingStrategy::kLargestDegreeFirst;
        std::stable_sort(processing_order.begin(), processing_order.end(),
                         [&](int first_exam_id, int second_exam_id)
                         {
                             const int first_degree =
                                 m_graph.get_degree(m_vertex_by_exam_id.at(first_exam_id));
                             const int second_degree =
                                 m_graph.get_degree(m_vertex_by_exam_id.at(second_exam_id));
                             return should_put_largest_first ? first_degree > second_degree
                                                             : first_degree < second_degree;
                         });
    }
    else if (strategy == OrderingStrategy::kRandom)
    {
        std::mt19937 random_engine(seed);
        std::shuffle(processing_order.begin(), processing_order.end(), random_engine);
    }
    return processing_order;
}

ScheduleResult Scheduler::color_greedy(OrderingStrategy strategy, unsigned seed) const
{
    return color_greedy(make_order(strategy, seed));
}

ScheduleResult Scheduler::color_greedy(const std::vector<int>& exam_order) const
{
    std::vector<int> vertex_slots(m_graph.get_vertex_count(), kUnassignedSlot);
    int highest_slot = kUnassignedSlot;

    for (const int exam_id : exam_order)
    {
        const int vertex = m_vertex_by_exam_id.at(exam_id);
        std::set<int> neighbor_slots;
        for (const int neighbor : m_graph.get_neighbors(vertex))
        {
            if (vertex_slots[neighbor] != kUnassignedSlot)
            {
                neighbor_slots.insert(vertex_slots[neighbor]);
            }
        }
        int candidate_slot = 0;
        while (neighbor_slots.count(candidate_slot) > 0)
        {
            ++candidate_slot;
        }
        vertex_slots[vertex] = candidate_slot;
        highest_slot = std::max(highest_slot, candidate_slot);
    }

    ScheduleResult schedule;
    for (std::size_t vertex = 0; vertex < vertex_slots.size(); ++vertex)
    {
        if (vertex_slots[vertex] != kUnassignedSlot)
        {
            schedule.slot_by_exam_id[m_exam_ids[vertex]] = vertex_slots[vertex];
        }
    }
    schedule.slots_used = highest_slot + 1;
    return schedule;
}

void Scheduler::apply_schedule(const ScheduleResult& schedule)
{
    for (const auto& exam_entry : m_university.get_exams())
    {
        const auto slot_match = schedule.slot_by_exam_id.find(exam_entry.first);
        m_university.find_exam(exam_entry.first)
            ->set_slot(slot_match == schedule.slot_by_exam_id.end() ? kUnassignedSlot
                                                                    : slot_match->second);
    }
}

bool Scheduler::is_valid(const ScheduleResult& schedule) const
{
    for (int vertex = 0; vertex < m_graph.get_vertex_count(); ++vertex)
    {
        for (const int neighbor : m_graph.get_neighbors(vertex))
        {
            if (schedule.slot_by_exam_id.at(m_exam_ids[vertex]) ==
                schedule.slot_by_exam_id.at(m_exam_ids[neighbor]))
            {
                return false;
            }
        }
    }
    return true;
}

const Graph& Scheduler::get_graph() const
{
    return m_graph;
}

const std::vector<ExamConflict>& Scheduler::get_conflicts() const
{
    return m_conflicts;
}

const std::vector<int>& Scheduler::get_exam_ids() const
{
    return m_exam_ids;
}

}
