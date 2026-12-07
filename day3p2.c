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

int cs(char *s)
{
    int w, h;
    h = get_sz(s);
    w = h;
#define arrsz 500
    int arr[arrsz][arrsz];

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

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; ++x) {
            fprintf(stderr, "%d", arr[y][x]);
        }
        fprintf(stderr, "\n");
    }

    int x, y;
    int count = 0;
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; ++x) {
            if (!arr[y][x]) {
                continue;
            }
            for (int yy = y; yy < h; yy++) {
                for (int xx = x + 1; xx < w; ++xx) {
                    if (!arr[yy][xx]) {
                        continue;
                    }
                    int sub_dy = y - yy;
                    int sub_dx = x - xx;

                    int dx = sub_dy;
                    int dy = sub_dx * -1;

                    int ndy = yy + dy;
                    int ndx = xx + dx;

                    // fist is   yy, xx
                    // second is ndy, ndx

                    int sub_dy2 = yy - ndy;
                    int sub_dx2 = xx - ndx;
                    fprintf(stderr, "sub: (%d, %d)\n", sub_dy2, sub_dx2);

                    int dy2 = sub_dx2;
                    int dx2 = sub_dy2 * -1;
                    fprintf(stderr, "(%d, %d)\n", dy2, dx2);

                    int ndy2 = ndy - dy2;
                    int ndx2 = ndx - dx2;

                    fprintf(stderr, "(%d, %d) (%d, %d) match (%d, %d) (%d, %d)\n", y, x, yy, xx, ndy, ndx, ndy2, ndx2);
                    if (ndy < h && ndx < w && ndy2 < h && ndx2 < w) {
                        if (arr[ndy][ndx] == 1 && arr[ndy2][ndx2] == 1) {
                            fprintf(stderr, "found\n");
                            count++;
                        }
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
    fprintf(stderr, ">>%d\n", cs(sample1));
    assert(1 == cs(sample1));

    char *sample2 = 
".#...\n"
"....#\n"
".....\n"
"#....\n"
"...#.\n";
    fprintf(stderr, "%s", sample2);
    fprintf(stderr, "\n");
    fprintf(stderr, "%d\n", cs(sample2));
    assert(1 == cs(sample2));

    char *sample3 = 
"..#..\n"
".....\n"
"#...#\n"
".....\n"
"..#..\n";
    fprintf(stderr, "%s", sample3);
    fprintf(stderr, "\n");
    fprintf(stderr, ">>> %d\n", cs(sample3));
    assert(1 == cs(sample3));

    char *sample4 = 
"....#..\n"
".......\n"
"#......\n"
".......\n"
"......#\n"
".......\n"
"..#....\n";
    fprintf(stderr, "%s", sample4);
    fprintf(stderr, "\n");
    fprintf(stderr, ">> %d\n", cs(sample4));
    assert(1 == cs(sample4));

    char *sample5 =
"#..#..#\n"
".......\n"
".......\n"
"#..#..#\n"
".......\n"
".......\n"
"#..#..#\n";
    fprintf(stderr, "%s", sample5);
    fprintf(stderr, "\n");
    fprintf(stderr, "actually: %d\n", cs(sample5));
    assert(6 == cs(sample5));

    char *sample6 =
"..#....\n"
"....#..\n"
".#....#\n"
"...#...\n"
"#....#.\n"
"..#....\n"
"....#..\n";
    fprintf(stderr, "%s", sample6);
    fprintf(stderr, "\n");
    fprintf(stderr, "%d\n", cs(sample6));
    assert(6 == cs(sample6));

    char *sample7 =
"#.###\n"
".##.#\n"
"##.##\n"
".#.#.\n"
".##.#\n";
    fprintf(stderr, "%s", sample7);
    fprintf(stderr, "\n");
    assert(5 == cs(sample7));

    char *sample8 =
"#######\n"
"#######\n"
"#######\n"
"#######\n"
"#######\n"
"#######\n"
"#######\n";
    fprintf(stderr, "%s", sample8);
    fprintf(stderr, "\n");

    fprintf(stderr, ">>%d", cs(sample8));
    // 197, we have a bug...
    assert(196 == cs(sample8));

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
