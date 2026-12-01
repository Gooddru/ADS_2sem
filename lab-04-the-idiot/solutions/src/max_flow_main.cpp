#include "max_flow.cpp"


int main()
{
    std::string source = "кое-кто_NOUN"; // Исток
    std::string sink = "идиот_NOUN"; // Сток

    try
    {
        calculate_flow("../adj_graph_with_weights.txt", source, sink, "До обучения модели");
        calculate_flow("../adj2_with_weights.txt", source, sink, "После обучения модели");
    }
    catch (const std::exception& error)
    {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
