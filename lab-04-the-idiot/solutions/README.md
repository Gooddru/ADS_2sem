# Решение лабораторной работы 4

Поиск максимального потока алгоритмом Диница.

- [Исходный код](./src/)
- [Тесты](./tests/)
- [Notebook](./notebooks/max_flow.ipynb)

Точка входа: [max_flow_main.cpp](./src/max_flow_main.cpp).

Чтобы собрать программу и запустить её с файлами графов, созданными Notebook:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic src/max_flow_main.cpp -o /tmp/max-flow
(cd src && /tmp/max-flow)
```

Файлы `adj_graph_with_weights.txt` и `adj2_with_weights.txt` должны находиться
в каталоге `solutions`.

Для запуска тестов:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic tests/tests.cpp -o /tmp/max-flow-tests
/tmp/max-flow-tests
```
