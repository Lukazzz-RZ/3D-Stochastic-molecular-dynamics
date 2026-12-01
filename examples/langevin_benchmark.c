/* Compare actual stochastic integrators against harmonic Gibbs equilibrium.
 * Independent trajectories, common random streams across methods and dt.
 * Finite-time bias from initialization at equilibrium is separated from
 * stationary sampling claims. */
#include "simulation.h"
typedef void (*Stepper)(double *,double *,ForceFunction);
int main(void) {
    mass=1.; spring_constant=1.; friction=1.; thermal_energy=1.;
    const Stepper methods[]={stochastic_euler_step,stochastic_verlet_step,stochastic_rk2_step};
    const char *names[]={"Euler-Maruyama","Stochastic-Verlet","Stochastic-RK2"};
    const int trajectories=8192;
    const double end=10.;
    puts("method,dt,trajectories,mean_x2,se_x2,mean_v2,se_v2,mean_xv,se_xv,seconds");
    for(int level=0;level<4;++level){
        int steps=50*(1<<level);
        time_step=end/steps;
        for(int m=0;m<3;++m){
            double sum[3]={0}, sum2[3]={0};
            clock_t start=clock();
            seed_random_generator(2026);
            for(int j=0;j<trajectories;++j){
                double x=gaussian_random(),v=gaussian_random();
                for(int k=0;k<steps;++k) methods[m](&x,&v,harmonic_force);
                const double obs[]={x*x,v*v,x*v};
                for(int k=0;k<3;++k){
                    if(!isfinite(obs[k])) return EXIT_FAILURE;
                    sum[k]+=obs[k]; sum2[k]+=obs[k]*obs[k];
                }
            }
            printf("%s,%.10g,%d",names[m],time_step,trajectories);
            for(int k=0;k<3;++k){
                double avg=sum[k]/trajectories;
                double variance=fmax(0.,(sum2[k]-trajectories*avg*avg)/(trajectories-1));
                printf(",%.10g,%.10g",avg,sqrt(variance/trajectories));
            }
            printf(",%.6g\n",(double)(clock()-start)/CLOCKS_PER_SEC);
        }
    }
    return EXIT_SUCCESS;
}
