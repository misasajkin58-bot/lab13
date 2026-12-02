#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <locale.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define NAME_SIZE 100       // размер строки для имени (в байтах)
#define LETTERS   400       // размер массива букв
#define BUF_SIZE  1000      // размер строки для результата (в байтах)
#define LINE_LEN  40        // нужная длина строки в задании 1.3

// В кодировке UTF-8 латинская буква занимает 1 байт, а русская - 2 байта,
// поэтому для работы с отдельными буквами строка переводится в массив кодов:
// одна ячейка массива w[] - одна буква.
int Decode(const char *s, unsigned int *w) {
    const unsigned char *p = (const unsigned char*)s;
    int n = 0;

    while (*p) {
        if (*p < 0x80) {
            w[n++] = *p;
            p++;
        }
        else if ((*p & 0xE0) == 0xC0 && (p[1] & 0xC0) == 0x80) {
            w[n++] = ((*p & 0x1F) << 6) | (p[1] & 0x3F);
            p += 2;
        }
        else {
            w[n++] = '?';
            p++;
        }
    }
    return n;
}

// Обратный перевод: массив букв w[] из n элементов -> строка s
void Encode(const unsigned int *w, int n, char *s) {
    int k = 0;

    for (int i = 0; i < n; i++) {
        if (w[i] < 0x80)
            s[k++] = (char)w[i];
        else {
            s[k++] = (char)(0xC0 | (w[i] >> 6));
            s[k++] = (char)(0x80 | (w[i] & 0x3F));
        }
    }
    s[k] = '\0';
}

// Работа с регистром для латиницы и кириллицы
int IsUpper(unsigned int c) {
    return (c >= 'A' && c <= 'Z') || (c >= 0x0410 && c <= 0x042F) || c == 0x0401;
}

unsigned int ToUpper(unsigned int c) {
    if (c >= 'a' && c <= 'z') return c - 32;
    if (c >= 0x0430 && c <= 0x044F) return c - 32;
    if (c == 0x0451) return 0x0401;     // ё -> Ё
    return c;
}

unsigned int ToLower(unsigned int c) {
    if (c >= 'A' && c <= 'Z') return c + 32;
    if (c >= 0x0410 && c <= 0x042F) return c + 32;
    if (c == 0x0401) return 0x0451;     // Ё -> ё
    return c;
}

// Буква 'а' (русская и латинская, любого регистра)
int IsLetterA(unsigned int c) {
    return c == 'a' || c == 'A' || c == 0x0430 || c == 0x0410;
}

void ReadName(char *name) {
    puts("Пожалуйста, введите ваше имя: ");
    scanf("%49s", name);
}

// Вывод приветствия для имени, заданного массивом букв
void PrintGreeting(const unsigned int *w, int n) {
    char name[BUF_SIZE];

    Encode(w, n, name);
    printf("Привет, %s!\n", name);
}

// Задание 1: приветствие
void Task1() {
    char name[NAME_SIZE], greeting[BUF_SIZE];
    unsigned int w[LETTERS];
    int n, len;

    printf("\nЗадание 1\n");
    ReadName(name);

    // 1.1 Обычное приветствие
    strcpy(greeting, "Привет, ");
    strcat(greeting, name);
    strcat(greeting, "!");
    printf("\n1.1: ");
    puts(greeting);

    // 1.2 Имя заглавными буквами
    n = Decode(name, w);
    for (int i = 0; i < n; i++)
        w[i] = ToUpper(w[i]);
    printf("1.2: ");
    PrintGreeting(w, n);

    // 1.3 Добавляем восклицательные знаки до длины строки 40 символов
    len = Decode(greeting, w);
    while (len < LINE_LEN) {
        strcat(greeting, "!");
        len++;
    }
    printf("1.3: ");
    puts(greeting);
    printf("     длина строки = %d символов\n", len);
}

// Задание 2: варианты преобразования имени.
// w - исходное имя (n букв), r - результат, возвращается длина результата.
int Variant(int k, const unsigned int *w, int n, unsigned int *r) {
    int m = 0;

    switch (k) {
    case 1:     // удваивается последняя буква
        for (int i = 0; i < n; i++)
            r[m++] = w[i];
        if (n > 0)
            r[m++] = w[n - 1];
        break;

    case 2:     // первая буква строчная, остальные прописные
        for (int i = 0; i < n; i++)
            r[m++] = (i == 0) ? ToLower(w[i]) : ToUpper(w[i]);
        break;

    case 3:     // первые две буквы меняются местами
        for (int i = 0; i < n; i++)
            r[m++] = w[i];
        if (n >= 2) {
            r[0] = w[1];
            r[1] = w[0];
        }
        break;

    case 4:     // перед последней буквой символ подчеркивания
        for (int i = 0; i < n; i++) {
            if (i == n - 1)
                r[m++] = '_';
            r[m++] = w[i];
        }
        break;

    case 5:     // имя наоборот: Оля-Яло
        for (int i = 0; i < n; i++)
            r[m++] = w[i];
        r[m++] = '-';
        for (int i = n - 1; i >= 0; i--)
            r[m++] = (i == n - 1) ? ToUpper(w[i]) : ToLower(w[i]);
        break;

    case 6:     // исчезает вторая буква
        for (int i = 0; i < n; i++)
            if (i != 1)
                r[m++] = w[i];
        break;

    case 7:     // первая половина букв строчные, остальные заглавные
        for (int i = 0; i < n; i++)
            r[m++] = (i < n / 2) ? ToLower(w[i]) : ToUpper(w[i]);
        break;

    case 8:     // три первые буквы и три точки, остальное не выводится
        for (int i = 0; i < n && i < 3; i++)
            r[m++] = w[i];
        for (int i = 0; i < 3; i++)
            r[m++] = '.';
        break;

    case 9:     // после каждой буквы пробел
        for (int i = 0; i < n; i++) {
            r[m++] = w[i];
            r[m++] = ' ';
        }
        break;

    case 10:    // вместо буквы 'а' символ @
        for (int i = 0; i < n; i++)
            r[m++] = IsLetterA(w[i]) ? '@' : w[i];
        break;

    case 11:    // предпоследняя буква заменяется тире
        for (int i = 0; i < n; i++)
            r[m++] = (i == n - 2) ? '-' : w[i];
        break;

    case 12:    // заглавная буква утраивается
        for (int i = 0; i < n; i++) {
            r[m++] = w[i];
            if (IsUpper(w[i])) {
                r[m++] = w[i];
                r[m++] = w[i];
            }
        }
        break;
    }
    return m;
}

void Task2() {
    char name[NAME_SIZE];
    unsigned int w[LETTERS], r[LETTERS];
    int n, m;

    printf("\nЗадание 2\n");
    ReadName(name);
    n = Decode(name, w);

    printf("\nИсходный вариант: ");
    PrintGreeting(w, n);
    printf("\n");

    for (int k = 1; k <= 12; k++) {
        m = Variant(k, w, n, r);
        printf("%2d) ", k);
        PrintGreeting(r, m);
    }
}

// Задание 3 (ДЗ), вариант 22: все последовательные пробелы заменяются одним.
// Пробел - однобайтовый символ, поэтому строку можно обрабатывать по байтам.
void CollapseSpaces(char *s) {
    int i = 0, j = 0;

    while (s[i] != '\0') {
        // пропускаем пробел, если перед ним в результате уже стоит пробел
        if (!(s[i] == ' ' && j > 0 && s[j - 1] == ' '))
            s[j++] = s[i];
        i++;
    }
    s[j] = '\0';
}

void DZ() {
    char str[BUF_SIZE];
    int c;

    printf("\nЗадание 3 (ДЗ). Замена последовательных пробелов одним\n");

    // очищаем буфер ввода от символа конца строки после выбора пункта меню
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    printf("Введите строку: ");
    if (fgets(str, sizeof(str), stdin) == NULL)
        return;
    str[strcspn(str, "\n")] = '\0';   // убираем символ конца строки

    printf("Исходная строка: [%s]\n", str);
    CollapseSpaces(str);
    printf("Результат:       [%s]\n", str);
}

int main() {
    int n;

#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    setlocale(LC_ALL, "RU");

    do {
        printf("\nПрактическая работа №13");
        printf("\n1 - Задание 1");
        printf("\n2 - Задание 2");
        printf("\n3 - Задание 3 (ДЗ)");
        printf("\n0 - выход\n");
        printf("Выберите пункт: ");

        if (scanf("%d", &n) != 1)
            return 1;

        switch (n) {
        case 1: Task1(); break;
        case 2: Task2(); break;
        case 3: DZ(); break;
        case 0: printf("Выход\n"); break;
        default: printf("Нет такого пункта\n");
        }

    } while (n != 0);

    return 0;
}
