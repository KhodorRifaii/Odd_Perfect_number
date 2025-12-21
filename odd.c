#include <stdio.h>
#include <time.h>
#include <gmp.h>

int main() {
    mpz_t N, lower_bound, mod4;
    mpz_inits(N, lower_bound, mod4, NULL);

    // lower_bound = 10^1500
    mpz_ui_pow_ui(lower_bound, 10, 1500);

    // Start at first odd number > 10^1500
    mpz_add_ui(N, lower_bound, 1);
    if (mpz_even_p(N))
        mpz_add_ui(N, N, 1);

    // Time limit (seconds)
    const int TIME_LIMIT = 10;   // 🔥 change this (e.g. 10, 30, 60)

    time_t start_time = time(NULL);
    long long checked = 0;

    while (difftime(time(NULL), start_time) < TIME_LIMIT) {

        // Necessary condition: N ≡ 1 (mod 4)
        mpz_mod_ui(mod4, N, 4);
        if (mpz_cmp_ui(mod4, 1) == 0) {
            checked++;
        }

        // Next odd number
        mpz_add_ui(N, N, 2);
    }

    printf("Time limit reached.\n");
    printf("Candidates checked: %lld\n", checked);
    gmp_printf("Last N reached: %Zd\n", N);

    mpz_clears(N, lower_bound, mod4, NULL);
    return 0;
}