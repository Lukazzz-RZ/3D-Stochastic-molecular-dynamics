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

Each module has its own `src/` and `include/` directories and is intended to be compiled separately. The source includes platform-specific plotting and visualization calls. The current snapshot does not contain the Makefiles referred to in the original notes; an independently verified build and automated reproduction of the historical figures are not yet available.

The 1D entry point runs a forced double-well simulation with stochastic Verlet. The polymer entry point runs a three-dimensional chain and writes trajectory and observable data; its plotting and visualization routines call external tools (gnuplot and VMD). See each module's source to configure the experiment.

## Further reading

[Technical notes](docs/technical_notes.md) preserve the full original methodology, additional plots, analytical derivations and model extensions. The figures and videos are historical results rather than automated tests of this source snapshot.

[Stochastic dynamics source](stochastic-1d/src/) · [Polymer dynamics source](polymer-dynamics/src/) · [Videos](videos/)
