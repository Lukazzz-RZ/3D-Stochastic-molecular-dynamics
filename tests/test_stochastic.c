#include "simulation.h"
#define CHECK(c) do { if (!(c)) { fprintf(stderr, "Check failed: %s (line %d)\n", #c, __LINE__); return 1; } } while (0)
int main(void) {
    initialize_simulation();
    seed_random_generator(12345);
    double first = uniform_random();
    seed_random_generator(12345);
    CHECK(first == uniform_random());
    for (int i=0; i<10000; ++i) {
        double u=uniform_random();
        CHECK(u>=0.0 && u<1.0);
        CHECK(isfinite(gaussian_random()));
    }
    const double x=0.37, h=1e-5;
    double derivative=(forced_double_well_potential(x+h)-forced_double_well_potential(x-h))/(2*h);
    CHECK(fabs(derivative+forced_double_well_force(x))<1e-8);
    double pos=0.3, vel=0.0;
    for (int i=0; i<1000; ++i) {
        stochastic_verlet_step(&pos,&vel,harmonic_force);
        CHECK(isfinite(pos) && isfinite(vel));
    }
    return 0;
}
