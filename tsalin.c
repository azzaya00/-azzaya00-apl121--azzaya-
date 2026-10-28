#include <stdio.h>

int main(void)
{
    double hours[7];
    double rate, pct;
    double total = 0, max = 0;
    double pay, deduction, net;
    int maxDay = 0;
    int i;

    printf("Tsagiin huls (rate): ");
    scanf("%lf", &rate);
    printf("Suutgaliin huvi (pct): ");
    scanf("%lf", &pct);

    printf("\n");
    for (i = 1; i <= 7; i++) {
        printf("Odor %d-iin ajillasan tsag: ", i);
        scanf("%lf", &hours[i - 1]);

        total = total + hours[i - 1];

        if (hours[i - 1] > max) {
            max = hours[i - 1];
            maxDay = i;
        }
    }

    printf("\n--- Odor buriin husnegt ---\n");
    for (i = 1; i <= 7; i++) {
        printf("Odor %d: %.1f tsag\n", i, hours[i - 1]);
    }

    if (total > 40) {
        pay = 40 * rate + (total - 40) * rate * 1.5;
    } else {
        pay = total * rate;
    }

    deduction = pay * pct / 100;
    net = pay - deduction;

    printf("\n--- Ur dun ---\n");
    printf("Niit tsag:        %.1f\n", total);
    printf("Niit tsalin:      %.2f\n", pay);
    printf("Suutgal (%.1f%%):  %.2f\n", pct, deduction);
    printf("Art olson dun:    %.2f\n", net);
    printf("Hamgiin urt odor: %d-r odor (%.1f tsag)\n", maxDay, max);

    return 0;
}
