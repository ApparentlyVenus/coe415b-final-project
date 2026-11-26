#pragma once

#include <set>
#include <vector>

namespace scheduling
{

/// Undirected graph over the vertices 0 .. get_vertex_count() - 1.
/// Every vertex argument must be in range; otherwise std::out_of_range is thrown.
class Graph
{
public:
    explicit Graph(int vertex_count = 0);

     int get_vertex_count() const;
     int get_edge_count() const;
     int get_degree(int vertex) const;
     const std::set<int>& get_neighbors(int vertex) const;
     bool has_edge(int first_vertex, int second_vertex) const;

    /// Adds the edge in both directions. Self-loops and repeated edges are ignored.
    void add_edge(int first_vertex, int second_vertex);

private:
    void check_vertex(int vertex) const;

    std::vector<std::set<int>> m_adjacency;
};

}
