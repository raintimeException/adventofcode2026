#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

char *slurp_file(const char *file_path, size_t *size);

int get_sz(char *s)
{
    int sz = 0;
    for (int i = 0; s[i] != '\0'; ++i) {
        if (s[i] == '\n') {
            sz++;
        }
    }
    return sz;
}

int **fill_with_zeros_and_ones(int y, int x, int arr[y][x], char *s)
{
    int xx, yy;
    xx = yy = 0;
    for (int i = 0; s[i] != '\0'; ++i) {
        if (s[i] == '\n') {
            yy++;
            xx = 0;
        }
        if (s[i] == '#') {
            arr[yy][xx] = 1;
            xx++;
        } else if (s[i] == '.') {
            arr[yy][xx] = 0;
            xx++;
        }
    }
    return (int **)arr;
}

int cs(char *s)
{
    int x, y;
    y = get_sz(s);
    x = y;
    int arr[y][x];
    int count = 0;

    fill_with_zeros_and_ones(y, x, arr, s);
    for (int i = 0; i < y; i++) {
        for (int j = 0; j < x; ++j) {
            fprintf(stderr, "%d", arr[i][j]);
        }
        fprintf(stderr, "\n");
    }

    int border = y;
    for (int i = 0; i < y; i++) {
        for (int j = 0; j < x; ++j) {
            if (arr[i][j] != 1)
                continue;

            for (int k = 1; k < border - j; ++k) {
                if (arr[i + k][j + k] == 1) {
                    int px = j + k;
                    int py = i + k;
                    if (arr[py][j] && arr[i][px]) {
                        fprintf(stderr, "%d\n", arr[i][j]);
                        fprintf(stderr, "%d\n", arr[i + k][j + k]);
                        fprintf(stderr, "%d\n", arr[py][j]);
                        fprintf(stderr, "%d\n", arr[i][px]);
                        fprintf(stderr, ">>>\n");
                        count++;
                        fprintf(stderr, "count: %d\n", count);
                        fprintf(stderr, "x: %d\n", x);
                        fprintf(stderr, "y: %d\n", y);
                    }
                }
            }
        }
    }


    return count;
}

int main(void)
{
#if 0
    // these are with one square
    char *sample1 =
"#...#\n"
".....\n"
".....\n"
".....\n"
"#...#\n";

    fprintf(stderr, "%s", sample1);
    fprintf(stderr, "\n");
    assert(1 == cs(sample1));

    char *sample2 = 
".#..#\n"
".....\n"
".....\n"
".#..#\n"
".....\n";
    fprintf(stderr, "%s", sample2);
    fprintf(stderr, "\n");
    fprintf(stderr, "%d\n", cs(sample2));
    assert(1 == cs(sample2));

    char *sample3 = 
".....\n"
".....\n"
".##..\n"
".##..\n"
".....\n";
    fprintf(stderr, "%s", sample3);
    fprintf(stderr, "\n");
    assert(1 == cs(sample3));

    char *sample4 = 
"#.###\n"
".##.#\n"
"##.##\n"
".#.#.\n"
".##.#\n";
    fprintf(stderr, "%s", sample4);
    fprintf(stderr, "\n");
    fprintf(stderr, ">> %d\n", cs(sample4));
    assert(1 == cs(sample4));

    // these are with 2 squares
    char *sample5 =
"#..#\n"
".##.\n"
".##.\n"
"#..#\n";
    fprintf(stderr, "%s", sample5);
    fprintf(stderr, "\n");
    assert(2 == cs(sample5));

    char *sample6 =
"#...#\n"
".....\n"
"..#.#\n"
".....\n"
"#.#.#\n";
    fprintf(stderr, "%s", sample6);
    fprintf(stderr, "\n");
    assert(2 == cs(sample6));

    char *sample7 =
"#...#..\n"
".......\n"
"..#...#\n"
".......\n"
"#...#..\n"
".......\n"
"..#...#\n";
    fprintf(stderr, "%s", sample7);
    fprintf(stderr, "\n");
    assert(2 == cs(sample7));

    char *sample8 =
".##..\n"
".##.#\n"
".....\n"
"#.##.\n"
"..##.\n";
    fprintf(stderr, "%s", sample8);
    fprintf(stderr, "\n");
    assert(2 == cs(sample8));

    // this one has 5, (4 small and 1 big one)
    char *sample9 =
"#.#.#\n"
".....\n"
"#.#.#\n"
".....\n"
"#.#.#\n";
    fprintf(stderr, "%s", sample9);
    fprintf(stderr, "\n");
    fprintf(stderr, ">>>>%d", cs(sample9));
    assert(5 == cs(sample9));

    // 30
    char *sample10 =
"#####\n"
"#####\n"
"#####\n"
"#####\n"
"#####\n";
    fprintf(stderr, "%s", sample10);
    fprintf(stderr, "\n");
    assert(30 == cs(sample10));
    fprintf(stderr, ">>> %d\n", cs(sample10));


#else
    const char *file_path = "input_day3.txt";
    size_t file_sz = 0;
    char *map = slurp_file(file_path, &file_sz);

    fprintf(stderr, "%s", map);
    fprintf(stderr, "size: %zu\n", file_sz);
    int count = cs(map);
    fprintf(stderr, "count: %d\n", count);
#endif

    return 0;
}

char *slurp_file(const char *file_path, size_t *size)
{
    char *buffer = NULL;

    FILE *f = fopen(file_path, "rb");
    if (f == NULL) {
        goto error;
    }

    if (fseek(f, 0, SEEK_END) < 0) {
        goto error;
    }

    long m = ftell(f);
    if (m < 0) {
        goto error;
    }

    buffer = malloc(sizeof(char) * m);
    if (buffer == NULL) {
        goto error;
    }

    if (fseek(f, 0, SEEK_SET) < 0) {
        goto error;
    }

    size_t n = fread(buffer, 1, m, f);
    assert(n == (size_t) m);

    if (ferror(f)) {
        goto error;
    }

    if (size) {
        *size = n;
    }

    fclose(f);

    return buffer;

error:
    if (f) {
        fclose(f);
    }

    if (buffer) {
        free(buffer);
    }

    return NULL;
}
