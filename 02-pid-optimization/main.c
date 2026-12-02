#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define STEPS 1000
#define COMBINATIONS 1000

typedef struct {
    double kp, ki, kd;
    double iae;
    double overshoot;
    double settling;
    double score;
    int settled;
} Result;

static Result evaluate(double kp, double ki,
                       double kd, double eps)
{
    const double dt = 0.01;
    const double target = 1.0;

    double y = 0.0;
    double integral = 0.0;
    double previous = 0.0;
    double iae = 0.0;
    double maximum = 0.0;

    int consecutive = 0;

    Result r = {0};

    r.kp = kp;
    r.ki = ki;
    r.kd = kd;

    for (int t = 0; t < STEPS; ++t) {
        double error = target - y;

        integral += error * dt;

        if (integral > 5.0)
            integral = 5.0;

        if (integral < -5.0)
            integral = -5.0;

        double derivative =
            (error - previous) / dt;

        previous = error;

        double u =
            kp * error +
            ki * integral +
            kd * derivative;

        y += dt * (-y + u);

        if (!isfinite(y) || !isfinite(u)) {
            r.score = INFINITY;
            return r;
        }

        error = target - y;

        iae += fabs(error) * dt;

        if (y > maximum)
            maximum = y;

        if (fabs(error) < eps)
            ++consecutive;
        else
            consecutive = 0;
    }

    r.iae = iae;
    r.overshoot = fmax(0.0, maximum - target) * 100.0;

    r.settled = consecutive >= 50;

    r.settling = r.settled
        ? (STEPS - consecutive + 1) * dt
        : STEPS * dt;

    r.score =
        r.iae +
        0.2 * r.overshoot +
        0.5 * r.settling;

    return r;
}

static void insertion_sort(Result *a, int n)
{
    for (int i = 1; i < n; ++i) {
        Result key = a[i];
        int j = i;

        while (j > 0 &&
               a[j - 1].score > key.score) {
            a[j] = a[j - 1];
            --j;
        }

        a[j] = key;
    }
}

int main(void)
{
    static Result results[COMBINATIONS];
    const double tolerances[] = {0.05, 0.02};

    for (int e = 0; e < 2; ++e) {
        int n = 0;

        for (int p = 1; p <= 10; ++p)
            for (int i = 1; i <= 10; ++i)
                for (int d = 1; d <= 10; ++d)
                    results[n++] = evaluate(
                        0.2 * p,
                        0.05 * i,
                        0.05 * d,
                        tolerances[e]
                    );

        if (n != COMBINATIONS)
            return EXIT_FAILURE;

        insertion_sort(results, n);

        printf("eps=%.2f combinations=%d\n",
               tolerances[e], n);

        puts("rank kp ki kd iae overshoot "
             "settling score settled");

        for (int i = 0; i < 10; ++i) {
            Result r = results[i];

            if (!isfinite(r.score))
                return EXIT_FAILURE;

            printf(
                "%d %.3f %.3f %.3f "
                "%.9f %.9f %.9f %.9f %d\n",
                i + 1,
                r.kp, r.ki, r.kd,
                r.iae, r.overshoot,
                r.settling, r.score,
                r.settled
            );
        }
    }

    return 0;
}
