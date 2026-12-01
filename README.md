# Stochastic dynamics and polymer molecular simulation

**From Langevin dynamics in one dimension to three-dimensional bead–spring polymers.**

This C project connects numerical stochastic integration with equilibrium statistical mechanics, molecular interactions and polymer observables.

![Extended polymer model](figures/polymer_extended_model.png)

[View polymer simulation video](videos/base_model.mp4) · [Compare bending interactions](videos/base_vs_bending.mp4)

[![Build and numerical checks](https://github.com/Lukazzz-RZ/3D-Stochastic-molecular-dynamics/actions/workflows/build.yml/badge.svg)](https://github.com/Lukazzz-RZ/3D-Stochastic-molecular-dynamics/actions/workflows/build.yml)

## Models and numerical methods

The one-dimensional model integrates the Langevin equation with linear friction and Gaussian thermal noise. The polymer module extends stochastic integration to interacting bead–spring chains.

| Module | Physics and numerical methods |
| --- | --- |
| [Stochastic 1D](stochastic-1d/) | Langevin equation, Gaussian noise, stochastic Euler/Verlet/Runge–Kutta, double-well transitions |
| [Polymer dynamics](polymer-dynamics/) | Bead–spring chains, thermal fluctuations, radius of gyration, force–extension response, Lennard–Jones, electrostatic and bending interactions |

## Representative results

These English-annotated editions retain the original plots and numerical results. The historical PNGs remain in [`figures/`](figures/).

### Stochastic equilibrium and barrier crossing

![Double-well position distribution](figures/double_well_distribution_en.svg)

The one-dimensional studies compare numerical energy statistics and equilibrium distributions with physical expectations, including barrier crossing and occupation bias under an external force.

### Polymer size and force–extension response

| Radius of gyration | Force–extension behaviour |
| --- | --- |
| ![Radius of gyration](figures/polymer_radius_gyration_simulation_en.svg) | ![Force-extension relation](figures/polymer_force_extension_en.svg) |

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

On Linux the executables are `build/stochastic_1d` and `build/polymer_dynamics`. Run each in a separate working directory to keep its generated results apart. The polymer target uses the initialization routines in `utils.c`.

The CTest checks use fixed seeds to test finite integration, force consistency and the radius of gyration of a straight chain, including translation invariance. CI is configured for Linux. The verification suite covers integration, force consistency and geometric invariants. The default build uses the base polymer model; model extensions are configured in the source.

The 1D entry point runs a forced double-well simulation with stochastic Verlet. The polymer entry point runs a three-dimensional chain and writes trajectory and observable data; its plotting and visualization routines call external tools (gnuplot and VMD). See each module's source to configure the experiment.

## Numerical convergence example

After building, run:

```bash
./build/harmonic_benchmark > harmonic_convergence.csv
```

This standalone example compares Euler, velocity Verlet and RK4 against the exact unit-frequency harmonic oscillator trajectory at time 4. It reports phase-space error, absolute energy error and observed convergence order over five step sizes. CTest checks the expected first-, second- and fourth-order convergence. The standalone deterministic benchmark runs independently of visualization tools.

## Stochastic integrator benchmark

The actual stochastic Euler, Verlet-style and RK2-style implementations can also be compared against harmonic Langevin equilibrium:

```bash
cmake --build build --target langevin_benchmark --parallel
./build/langevin_benchmark > langevin_benchmark.csv
```

The test initializes 8,192 trajectories from the exact Gibbs distribution for unit mass, spring constant and thermal energy, and integrates to time 10 at four step sizes. Exact equilibrium gives ⟨x²⟩ = ⟨v²⟩ = 1 and ⟨xv⟩ = 0. The output contains endpoint moments, standard errors across trajectories and CPU time; the same seeded random stream is reused across methods for each step size. This diagnoses finite-step equilibrium preservation, not strong convergence or asymptotic invariant-measure order. The [benchmark workflow](.github/workflows/langevin.yml) exports the measured CSV.

## Further reading

[Technical notes](docs/technical_notes.md) preserve the full original methodology, additional plots, analytical derivations and model extensions. The figures and videos illustrate the original numerical experiments.

[Stochastic dynamics source](stochastic-1d/src/) · [Polymer dynamics source](polymer-dynamics/src/) · [Videos](videos/)

## Citation

See [CITATION.cff](CITATION.cff) for software citation metadata.
