#include <stdio.h>
#include <assert.h>

int travel(const char *input, const char *route)
{
    int total = 0;

    int i, j, first;
    first = 1;
    i = 0;
    j = 0;
    for (; input[j] != '\0';) {
        i++;
        if (route[i] == '\0')
            i = 0;
        if (input[j] == route[i]) {
            printf(">>>%c==%c\n", input[j], route[i]);
            j++;
        }
        total++;
    }
    printf(">>%d\n", total);
    return total;
}

const char *input = "bvbbobyyvvrbbbyvoyrvoyrybrvyrrryrbyyyvbbyvyvyyvbvvrvyyyyvrvyyvvvyoobyovyyyrvoyorbrbvvoobbbrvbbroovvovrrorbyryybbvorbbbyrryrrybvrvrvyrrvyrvbbrrobvrybovvvrrvyrybbroyrvrvovyvbororrbrybvyyvvvoybbvvybrbvvvryyrvrvbrvbybobyroyovroovyvrvbyvbobryvoybvvvoobbbrvbovyobvobyvvvybyrvvbrrbbvyryobboybrovvrvyvvybbvrrvyyvrbvyyvvyvbovobbyyyvyvvbbybrvvyrrbbbbyyyvbbbyvyobybvvvrybrbvbvvyvyobybbvooovvrbvrbrrbvvoborroorvybyvvvvvryvovovoyvbvbyvobrvvyoyvbrrbvvryyybybybvvrbrbvyoyvovrbyvyrrbybyorvybbovyrybvybrvbobvryooyrbbobrybovvvbbvvvbrrrvyvyrrvrrrrryvryvbbrrvbrbrrobrvyybvbovbrbvvrybybbvvbvbbybvoyovrvrvvbrovbrvyovobvvroboyyvyvvyvooboyyryvyvoyvyvobvoorvbybyovvybbyvyryvyvvvrbbvvrryrvyrbvybvbvyvoobvvrvvvyyorovbyvrvrvorovbrrovbyvvrryvyovrovoyyrryyyvoyrvybbvroyyyvvybyvbvovooyvvyybooovvobyoyvyobyovrrbvbbybrbvyybvrvbovvvvvbrvvvvvbrbvvorvvbbbvvboryvvvbvvybovyvbvyrbryyvrvrvryobvbvororvvvrovyyrvybobbvrrobbyrvbbvoyyrbyyrvvryvroybr";

const char *route = "roygbv";

int main(void)
{
    int total = 0;

    const char *i1 = "roygbv";
    total = travel(i1, route);
    assert(total == 11);

    const char *i2 = "vbgyor";
    total = travel(i2, route);
    assert(total == 30);

    const char *i3 = "vvvvvv";
    total = travel(i3, route);
    assert(total == 35);

    total = travel(input, route);
    printf("\n%d\n", total);

    return 0;
}

