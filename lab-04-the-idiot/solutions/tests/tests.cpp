#include "../src/max_flow.cpp"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>

int main()
{
    reset_graph();
    add_edge("s", "a", 3);
    add_edge("s", "b", 2);
    add_edge("a", "b", 1);
    add_edge("a", "t", 2);
    add_edge("b", "t", 3);
    assert(std::abs(dinic("s", "t") - 5.0) < EPSILON);

    reset_graph();
    add_edge("s", "t", 2);
    assert(std::abs(dinic("s", "t") - 2.0) < EPSILON);
    assert(dinic("s", "s") == 0.0);

    const char* first_graph = "max_flow_test_first.txt";
    const char* second_graph = "max_flow_test_second.txt";
    {
        std::ofstream first(first_graph);
        std::ofstream second(second_graph);
        first << "s t?0.5\n";
        second << "s t?0.25\n";
    }

    std::ostringstream output;
    std::streambuf* previous_output = std::cout.rdbuf(output.rdbuf());
    calculate_flow(first_graph, "s", "t", "first");
    calculate_flow(second_graph, "s", "t", "second");
    std::cout.rdbuf(previous_output);
    assert(edges.size() == 2);

    std::remove(first_graph);
    std::remove(second_graph);
}
