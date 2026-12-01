#include "polymer_md.h"
#define CHECK(c) do { if (!(c)) { fprintf(stderr, "Check failed: %s (line %d)\n", #c, __LINE__); return 1; } } while (0)
int main(void) {
    Inicializar();
    Ini_N_Rand(12345);
    double first=N_Rand();
    Ini_N_Rand(12345);
    CHECK(first==N_Rand());
    for (int i=0; i<10000; ++i) {
        double u=N_Rand();
        CHECK(u>=0.0 && u<1.0);
        CHECK(isfinite(N_Rand_Gauss()));
    }
    for (int i=0; i<N_particulas; ++i) {
        P[i].pos=(Vector){(double)i*b,0.0,0.0};
        P[i].vel=(Vector){0.0,0.0,0.0};
    }
    double n=N_particulas;
    double expected=b*sqrt((n*n-1.0)/12.0);
    CHECK(fabs(Radio_giro(P)-expected)<1e-10);
    for (int i=0; i<N_particulas; ++i) {
        P[i].pos.x+=3.0; P[i].pos.y+=7.0; P[i].pos.z-=4.0;
    }
    CHECK(fabs(Radio_giro(P)-expected)<1e-10);
    for (int step=0; step<100; ++step) {
        verlet_estocastico_3D(P);
        CHECK(isfinite(Radio_giro(P)));
        for (int i=0; i<N_particulas; ++i)
            CHECK(isfinite(P[i].vel.x) && isfinite(P[i].vel.y) && isfinite(P[i].vel.z));
    }
    return 0;
}
