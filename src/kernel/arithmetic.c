#include <kernel/arithmetic.h>
#include <arch/x86/keyboard.h>
#include <kernel/console.h>
#include <kernel/scheduler.h>
#include <stdint.h>
#include <string.h>

#define LINE_BUFFER_SIZE 128

static int parse_number(const char *line, size_t length, size_t *index, int32_t *out)
{
    while (*index < length && line[*index] == ' ') {
        (*index)++;
    }

    if (*index >= length) {
        return -1;
    }

    int sign = 1;
    if (line[*index] == '+') {
        (*index)++;
    } else if (line[*index] == '-') {
        sign = -1;
        (*index)++;
    }

    if (*index >= length || line[*index] < '0' || line[*index] > '9') {
        return -1;
    }

    int32_t value = 0;
    while (*index < length && line[*index] >= '0' && line[*index] <= '9') {
        int digit = line[*index] - '0';
        value = (int32_t)(value * 10 + digit);
        (*index)++;
    }

    *out = (int32_t)(sign * value);
    return 0;
}

static int parse_expression(const char *line, size_t length, int32_t *lhs, int32_t *rhs, char *op)
{
    size_t index = 0;
    if (parse_number(line, length, &index, lhs) != 0) {
        return -1;
    }

    while (index < length && line[index] == ' ') {
        index++;
    }

    if (index >= length) {
        return -1;
    }

    char operator = line[index];
    if (operator != '+' && operator != '-' && operator != '*' && operator != '/') {
        return -1;
    }
    index++;

    while (index < length && line[index] == ' ') {
        index++;
    }

    if (parse_number(line, length, &index, rhs) != 0) {
        return -1;
    }

    while (index < length && line[index] == ' ') {
        index++;
    }

    if (index != length) {
        return -1;
    }

    *op = operator;
    return 0;
}

static void arithmetic_shell_thread(void *arg)
{
    (void)arg;

    console_printf("Shell aritmetica lista. Escribe expresiones como '12 + 5' o '6 * 7'.\n");

    char line[LINE_BUFFER_SIZE];

    for (;;) {
        console_printf("> ");
        size_t length = 0;

        for (;;) {
            int ch = keyboard_read_char_blocking();
            if (ch < 0) {
                continue;
            }

            char c = (char)ch;

            if (c == '\r') {
                continue;
            }

            if (c == '\n') {
                console_printf("\n");
                break;
            }

            if (c == '\b') {
                if (length > 0) {
                    length--;
                    console_printf("\b \b");
                }
                continue;
            }

            if (length + 1 < LINE_BUFFER_SIZE) {
                line[length++] = c;
                console_printf("%c", c);
            }
        }

        if (length == 0) {
            continue;
        }

        line[length] = '\0';

        int32_t lhs = 0;
        int32_t rhs = 0;
        char op = 0;

        if (parse_expression(line, length, &lhs, &rhs, &op) != 0) {
            console_printf("Entrada invalida. Usa 'numero +/-/*// numero'.\n");
            continue;
        }

        int32_t result = 0;
        switch (op) {
        case '+':
            result = lhs + rhs;
            break;
        case '-':
            result = lhs - rhs;
            break;
        case '*':
            result = lhs * rhs;
            break;
        case '/':
            if (rhs == 0) {
                console_printf("Error: division entre cero.\n");
                continue;
            }
            result = lhs / rhs;
            break;
        default:
            console_printf("Operador desconocido.\n");
            continue;
        }

        console_printf("= %d\n", result);
    }
}

void arithmetic_shell_start(void)
{
    thread_create("calc", arithmetic_shell_thread, NULL);
}
