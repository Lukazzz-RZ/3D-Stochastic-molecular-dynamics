/* Compare deterministic integrators with an exact harmonic trajectory. */
#include "simulation.h"
typedef void (*Stepper)(double *,double *,ForceFunction);

int main(void) {
    mass=1.0;
    spring_constant=1.0;
    const Stepper methods[]={euler_step,verlet_step,rk4_step};
    const char *names[]={"Euler","Verlet","RK4"};
    const double end=4.0;
    const double exact_x=cos(end),exact_v=-sin(end);
    double previous[3]={0};
    puts("method,dt,phase_space_error,absolute_energy_error,observed_order");
    for(int level=0;level<5;++level) {
        int steps=40*(1<<level);
        time_step=end/steps;
        for(int i=0;i<3;++i) {
            double x=1.0,v=0.0;
            for(int j=0;j<steps;++j) methods[i](&x,&v,harmonic_force);
            double error=hypot(x-exact_x,v-exact_v);
            double energy_error=fabs(kinetic_energy(mass,v)+harmonic_potential(x)-0.5);
            if(!isfinite(error)||error<=0.0) return EXIT_FAILURE;
            printf("%s,%.10g,%.12g,%.12g,",names[i],time_step,error,energy_error);
            if(level) printf("%.8g",log(previous[i]/error)/log(2.0));
            puts("");
            if(level==3) {
                double order=log(previous[i]/error)/log(2.0);
                const double expected[]={1.0,2.0,4.0};
                if(fabs(order-expected[i])>0.15) return EXIT_FAILURE;
            }
            previous[i]=error;
        }
    }
    return EXIT_SUCCESS;
}
