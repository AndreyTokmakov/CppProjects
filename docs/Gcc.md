### Основные группы предупреждений `-Wall`

Ниже основные предупреждения, которые входят в `-Wall` (актуально для GCC 15.x).

| Warning | Что проверяет |
|---|---|
| `-Waddress` | Подозрительное использование адресов в условиях |
| `-Warray-bounds` | Выход за границы массива |
| `-Warray-compare` | Некорректное сравнение массивов |
| `-Wbool-compare` | Подозрительные сравнения `bool` |
| `-Wbool-operation` | Подозрительные операции с `bool` |
| `-Wcast-align` | Потенциально некорректное выравнивание при cast |
| `-Wchar-subscripts` | Использование `char` как индекса массива |
| `-Wcomment` | Подозрительные комментарии |
| `-Wconversion-null` | Некорректное преобразование `NULL` |
| `-Wdangling-else` | Неоднозначное расположение `else` |
| `-Wdelete-non-virtual-dtor` | Удаление объекта через базовый класс без virtual destructor |
| `-Wdouble-promotion` | Неявное преобразование `float` в `double` |
| `-Wduplicated-branches` | Одинаковые ветки `if/else` |
| `-Wduplicated-cond` | Повторяющиеся условия |
| `-Wempty-body` | Пустые тела управляющих конструкций |
| `-Wenum-compare` | Сравнение различных enum |
| `-Wextra` | Не входит в `-Wall`, отдельная группа |
| `-Wformat` | Ошибки форматирования printf/scanf |
| `-Wimplicit-fallthrough` | Неявный fallthrough в switch |
| `-Winit-self` | Инициализация переменной самой собой |
| `-Wlogical-not-parentheses` | Подозрительное использование `!` |
| `-Wlogical-op` | Подозрительные логические операции |
| `-Wmaybe-uninitialized` | Возможное использование неинициализированных переменных |
| `-Wmemset-elt-size` | Ошибочный размер элемента в memset |
| `-Wmisleading-indentation` | Вводящие в заблуждение отступы |
| `-Wmissing-braces` | Отсутствующие фигурные скобки при инициализации |
| `-Wmissing-include-dirs` | Отсутствующие include-директории |
| `-Wmultistatement-macros` | Макросы с несколькими инструкциями |
| `-Wnarrowing` | Сужающие преобразования |
| `-Wnonnull` | Передача null в аргумент, который не должен быть null |
| `-Wnonnull-compare` | Сравнение nonnull-параметра с null |
| `-Wparentheses` | Подозрительные выражения с операторами |
| `-Wpointer-arith` | Арифметика указателей |
| `-Wreorder` | Несоответствие порядка инициализации полей |
| `-Wrestrict` | Потенциально некорректное использование restrict |
| `-Wreturn-type` | Отсутствующий или некорректный return |
| `-Wsequence-point` | Нарушение правил sequence point |
| `-Wshadow` | Не входит в `-Wall` |
| `-Wsign-compare` | Сравнение signed и unsigned |
| `-Wsizeof-array-div` | Ошибочное деление на sizeof массива |
| `-Wsizeof-pointer-div` | Деление на sizeof указателя |
| `-Wsizeof-pointer-memaccess` | Подозрительное использование sizeof указателя |
| `-Wstrict-aliasing` | Нарушение strict aliasing |
| `-Wstringop-overflow` | Потенциальное переполнение при операциях со строками |
| `-Wswitch` | Неполная обработка enum в switch |
| `-Wtautological-compare` | Тавтологические сравнения |
| `-Wtrigraphs` | Использование trigraphs |
| `-Wtype-limits` | Сравнения, которые всегда true/false |
| `-Wuninitialized` | Использование неинициализированных переменных |
| `-Wunused` | Неиспользуемые переменные, функции, параметры и т. д. |
| `-Wvla` | Использование Variable Length Arrays |
| `-Wvolatile` | Подозрительные операции с volatile |
| `-Wzero-as-null-pointer-constant` | Использование `0` вместо `nullptr` |

Это не исчерпывающий перечень: состав `-Wall` зависит от версии GCC, языка и архитектуры.

---

### Как получить полный список для установленного GCC

Самый надёжный способ — запросить непосредственно компилятор:

```bash
gcc -Q --help=warnings -Wall
```

Выведет все известные GCC предупреждения и их состояние.

Чтобы отфильтровать включённые:

```bash
gcc -Q --help=warnings -Wall | grep '\[enabled\]'
```

Для C++:

```bash
g++ -Q --help=warnings -Wall
```

---

### Рекомендованный набор для C++23/26

```cmake
target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Wconversion
    -Wsign-conversion
    -Wshadow
    -Wformat=2
    -Wundef
    -Wcast-qual
    -Wcast-align
    -Wnull-dereference
    -Wdouble-promotion
    -Wimplicit-fallthrough
    -Werror=return-type
)
```

Несколько замечаний:

- `-Wall` — базовые предупреждения.
- `-Wextra` — дополнительные проверки.
- `-Wpedantic` — соответствие стандарту языка.
- `-Wconversion` — неявные преобразования типов.
- `-Wsign-conversion` — преобразования signed/unsigned.
- `-Wshadow` — затенение переменных.
- `-Wformat=2` — расширенные проверки форматирования.
