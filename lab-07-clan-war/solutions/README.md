# Решение лабораторной работы 7

Моделирование кланов с помощью структуры непересекающихся множеств.

- [Исходный код](./src/)
- [Заголовочные файлы](./include/)
- [Тесты](./tests/)

Точка входа: [clan_main.cpp](./src/clan_main.cpp).

Сборка программы и запуск тестов из каталога `solutions`:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic src/clan_main.cpp src/clan.cpp -o /tmp/clan-war
g++ -std=c++17 -Wall -Wextra -pedantic tests/tests.cpp src/clan.cpp -o /tmp/clan-tests
/tmp/clan-tests
```
