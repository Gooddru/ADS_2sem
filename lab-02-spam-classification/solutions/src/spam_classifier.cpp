#include "feature_hashing.cpp"

#include <string>
#include <vector>
#include <iostream>


int main()
{
    std::vector<Sample> allData;
    std::vector<Sample> valData;

    if (!read_csv("data/data_train.csv", allData))
    {
        return 1;
    }

    if (!read_csv("data/dataset.csv", valData))
    {
        return 1;
    }

    if (allData.empty() || valData.empty())
    {
        std::cerr << "Наборы данных для обучения и проверки не должны быть пустыми.\n";
        return 1;
    }

    size_t spam_count = std::count_if(allData.begin(), allData.end(),
                                      [](const Sample& s) { return s.label == 1; });
    size_t ham_count = allData.size() - spam_count;
    if (spam_count == 0 || ham_count == 0)
    {
        std::cerr << "В обучающей выборке должны присутствовать оба класса.\n";
        return 1;
    }

    LogisticRegression model;
    model.class_weight_0 = static_cast<double>(allData.size()) / (2.0 * ham_count);
    model.class_weight_1 = static_cast<double>(allData.size()) / (spam_count * 2.0);
    model.train(allData, valData);


    std::vector<double> metrics = model.evaluate(valData);
    const double total = metrics[0] + metrics[1] + metrics[2] + metrics[3];
    const double positive_count = metrics[0] + metrics[3];
    std::cout << metrics[0] << ' ' << metrics[1] << ' ' << metrics[2] << ' ' << metrics[3] << ' ' << std::endl;
    std::cout << "Accuracy " << (metrics[0] + metrics[1]) / total << std::endl;
    if (positive_count > 0)
    {
        std::cout << "Recall " << metrics[0] / positive_count << std::endl;
    }
    else
    {
        std::cout << "Recall is undefined: the validation data contains no spam messages.\n";
    }

    return 0;
}
