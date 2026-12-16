#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Вихідна функція (Варіант 1)
double f(double x) {
    return pow(x, 4) - 5.0 * pow(x, 3) - 0.25 * pow(x, 2) + 2.0;
}

// Перша похідна (потрібна для перевірки єдиності кореня)
double df(double x) {
    return 4.0 * pow(x, 3) - 15.0 * pow(x, 2) - 0.5 * x;
}

// Перевірка інтервалу [a, b] на наявність єдиного кореня
int check_interval(double a, double b) {
    if (a >= b) {
        printf("Pomylka: liva mezha maye buty menshoyu za pravu!\n");
        return 0;
    }
    // Якщо знаки на кінцях однакові, кореня немає (або їх парна кількість)
    if (f(a) * f(b) >= 0) {
        printf("Pomylka: na promizhku [%.4lf, %.4lf] nemaye korenya abo yikh parna kilkist (f(a)*f(b) >= 0).\n", a, b);
        return 0;
    }
    // Перевіряємо, чи не змінює похідна знак (умова монотонності)
    int steps = 1000;
    double h = (b - a) / steps;
    double sign = df(a);
    for (int i = 1; i <= steps; i++) {
        if (sign * df(a + i * h) <= 0) {
            printf("Poperedzhennya: pokhidna zminyuye znak na promizhku. Korin mozhe buty ne yedynyy!\n");
            return 1;
        }
    }
    printf("Perevirka uspishna: na promizhku [%.4lf, %.4lf] isnuye yedynyy korin.\n", a, b);
    return 1;
}

// Метод половинного ділення (бісекції)
void bisection_method(double a, double b, double eps, int max_iter, int debug) {
    clock_t start = clock(); // Засікаємо час старту
    double c = a;
    int iter = 0;
    int limit = max_iter;
    int ignore_limit = 0;

    // Ділимо відрізок навпіл, поки його половина більша за похибку eps
    while ((b - a) / 2.0 > eps) {
        iter++;
        c = (a + b) / 2.0; // Середина відрізка

        // Виведення проміжних значень у режимі налагодження
        if (debug) {
            printf("Iter %3d | a = %.6lf | b = %.6lf | x = %.6lf | f(x) = %.6e\n", iter, a, b, c, f(c));
        }

        // Обираємо ту половину відрізка, на кінцях якої функція має різні знаки
        if (fabs(f(c)) < 1e-15) {
            break;
        } else if (f(a) * f(c) < 0) {
            b = c;
        } else {
            a = c;
        }

        // Обробка перевищення ліміту ітерацій
        if (!ignore_limit && iter >= limit) {
            int choice;
            printf("\nDosyahnuto limitu iteratsiy (%d). Potochne x = %.8lf, f(x) = %.8e\n", limit, c, f(c));
            printf("Oberit diyu:\n");
            printf("1 - prodovzhyty z takoyu zh kilkistyu iteratsiy (+%d)\n", max_iter);
            printf("2 - vykonaty prohramu do kintsya, poky ne bude znaydeno korin\n");
            printf("3 - vyyty iz prohramy, vyvivshy promizhnyy rezultat\n");
            printf("Vash vybir: ");
            scanf("%d", &choice);

            if (choice == 1) {
                limit += max_iter; // Збільшуємо ліміт
            } else if (choice == 2) {
                ignore_limit = 1;  // Вимикаємо обмеження
            } else {
                // Достроковий вихід із виведенням проміжного результату
                clock_t end = clock();
                double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
                printf("\n[Zupyneno korystuvachem]\nPromizhnyy korin: %.8lf\nf(x) = %.8e\nIteratsiy: %d\nChas: %.6lf sek\n", c, f(c), iter, time_spent);
                return;
            }
        }
    }

    c = (a + b) / 2.0; // Підсумкове наближення кореня
    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\n--- Rezultat (Metod polovynnoho dilennya) ---\n");
    printf("Znaydenyy korin x = %.8lf\n", c);
    printf("Znachennya funktsiyi f(x) = %.8e\n", f(c));
    printf("Kilkist iteratsiy: %d\n", iter);
    printf("Vytrachenyy chas: %.6lf sek\n", time_spent);
}

// Метод хорд
void chord_method(double a, double b, double eps, int max_iter, int debug) {
    clock_t start = clock();
    double x_prev = a;
    double x_curr = b;
    int iter = 0;
    int limit = max_iter;
    int ignore_limit = 0;

    // Уточнюємо корінь, поки різниця між сусідніми наближеннями більша за eps
    while (fabs(x_curr - x_prev) > eps) {
        iter++;
        x_prev = x_curr;
        // Формула перетину хорди з віссю OX
        x_curr = a - f(a) * (b - a) / (f(b) - f(a));

        if (debug) {
            printf("Iter %3d | a = %.6lf | b = %.6lf | x = %.6lf | f(x) = %.6e\n", iter, a, b, x_curr, f(x_curr));
        }

        // Зсуваємо ту межу інтервалу, де знак функції збігається з f(x_curr)
        if (fabs(f(x_curr)) < 1e-15) {
            break;
        } else if (f(a) * f(x_curr) < 0) {
            b = x_curr;
        } else {
            a = x_curr;
        }

        // Обробка перевищення ліміту ітерацій
        if (!ignore_limit && iter >= limit) {
            int choice;
            printf("\nDosyahnuto limitu iteratsiy (%d). Potochne x = %.8lf, f(x) = %.8e\n", limit, x_curr, f(x_curr));
            printf("Oberit diyu:\n");
            printf("1 - prodovzhyty z takoyu zh kilkistyu iteratsiy (+%d)\n", max_iter);
            printf("2 - vykonaty prohramu do kintsya, poky ne bude znaydeno korin\n");
            printf("3 - vyyty iz prohramy, vyvivshy promizhnyy rezultat\n");
            printf("Vash vybir: ");
            scanf("%d", &choice);

            if (choice == 1) {
                limit += max_iter;
            } else if (choice == 2) {
                ignore_limit = 1;
            } else {
                clock_t end = clock();
                double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
                printf("\n[Zupyneno korystuvachem]\nPromizhnyy korin: %.8lf\nf(x) = %.8e\nIteratsiy: %d\nChas: %.6lf sek\n", x_curr, f(x_curr), iter, time_spent);
                return;
            }
        }
    }

    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\n--- Rezultat (Metod khord) ---\n");
    printf("Znaydenyy korin x = %.8lf\n", x_curr);
    printf("Znachennya funktsiyi f(x) = %.8e\n", f(x_curr));
    printf("Kilkist iteratsiy: %d\n", iter);
    printf("Vytrachenyy chas: %.6lf sek\n", time_spent);
}

int main() {
    int method, debug, max_iter;
    double a, b, eps;

    // Головний цикл текстового меню
    while (1) {
        printf("\n================ MENU ================\n");
        printf("1 - Metod polovynnoho dilennya\n");
        printf("2 - Metod khord\n");
        printf("0 - Vykhid\n");
        printf("Oberit metod rozvyazannya: ");
        if (scanf("%d", &method) != 1 || method == 0) {
            break;
        }

        if (method != 1 && method != 2) {
            printf("Nevirnyy vybir!\n");
            continue;
        }

        // Введення меж та перевірка інтервалу
        printf("Vvedit livu mezhu promizhku (a): ");
        scanf("%lf", &a);
        printf("Vvedit pravu mezhu promizhku (b): ");
        scanf("%lf", &b);

        if (!check_interval(a, b)) {
            continue;
        }

        // Введення параметрів точності, ліміту ітерацій та режиму налагодження
        printf("Vvedit pokhybku obchyslennya (napryklad, 0.0001): ");
        scanf("%lf", &eps);
        printf("Vvedit maksymalnu kilkist iteratsiy: ");
        scanf("%d", &max_iter);
        printf("Uvimknuty rezhym nalahodzhennya? (1 - tak, 0 - ni): ");
        scanf("%d", &debug);

        // Запуск обраного методу
        if (method == 1) {
            bisection_method(a, b, eps, max_iter, debug);
        } else {
            chord_method(a, b, eps, max_iter, debug);
        }
    }

    return 0;
}
