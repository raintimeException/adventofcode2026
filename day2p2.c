#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *route = "roygbv";

int done(char *s)
{
    int d = 1;
    for (int i = 0; s[i] != '\0'; ++i) {
        if (s[i] != 'x')
            d = 0;
    }
    return d;
}

char *rearrange(const char *input) {
    char *ii = strdup(input);
    char *out = strdup(input);
    int outp = 0;

    int i = 0;
    int pp = 0;
    int route_len = strlen(route);
    assert(route_len == 6);
    int min = route_len;
    int minii = 0;
loop_route:
    for (i = 0; route[i] != '\0'; ++i) {

        min = route_len;
        int k;
        for (int j = 0; ii[j] != '\0'; ++j) {
            if (ii[j] == 'x') continue;
            for (k = 0; k < route_len; ++k) {

                char in_input_now = ii[j];

                int pos_in_route = pp - k;
                if (pos_in_route < 0) {
                    pos_in_route = route_len - (k - pp);
                }
                char in_route_now = route[pos_in_route];

                if (in_input_now == in_route_now) {
                    if (min > k) {
                        min = k;
                        minii = j;
                    }
                }
            }
        }
        fprintf(stderr, "min: %d, char: %c\n", min, ii[min]);

        out[outp++] = ii[minii];
        ii[minii] = 'x';
        if (done(ii)) {
            goto d;
        }
    }
goto loop_route;

d:
    return out;
}

int travel(const char *input, const char *route) {
    int total = 0;
    int j = 0;
    int first = 1;
loop:
    for (int i = 0; route[i] != '\0'; ++i) {
        if (first) {
            i = 1;
            first = 0;
        }

        printf("total: %d\n", total);
        printf("input: %s\n", &input[j]);

        if (input[j] == '\0')
            goto exit;

        if (input[j] == route[i]) {
            j++;
        }
        total++;
    }
goto loop;
exit:
    return total;
}

int main(void) {
    int t = 0;

    char *nex = rearrange("rybryb");
    char *ornex = "rrbbyy";

    fprintf(stderr, ">>%s\n", nex);
    fprintf(stderr, ">>%s\n", ornex);

    assert(strcmp(nex, ornex) == 0);
    t = travel(nex, route);
    assert(t == 32);

    char *n = rearrange("vrvbvg");
    fprintf(stderr, "%s\n", n);
    assert(strcmp(n, "rvvvbg") == 0);
    t = travel(n, route);
    assert(t == 33);

    char *n2 = rearrange("groovyyoyo");
    fprintf(stderr, "%s\n", n2);
    t = travel(n2, route);
    fprintf(stderr, "%d\n", t);
    assert(t == 55);

    char *n3 = rearrange("roygbvroygbvroygbv");
    t = travel(n3, route);
    assert(t == 103);

    const char *n4 = rearrange("bvbbobyyvvrbbbyvoyrvoyrybrvyrrryrbyyyvbbyvyvyyvbvvrvyyyyvrvyyvvvyoobyovyyyrvoyorbrbvvoobbbrvbbroovvovrrorbyryybbvorbbbyrryrrybvrvrvyrrvyrvbbrrobvrybovvvrrvyrybbroyrvrvovyvbororrbrybvyyvvvoybbvvybrbvvvryyrvrvbrvbybobyroyovroovyvrvbyvbobryvoybvvvoobbbrvbovyobvobyvvvybyrvvbrrbbvyryobboybrovvrvyvvybbvrrvyyvrbvyyvvyvbovobbyyyvyvvbbybrvvyrrbbbbyyyvbbbyvyobybvvvrybrbvbvvyvyobybbvooovvrbvrbrrbvvoborroorvybyvvvvvryvovovoyvbvbyvobrvvyoyvbrrbvvryyybybybvvrbrbvyoyvovrbyvyrrbybyorvybbovyrybvybrvbobvryooyrbbobrybovvvbbvvvbrrrvyvyrrvrrrrryvryvbbrrvbrbrrobrvyybvbovbrbvvrybybbvvbvbbybvoyovrvrvvbrovbrvyovobvvroboyyvyvvyvooboyyryvyvoyvyvobvoorvbybyovvybbyvyryvyvvvrbbvvrryrvyrbvybvbvyvoobvvrvvvyyorovbyvrvrvorovbrrovbyvvrryvyovrovoyyrryyyvoyrvybbvroyyyvvybyvbvovooyvvyybooovvobyoyvyobyovrrbvbbybrbvyybvrvbovvvvvbrvvvvvbrbvvorvvbbbvvboryvvvbvvybovyvbvyrbryyvrvrvryobvbvororvvvrovyyrvybobbvrrobbyrvbbvoyyrbyyrvvryvroybr");
    t = travel(n4, route);
    fprintf(stderr, ">>>%d\n", t);

    return 0;
}
