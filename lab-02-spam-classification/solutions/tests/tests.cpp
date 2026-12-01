#include "../src/feature_hashing.cpp"

#include <cassert>
#include <cstdio>
#include <fstream>

void testingHash()
{
    const std::uint32_t hash1 = hash_token("cutecute");
    const std::uint32_t hash2 = hash_token("cutecute");
    const std::uint32_t hash3 = hash_token("nocute");

    assert(hash1 == hash2);
    assert(hash1 != hash3);
    assert(hash_token("") == 0);

    std::cout << "testingHash passed!" << std::endl;
}

void testing_Predict_of_model()
{
    Sample s1, s2; // Тестовый сэмпл
    s1.features = text_to_features("spamspamspam");
    s1.label = 1; // спам
    s2.features = text_to_features("hamhamham");
    s2.label = 0; // не спам

    std::vector<Sample> trainData = {
        s1, s2
    }; // ну надо ж данные
    LogisticRegression model; // используем конструктор

    model.train(trainData, trainData); // Обучим ее на этих же данных
    // Мне лень писать другие

    int pred1 = model.predict(s1.features); // Должно быть >=0.55 => 1 - спам
    int pred2 = model.predict(s2.features); // Должно быть <=0.55 => 0 - спам


    assert(pred1 == 1);
    assert(pred2 == 0);

    std::cout << "testing_Predict_of_model passed!" << std::endl;
}

void test_normalization_features()
{
    std::vector<double> feats = text_to_features("normalization"); // ну фичи

    double norm = 0.0; // считаем нормализацию
    for (double v : feats)
    {
        norm += pow(v, 2);
    }
    norm = std::sqrt(norm);

    assert(std::abs(norm - 1.0) < 1e-5); // Ура это не питон, тут нормально работают дробные значения
    // Мантиссу люблю

    const std::vector<double> empty_feats = text_to_features("");
    for (double value : empty_feats)
    {
        assert(value == 0.0);
    }

    std::cout << "test_normalization_features passed!" << std::endl;
}

void test_csv_header()
{
    const char* filename = "spam_test_data.csv";
    {
        std::ofstream file(filename);
        file << "label,text\nspam,unwanted message\nham,ordinary message\n";
    }

    std::vector<Sample> samples;
    assert(read_csv(filename, samples));
    assert(samples.size() == 2);
    assert(samples[0].label == 1);
    assert(samples[1].label == 0);
    std::remove(filename);
}

int main()
{
    testingHash();
    std::cout << "========================================\n";
    testing_Predict_of_model();
    std::cout << "========================================\n";
    test_normalization_features();
    std::cout << "========================================\n";
    test_csv_header();
    std::cout << "========================================\n";

    std::cout << "All tests passed!" << std::endl;

    return 0;
}
