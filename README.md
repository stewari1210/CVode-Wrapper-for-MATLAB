CVode-wrapper-for-Matlab
========================

The CVode package generates compiled MEX (Matlab Executables) files for the simulation of Ordinary Differential Equation (ODE) models, composed of systems of coupled nonlinear ODEs.

**Original Author:** Joep Vanlier  
**macOS Compatibility Patches:** January 2026

## Platform Support

This wrapper now supports:
- **Windows** (LCC, MSVC, GCC via Cygwin)
- **Linux** (GCC)
- **macOS** (Clang/GCC via Xcode) ✨ *New!*

### macOS Setup
For detailed macOS setup instructions, see [MACOS_SETUP.md](MACOS_SETUP.md).

**Quick Start (macOS):**
1. Install Xcode Command Line Tools: `xcode-select --install`
2. Accept Xcode license: `sudo xcodebuild -license accept`
3. Configure MATLAB MEX compiler: `mex -setup C`
4. Run: `setupCVode` in MATLAB
5. Test with examples in the `Examples/` folder

## Features

The CVode package can generate compiled MEX files for the simulation of Ordinary Differential Equation (ODE) models, composed of systems of coupled 1st order ODEs.

The CVode Wrapper package for Matlab includes:

1) A parser to convert a Matlab m-file containing the ODE's to a C-file

2) Compile the C source file and the numerical integrators from the SUNDIALS CVode package into a MEX file that can be run in Matlab

3) Installation and usage instructions

4) A parser to convert a SBML model to a m-file that can be simulated with the built-in ODE-solvers of Matlab

## Citation

**Original Work:**  
In case you use the wrapper and publish results obtained with the software, please refer to the following paper:  
Vanlier J, Tiemann CA, Hilbers PA, van Riel NA. *"A Bayesian approach to targeted experiment design."* Bioinformatics, 2012; 28(8): 1130-5. doi: 10.1093/bioinformatics/bts088

## macOS Compatibility Changes

This fork includes the following macOS-specific patches:
- Automatic platform detection (macOS/Linux/Windows)
- Fixed path separators for Unix systems
- Clang compiler support via Xcode
- Updated API calls for CVODE 2.5.0 compatibility
- Fixed type mismatches for modern MATLAB MEX API
- Proper LAPACK/BLAS linking for macOS

See [MACOS_CHANGES.md](MACOS_CHANGES.md) for technical details of all modifications.
