#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

char *slurp_file(const char *file_path, size_t *size);

char *sample =
"rgbrgbrgbr\n"
"?rv\n"
"o??v???y\n"
"??bg?v??\n"
"??b?????\n"
"???\n";

int sum(char *s)
{
    char *strs[100000];
    int strs_count = 0;

    int n = 0;
    for (int i = 0; s[i] != '\0'; ++i) {
        while (s[i + n] != '\0' && s[i + n] != '\n') {
            n++;
        }
        strs[strs_count++] = strndup(&s[i], n);
        i += n;
        n = 0;
    }

    int found = 0;
    for (int i = 0; i < strs_count; ++i) {
        int s_len = strlen(strs[i]);
        char *s_possible = calloc(100, sizeof(char));
        int s_possible_i = 0;
        for (int j = 0; j < s_len; ++j) {
            if (strs[i][j] == '?') {
                continue;
            }
            char c = strs[i][j];
            for (int k = 0; s_possible[k] != 0; ++k) {
                if (s_possible[k] == c) {
                    found = 1;
                }
            }
            if (!found) {
                s_possible[s_possible_i++] = c;
            }
            found = 0;
        }

        fprintf(stderr, "%s, %d, %s\n", strs[i], s_len, s_possible);
    }

    fprintf(stderr, "%d\n", strs_count);
    return 17;
}

int main(void)
{
    fprintf(stderr, "%d\n", sum(sample));
    assert(sum(sample) == 16);

    size_t sz = 0;
    char *s = slurp_file("input_day4.txt", &sz);
    fprintf(stderr, "%d\n", sum(s));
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
