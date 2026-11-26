#include "graph.h"

#include <stdexcept>

namespace scheduling
{

Graph::Graph(int vertex_count) : m_adjacency(vertex_count)
{
}

int Graph::get_vertex_count() const
{
    return static_cast<int>(m_adjacency.size());
}

int Graph::get_edge_count() const
{
    int degree_sum = 0;
    for (const std::set<int>& neighbors : m_adjacency)
    {
        degree_sum += static_cast<int>(neighbors.size());
    }
    return degree_sum / 2;
}

int Graph::get_degree(int vertex) const
{
    check_vertex(vertex);
    return static_cast<int>(m_adjacency[vertex].size());
}

const std::set<int>& Graph::get_neighbors(int vertex) const
{
    check_vertex(vertex);
    return m_adjacency[vertex];
}

bool Graph::has_edge(int first_vertex, int second_vertex) const
{
    check_vertex(first_vertex);
    return m_adjacency[first_vertex].count(second_vertex) > 0;
}

void Graph::add_edge(int first_vertex, int second_vertex)
{
    check_vertex(first_vertex);
    check_vertex(second_vertex);
    if (first_vertex == second_vertex)
    {
        return;
    }
    m_adjacency[first_vertex].insert(second_vertex);
    m_adjacency[second_vertex].insert(first_vertex);
}

void Graph::check_vertex(int vertex) const
{
    if (vertex < 0 || vertex >= get_vertex_count())
    {
        throw std::out_of_range("Graph: vertex out of range");
    }
}

}
