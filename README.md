# Stochastic dynamics and polymer molecular simulation

**From Langevin dynamics in one dimension to three-dimensional bead–spring polymers.**

This C project connects numerical stochastic integration with equilibrium statistical mechanics, molecular interactions and polymer observables.

![Extended polymer model](figures/polymer_extended_model.png)

[View polymer simulation video](videos/base_model.mp4) · [Compare bending interactions](videos/base_vs_bending.mp4)

## Research questions

| Module | Physics and numerical methods |
| --- | --- |
| [Stochastic 1D](stochastic-1d/) | Langevin equation, Gaussian noise, stochastic Euler/Verlet/Runge–Kutta, double-well transitions |
| [Polymer dynamics](polymer-dynamics/) | Bead–spring chains, thermal fluctuations, radius of gyration, force–extension response, Lennard–Jones, electrostatic and bending interactions |

## Representative results

### Stochastic equilibrium and barrier crossing

![Double-well position distribution](figures/double_well_distribution.png)

The one-dimensional studies compare numerical energy statistics and equilibrium distributions with physical expectations, including barrier crossing and occupation bias under an external force.

### Polymer size and force–extension response

| Radius of gyration | Force–extension behaviour |
| --- | --- |
| ![Radius of gyration](figures/polymer_radius_gyration_simulation.png) | ![Force-extension relation](figures/polymer_force_extension.png) |

For an ideal open chain of N particles with independent isotropic bonds of mean squared length l², the equilibrium prediction is

$$\langle R_g^2\rangle=\frac{l^2}{6}\left(N-\frac1N\right).$$

The original numerical study uses analytical polymer predictions and equipartition as validation targets.

## Source and reproducibility

Each module has its own `src/` and `include/` directories. Build both with CMake and a C11 compiler:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

On Linux the executables are `build/stochastic_1d` and `build/polymer_dynamics`. Run each in a separate working directory to keep its generated results apart. The polymer target selects `utils.c`; `simulation_setup.c` is a preserved alternative initialization snapshot with duplicate definitions and is not linked.

The CTest checks use fixed seeds to test finite integration, force consistency and the radius of gyration of a straight chain, including translation invariance. CI is configured for Linux. These are engineering and numerical sanity checks, not a validation of equilibrium distributions or historical figures. The extended interactions are not enabled in the default build.

The 1D entry point runs a forced double-well simulation with stochastic Verlet. The polymer entry point runs a three-dimensional chain and writes trajectory and observable data; its plotting and visualization routines call external tools (gnuplot and VMD). See each module's source to configure the experiment.

## Further reading

[Technical notes](docs/technical_notes.md) preserve the full original methodology, additional plots, analytical derivations and model extensions. The figures and videos are historical results rather than automated tests of this source snapshot.

[Stochastic dynamics source](stochastic-1d/src/) · [Polymer dynamics source](polymer-dynamics/src/) · [Videos](videos/)
