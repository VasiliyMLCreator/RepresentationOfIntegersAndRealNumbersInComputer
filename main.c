#include <float.h>
#include <ctype.h>
#include <inttypes.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

_Static_assert(sizeof(double) == sizeof(uint64_t), "double must be 64-bit");
_Static_assert(FLT_RADIX == 2 && DBL_MANT_DIG == 53 && DBL_MAX_EXP == 1024,
               "double must use binary64");

static uint32_t add(uint32_t a, uint32_t b) {
    while (b != 0) {
        uint32_t c = (a & b) << 1;
        a ^= b;
        b = c;
    }
    return a;
}

static int64_t value(uint32_t a) {
    if (a & UINT32_C(0x80000000)) {
        return (int64_t)a - INT64_C(4294967296);
    }
    return a;
}

static void bits(uint32_t a) {
    for (int i = 31; i >= 0; --i) {
        putchar((int)((a >> i) & 1u) + '0');
    }
    putchar('\n');
}

static double trunc_bits(double x) {
    uint64_t u;
    memcpy(&u, &x, sizeof u);
    int e = (int)((u >> 52) & UINT64_C(0x7ff));
    if (e == 0x7ff || e >= 1023 + 52) {
        return x;
    }
    if (e < 1023) {
        u &= UINT64_C(0x8000000000000000);
    } else {
        u &= ~((UINT64_C(1) << (52 - (e - 1023))) - 1);
    }
    memcpy(&x, &u, sizeof x);
    return x;
}

static int end_number(void) {
    int c = fgetc(stdin);
    return c == EOF || isspace((unsigned char)c);
}

int main(void) {
    int n;
    printf("Выберите задачу: 1 — сложение целых, 2 — отбрасывание дробной части: ");
    if (fscanf(stdin, "%1d", &n) != 1 || !end_number()) {
        puts("Ошибка ввода.");
        return 1;
    }
    if (n == 1) {
        int64_t a, b;
        printf("Введите неотрицательное и отрицательное целые числа: ");
        if (fscanf(stdin, "%11" SCNd64, &a) != 1 || !end_number() ||
            fscanf(stdin, "%11" SCNd64, &b) != 1 || !end_number() ||
            a < 0 || a > INT32_MAX || b < INT32_MIN || b >= 0) {
            puts("Ошибка: допустимые диапазоны: 0..2147483647 и -2147483648..-1.");
            return 1;
        }
        uint32_t ua = (uint32_t)a;
        uint32_t ub = (uint32_t)b;
        uint32_t s = add(ua, ub);
        printf("Первое число:  ");
        bits(ua);
        printf("Второе число:  ");
        bits(ub);
        printf("Сумма в коде:  ");
        bits(s);
        printf("Сумма: %" PRId64 "\n", value(s));
    } else if (n == 2) {
        double x;
        printf("Введите вещественное число: ");
        if (fscanf(stdin, "%lf", &x) != 1 || !end_number() || !isfinite(x)) {
            puts("Ошибка ввода.");
            return 1;
        }
        printf("Результат: %.17g\n", trunc_bits(x));
    } else {
        puts("Неизвестная задача.");
        return 1;
    }
    return 0;
}
