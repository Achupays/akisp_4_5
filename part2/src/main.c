#include <errno.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void multiply(size_t m, size_t n, size_t l,
              const int32_t *a, const int32_t *b, __int128 *c);

static bool parse_size(const char *text, size_t *value)
{
    if (*text < '0' || *text > '9')
        return false;
    char *end;
    errno = 0;
    uintmax_t parsed = strtoumax(text, &end, 10);
    if (errno || *end || parsed > SIZE_MAX)
        return false;
    *value = (size_t)parsed;
    return true;
}

static bool parse_bound(const char *text, int32_t *value)
{
    char *end;
    errno = 0;
    intmax_t parsed = strtoimax(text, &end, 10);
    if (errno || end == text || *end || parsed < INT32_MIN || parsed > INT32_MAX)
        return false;
    *value = (int32_t)parsed;
    return true;
}

static bool matrix_size(size_t rows, size_t cols, size_t width, size_t *count)
{
    if (rows && cols > SIZE_MAX / rows)
        return false;
    *count = rows * cols;
    return *count <= SIZE_MAX / width;
}

static void fill(int32_t *data, size_t count, int32_t low, int32_t high)
{
    _Static_assert(RAND_MAX >= 65535, "rand() must supply 16 bits per call");
    uint64_t span = (uint64_t)((int64_t)high - low) + 1;
    uint64_t limit = ((UINT64_C(1) << 32) / span) * span;

    for (size_t i = 0; i < count; ++i) {
        uint32_t bits;
        do {
            uint32_t upper = (uint32_t)rand() & UINT32_C(65535);
            uint32_t lower = (uint32_t)rand() & UINT32_C(65535);
            bits = (upper << 16) | lower;
        } while (bits >= limit);
        data[i] = (int32_t)((int64_t)low + (int64_t)(bits % span));
    }
}

static void print_input(const char *name, const int32_t *data,
                        size_t rows, size_t cols)
{
    printf("%s (%zu x %zu):\n", name, rows, cols);
    if (!cols)
        return;
    for (size_t i = 0; i < rows; ++i)
        for (size_t j = 0; j < cols; ++j)
            printf("%" PRId32 "%c", data[i * cols + j], j + 1 == cols ? '\n' : ' ');
}

static void print_integer(__int128 value)
{
    unsigned __int128 magnitude = (unsigned __int128)value;
    if (value < 0) {
        putchar('-');
        magnitude = 0 - magnitude;
    }

    char digits[39];
    size_t count = 0;
    do {
        digits[count++] = '0' + (char)(magnitude % 10);
        magnitude /= 10;
    } while (magnitude);

    while (count)
        putchar(digits[--count]);
}

static void print_output(const __int128 *data, size_t rows, size_t cols)
{
    printf("C (%zu x %zu):\n", rows, cols);
    if (!cols)
        return;
    for (size_t i = 0; i < rows; ++i)
        for (size_t j = 0; j < cols; ++j) {
            print_integer(data[i * cols + j]);
            putchar(j + 1 == cols ? '\n' : ' ');
        }
}

int main(int argc, char **argv)
{
    size_t m, n, l;
    int32_t low, high;
    if (argc != 6 || !parse_size(argv[1], &m) || !parse_size(argv[2], &n) ||
        !parse_size(argv[3], &l) || !parse_bound(argv[4], &low) ||
        !parse_bound(argv[5], &high) || low > high) {
        fputs("Usage: matrix M N L MIN MAX (M, N, L >= 0; INT32_MIN <= MIN <= MAX <= INT32_MAX)\n", stderr);
        return EXIT_FAILURE;
    }

    size_t ac, bc, cc;
    if (!matrix_size(m, n, sizeof(int32_t), &ac) ||
        !matrix_size(n, l, sizeof(int32_t), &bc) ||
        !matrix_size(m, l, sizeof(__int128), &cc)) {
        fputs("Matrix size does not fit in size_t.\n", stderr);
        return EXIT_FAILURE;
    }

    int32_t *a = ac ? malloc(ac * sizeof(*a)) : NULL;
    int32_t *b = bc ? malloc(bc * sizeof(*b)) : NULL;
    __int128 *c = cc ? malloc(cc * sizeof(*c)) : NULL;
    int status = EXIT_FAILURE;
    if ((ac && !a) || (bc && !b) || (cc && !c)) {
        fputs("Not enough memory for the matrices.\n", stderr);
    } else {
        srand((unsigned)time(NULL));
        fill(a, ac, low, high);
        fill(b, bc, low, high);
        print_input("A", a, m, n);
        print_input("B", b, n, l);
        multiply(m, n, l, a, b, c);
        print_output(c, m, l);
        status = fflush(stdout) == EOF || ferror(stdout) ? EXIT_FAILURE : EXIT_SUCCESS;
    }
    free(a);
    free(b);
    free(c);
    return status;
}
