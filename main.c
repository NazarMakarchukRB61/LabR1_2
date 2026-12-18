
#include <stdio.h>

/*
[Математичний рівень]
Побудова таблиці значень функції варіанта 9:
f(x) = 4 * (x/10 - 2)^3 - 15*x + 12.

[Алгоритмічний рівень]
Вибір способу введення початкових даних, обчислення кроку
або кількості точок, побудова таблиці та пошук проміжків,
на кінцях яких функція має різні знаки.

[Програмний рівень]
Введення і перевірка даних, обчислення значень функції,
виведення таблиці частинами та визначення проміжків зміни знака.
*/
int main()
{
    /**
     * @brief Обчислює значення функції варіанта 9.
     * @param x Значення аргументу.
     * @return Значення функції f(x).
     */
    double function_value(double x);

    double x1, x2, delta;
    double x, y, previous_x, previous_y;
    char key;
    int mode, n, i;
    int found = 0;

    printf("Variant 9: f(x) = 4 * (x / 10 - 2)^3 - 15 * x + 12\n");

    printf("\nChoose input method:\n");
    printf("1 - X1, X2 and number of points N\n");
    printf("2 - X1, X2 and step delta\n");
    printf("Your choice: ");

    if (scanf("%d", &mode) != 1 || mode < 1 || mode > 2)
    {
        printf("Incorrect input method.\n");
        return 1;
    }

    printf("Enter X1: ");
    if (scanf("%lf", &x1) != 1) return 1;

    printf("Enter X2: ");
    if (scanf("%lf", &x2) != 1) return 1;

    if (x1 >= x2)
    {
        printf("X1 must be less than X2.\n");
        return 1;
    }

    if (mode == 1)
    {
        printf("Enter number of points N: ");

        if (scanf("%d", &n) != 1 || n < 2 || n > 100000)
        {
            printf("Incorrect number of points.\n");
            return 1;
        }

        delta = (x2 - x1) / (n - 1);
    }
    else
    {
        printf("Enter step delta: ");

        if (scanf("%lf", &delta) != 1 || delta <= 0.0)
        {
            printf("Incorrect step.\n");
            return 1;
        }

        n = (int)((x2 - x1) / delta + 1e-9) + 1;

        if (n < 2 || n > 100000)
        {
            printf("Incorrect number of points for this step.\n");
            return 1;
        }
    }

    // Прибираємо символ переходу на новий рядок після введення.
    scanf("%*c");

    printf("\nX1 = %.2f, X2 = %.2f, delta = %.6f, N = %d\n",
           x1, x2, delta, n);

    printf("+---+----------------------+----------------------------+\n");
    printf("|%3s|%22s|%28s|\n", "N", "X", "F(X)");
    printf("+---+----------------------+----------------------------+\n");

    // Виведення таблиці частинами по 9 рядків.
    for (i = 0; i < n; i++)
    {
        x = x1 + i * delta;
        y = function_value(x);

        printf("|%3d|%22.2f|%28.2f|\n", i + 1, x, y);
        printf("+---+----------------------+----------------------------+\n");

        if ((i + 1) % 9 == 0 && i + 1 < n)
        {
            if (i == 8)
                printf("Press ENTER to Continue...");

            scanf("%c", &key);

            if (i == 8)
                printf("\r                            \r");
        }
    }

    // Пошук проміжків зміни знака функції.
    printf("\nIntervals where the function changes sign:\n");

    previous_x = x1;
    previous_y = function_value(previous_x);

    if (previous_y == 0.0)
    {
        printf("f(x) = 0 at x = %.6f\n", previous_x);
        found = 1;
    }

    for (i = 1; i < n; i++)
    {
        x = x1 + i * delta;
        y = function_value(x);

        if (y == 0.0)
        {
            printf("f(x) = 0 at x = %.6f\n", x);
            found = 1;
        }
        else if ((previous_y < 0.0 && y > 0.0) ||
                 (previous_y > 0.0 && y < 0.0))
        {
            printf("[%.6f; %.6f]\n", previous_x, x);
            found = 1;
        }

        previous_x = x;
        previous_y = y;
    }

    if (found == 0)
        printf("No sign changes were found in the entered range.\n");

    return 0;
}

// Обчислення значення функції для варіанта 9.
double function_value(double x)
{
    double t = x / 10.0 - 2.0;

    return 4.0 * t * t * t - 15.0 * x + 12.0;
}
