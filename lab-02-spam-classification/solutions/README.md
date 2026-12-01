# Решение лабораторной работы 2

Классификатор сообщений на основе хеширования признаков.

- [Исходный код](./src/)
- [Тесты](./tests/)
- [Данные](./data/)

Основная программа: [spam_classifier.cpp](./src/spam_classifier.cpp).

Собрать и запустить программу можно из этого каталога:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic src/spam_classifier.cpp -o /tmp/spam-classifier
/tmp/spam-classifier
```

Для запуска тестов:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic tests/tests.cpp -o /tmp/spam-tests
/tmp/spam-tests
```
