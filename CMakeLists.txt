cmake_minimum_required(VERSION 3.16)
project(StochasticMolecularDynamics LANGUAGES C)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
add_library(stochastic_core
    stochastic-1d/src/integrators.c
    stochastic-1d/src/output.c
    stochastic-1d/src/physics.c
    stochastic-1d/src/random_utils.c)
target_include_directories(stochastic_core PUBLIC stochastic-1d/include)
add_library(polymer_core
    polymer-dynamics/src/integrators.c
    polymer-dynamics/src/output.c
    polymer-dynamics/src/physics.c
    polymer-dynamics/src/utils.c)
# simulation_setup.c is an alternative initialization snapshot with duplicate
# definitions. Do not link it together with utils.c.
target_include_directories(polymer_core PUBLIC polymer-dynamics/include)
if(NOT MSVC)
    target_link_libraries(stochastic_core PUBLIC m)
    target_link_libraries(polymer_core PUBLIC m)
endif()
add_executable(stochastic_1d stochastic-1d/src/main.c)
target_link_libraries(stochastic_1d PRIVATE stochastic_core)
add_executable(polymer_dynamics polymer-dynamics/src/main.c)
target_link_libraries(polymer_dynamics PRIVATE polymer_core)
add_executable(harmonic_benchmark examples/harmonic_benchmark.c)
target_link_libraries(harmonic_benchmark PRIVATE stochastic_core)
add_executable(langevin_benchmark examples/langevin_benchmark.c)
target_link_libraries(langevin_benchmark PRIVATE stochastic_core)
include(CTest)
if(BUILD_TESTING)
    add_test(NAME harmonic_convergence COMMAND harmonic_benchmark)
    add_executable(test_stochastic tests/test_stochastic.c)
    target_link_libraries(test_stochastic PRIVATE stochastic_core)
    add_test(NAME stochastic_core_checks COMMAND test_stochastic)
    add_executable(test_polymer tests/test_polymer.c)
    target_link_libraries(test_polymer PRIVATE polymer_core)
    add_test(NAME polymer_core_checks COMMAND test_polymer)
endif()
