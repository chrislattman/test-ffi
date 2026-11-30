#include <stdio.h>

#include "fraction.h"

int fraction_multiply(Fraction *frac1, Fraction *frac2) {
    if (frac1 != NULL && frac2 != NULL) {
        int numerator = frac1->numerator * frac2->numerator;
        int denominator = frac1->denominator * frac2->denominator;
        frac1->numerator = numerator;
        frac1->denominator = denominator;
        if (frac1->print_func != NULL && frac1->str != NULL) {
            frac1->print_func(frac1->str);
        }
        if (frac2->print_func != NULL && frac2->str != NULL) {
            frac2->print_func(frac2->str);
        }
        // Assuming out_bytes has been allocated by the caller of this function!
        size_t counter = 0;
        for (size_t i = 0; i < frac1->bytes_len; i++) {
            counter += frac1->in_bytes[i];
            frac1->out_bytes[i] = frac1->in_bytes[i] ^ 0x5c;
        }
        for (size_t i = 0; i < frac2->bytes_len; i++) {
            counter += frac2->in_bytes[i];
            frac2->out_bytes[i] = frac2->in_bytes[i] ^ 0x5c;
        }
        size_t total_len = frac1->bytes_len + frac2->bytes_len;
        if (total_len > 0) {
            printf("The average of the bytes in frac1 and frac2 = %zu\n", counter / total_len);
        }
        printf("Finished with calculation!\n");
        return 0;
    }
    return -1;
}
