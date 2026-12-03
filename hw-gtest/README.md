# ДЗ. Модульные тесты
## Часть 1. Теория: зачем тестировать и как это работает

### Что такое тестирование

Тестирование — это проверка того, что код работает так, как задумано. Без тестов ты узнаёшь о баге только когда программа падает у пользователя. С тестами — сразу, как только сломал что-то в коде.[](https://github.com/echo-cool-coding/cool-coding/blob/main/docs/language/cpp/23-cpp-debugging-and-testing/7-cpp-unit-test.mdx#1)

**Модульное тестирование** (unit testing) — проверка **отдельных функций или классов** в изоляции от остальной программы. Ты вызываешь функцию с известными входными данными и сравниваешь результат с ожидаемым.[](https://github.com/echo-cool-coding/cool-coding/blob/main/docs/language/cpp/23-cpp-debugging-and-testing/7-cpp-unit-test.mdx#1)

**Зачем это нужно:**
- Ловить баги **до** того, как код попадёт в продакшн.
- Не бояться менять код: если после изменений все тесты зелёные — ты ничего не сломал.
- Тесты работают как документация: видно, что функция должна делать в разных случаях.[](https://github.com/echo-cool-coding/cool-coding/blob/main/docs/language/cpp/23-cpp-debugging-and-testing/7-cpp-unit-test.mdx#1)
### Google Test: как устроен

Google Test (gtest) — самый популярный фреймворк для модульного тестирования на C++. Тест выглядит так:[](http://www.51testing.com/html/05/n-7811105.html#1)
```cpp
#include <gtest/gtest.h>
TEST(TestSuiteName, TestName) {
    // подготовка данных
    int result = myFunc(2, 3);
    // проверка
    EXPECT_EQ(result, 5);
}
```


- **`TEST(TestSuiteName, TestName)`** — макрос, который создаёт тест. `TestSuiteName` группирует связанные тесты, `TestName` — имя конкретной проверки.[](https://sources.debian.org/src/chromium/150.0.7871.181-1~deb13u1/third_party/boringssl/src/third_party/googletest/docs/primer.md?pow_referer=#2)
- **`EXPECT_EQ(expected, actual)`** — проверяет, что два значения равны. Если нет — тест падает, но **продолжает** выполняться (нефатальный).[](https://github.com/echo-cool-coding/cool-coding/blob/main/docs/language/cpp/23-cpp-debugging-and-testing/7-cpp-unit-test.mdx#1)
- **`ASSERT_EQ(expected, actual)`** — то же самое, но при провале **немедленно выходит** из теста (фатальный).[](https://sources.debian.org/src/googletest/1.8.1-3/googletest/docs/primer.md?pow_referer=#2)

**Другие полезные проверки:**
```cpp
EXPECT_NE(a, b);      // a != b
EXPECT_LT(a, b);      // a < b
EXPECT_GT(a, b);      // a > b
EXPECT_TRUE(cond);    // условие истинно
EXPECT_FALSE(cond);   // условие ложно
EXPECT_STREQ(s1, s2); // C-строки равны по значению
```

**`ASSERT` vs `EXPECT`:** если после провала проверки продолжать бессмысленно (например, функция вернула `nullptr`, а ты собираешься разыменовывать) — используй `ASSERT`. Если можно проверить ещё что-то — `EXPECT`.[](https://sources.debian.org/src/googletest/1.8.1-3/googletest/docs/primer.md?pow_referer=#2)

**Про `ASSERT_EQ` и указатели:** `ASSERT_EQ` сравнивает **адреса**, а не значения. Для C-строк используй `ASSERT_STREQ`.[](https://sources.debian.org/src/googletest/1.8.1-3/googletest/docs/primer.md?pow_referer=#2)

### Как подключить Google Test через CMake

Самый простой способ — `FetchContent`. CMake сам скачает Google Test с GitHub и соберёт его:[](https://www.volcengine.com/article/454696#1)[](https://www.volcengine.com/article/2783774)
```cmake
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)  # для Windows
FetchContent_MakeAvailable(googletest)
```

Потом линкуешь тестовый исполняемый файл с `GTest::gtest_main` — и `main()` для тестов писать не нужно, Google Test предоставит свой.
## Как получить файлы
**Вариант 1 — клонировать репозиторий преподавателя:**
```bash
git clone <URL-репозитория-преподавателя>
cd <репозиторий>/testing-hw
```
**Вариант 2 — скачать только папку:** открой `testing-hw` на GitHub → кнопка `Code` → `Download ZIP`.
**Дальше — скопируй папку в свой репозиторий `cpp-homework-git`:**
```bash
cp -r testing-hw/ ~/путь/к/cpp-homework-git/
cd ~/путь/к/cpp-homework-git/testing-hw
```
## Что нужно сделать
В файлах `functions.hpp` и `functions.cpp` — **пять функций**. Три написаны правильно, две содержат **намеренные ошибки**. Функции могут вызывать друг друга (`average` использует `sum`).

| Функция | Что делает | Правильная? |
|:--|---|--:|
| `factorial(int n)` | `n!`. Для `n < 0` → `-1` | ✅ |
| `isPrime(int n)` | `true`, если `n` — простое | ❌ |
| `gcd(int a, int b)` | НОД (алгоритм Евклида) | ✅ |
| `sum(const std::vector<int>&)` | Сумма элементов | ✅ |
| `average(const std::vector<int>&)` | Среднее. Для пустого → `0.0` | ❌ |

**Твоя задача:** заполнить `test.cpp` (там `// TODO`). Тесты должны:
1. Для правильных функций — **проходить** и подтверждать корректность.
2. Для функций с ошибками — **падать** на тех входных данных, где ошибка проявляется.
## Сборка и запуск
```bash
cmake -S . -B build
cmake --build build
build\Debug\test_runner.exe
```
Google Test сам скачается через `FetchContent` при первой конфигурации (нужен интернет).
Вывод покажет, какие тесты прошли, какие упали:
```
[==========] Running 15 tests from 5 test suites.
[  PASSED  ] 13 tests.
[  FAILED  ] 2 tests.
[  FAILED  ] IsPrimeTest.One
[  FAILED  ] AverageTest.Fractional
```
**Ожидаемый результат:** 2 теста **должны упасть** — это баги, которые ты нашёл. Остальные — пройти.
Запустить только один тест:
```bash
build\Debug\test_runner.exe --gtest_filter=IsPrimeTest.One
```
## Сдача
```bash
git checkout -b feature/testing-hw
git add testing-hw/
git commit -m "ДЗ: модульное тестирование с Google Test"
git push -u origin feature/testing-hw
git checkout main
git merge feature/testing-hw
git push origin main
```
Папку `build/` не коммить. В `.gitignore` — строка `build/`.
Пришли ссылку на репозиторий и скриншот вывода тестов (видно, какие упали).