# macOS Setup Guide for CVODE Wrapper

This guide will help you set up and use the CVODE wrapper on macOS systems.

## Prerequisites

### 1. MATLAB Installation
- MATLAB R2015b or later recommended
- Ensure MATLAB is properly installed and accessible from the command line

### 2. Xcode Command Line Tools
The wrapper requires a C compiler. On macOS, this is provided by Xcode Command Line Tools.

**To install Xcode Command Line Tools:**
```bash
xcode-select --install
```

**To verify installation:**
```bash
gcc --version
```

You should see output indicating the Apple clang compiler version.

### 3. MEX Configuration
Configure MATLAB to use the system compiler:

1. Open MATLAB
2. Run: `mex -setup`
3. Select the Xcode with Clang option when prompted

## Installation Steps

### Step 1: Clone or Download the Repository
If you haven't already, download or clone this repository to your local machine.

### Step 2: Navigate to the Repository
```matlab
cd /path/to/CVode-wrapper-for-Matlab
```

### Step 3: Build the CVODE Library

#### For ODE Support (CVODE):
```matlab
cd CVode
setupCVode
cd ..
```

#### For DAE Support (IDA) - Optional:
```matlab
cd CVode
setupIDA
cd ..
```

The scripts will automatically:
- Detect that you're on macOS (compiler = 5)
- Compile all CVODE/IDA source files
- Create static libraries (CVODE.a and/or IDA.a) in the `CVode/lib/` directory
- Use `ranlib` to index the libraries

**Expected Output:**
```
Compiler: Clang/GCC on macOS
Creating library: CVODE.a
ar cr "/path/to/CVode/lib/CVODE.a" ...
Library indexed with ranlib
```

## Usage

### Basic Workflow

1. **Create your ODE model** in MATLAB format (see Examples folder)

2. **Convert to C code:**
   ```matlab
   convertToC('mymodel')  % For ODEs
   % or
   convertToC_IDA('mymodel')  % For DAEs
   ```

3. **Compile the MEX file:**
   ```matlab
   compileC('mymodel')  % For ODEs
   % or
   compileC('mymodel', 1)  % For DAEs
   ```

4. **Run your simulation:**
   ```matlab
   % Your compiled MEX file is now ready to use
   result = mymodel(t, y0, p);
   ```

## Troubleshooting

### Issue: "mex: command not found"
**Solution:** Ensure MATLAB's bin directory is in your PATH or run MATLAB from the GUI.

### Issue: "No supported compiler was found"
**Solution:** 
1. Install Xcode Command Line Tools: `xcode-select --install`
2. Run `mex -setup` in MATLAB and select Xcode with Clang

### Issue: "Library not found" errors during MEX compilation
**Solution:** 
1. Verify that `CVode/lib/CVODE.a` (or IDA.a) exists
2. Re-run `setupCVode` or `setupIDA`
3. Check that the library was created successfully

### Issue: Compiler warnings about deprecated functions
**Solution:** These are generally harmless warnings from the SUNDIALS library. The code will still compile and run correctly.

### Issue: "ranlib: command not found"
**Solution:** Install Xcode Command Line Tools. The `ranlib` utility is included with the toolchain.

### Issue: Permission denied when creating directories
**Solution:** Ensure you have write permissions in the repository directory.

## Architecture Support

The wrapper supports both Intel and Apple Silicon Macs:
- **Intel Macs** (x86_64): Fully supported - uses MACI64 libraries
- **Apple Silicon** (ARM64): Fully supported - uses MACA64 libraries
- The compiler configuration automatically detects your architecture

## Performance Notes

- Optimization level is set to `-O3` with `-ffast-math` for maximum performance
- The compiled MEX files typically run 10-100x faster than native MATLAB ODE solvers
- For large models, the speedup can be even more significant

## Platform-Specific Notes

### macOS Specific Features
- Uses Apple Clang compiler (GCC-compatible)
- Generates `.a` static libraries (Unix standard)
- Automatically runs `ranlib` to index archives (macOS best practice)
- Supports both Intel and Apple Silicon architectures

### Differences from Windows/Linux
- No need for Visual Studio or GNUMEX
- Uses forward slashes `/` for paths (handled automatically)
- Library files use `.a` extension instead of `.lib`
- BLAS/LAPACK linking uses `-lmwlapack` and `-lmwblas` flags

## Example

Here's a complete example workflow:

```matlab
% 1. Navigate to the wrapper directory
cd ~/path/to/CVode-wrapper-for-Matlab

% 2. Build CVODE library (one-time setup)
cd CVode
setupCVode
cd ..

% 3. Look at the example
cd Examples

% 4. The example is already set up, just compile it
compileC('mymodel2')

% 5. Run the example script
CVode_Script

% 6. Compare with MATLAB's built-in solver
Compare_CVode_MATLAB
```

## Additional Resources

- **CVODE Documentation**: See `PDFs/` directory
- **Parser Instructions**: See `Parser_Instructions.pdf`
- **Examples**: See `Examples/` directory
- **Original Paper**: Vanlier J, et al. Bioinformatics, 2012; 28(8): 1130-5

## Getting Help

If you encounter issues:
1. Check this troubleshooting guide
2. Verify all prerequisites are installed
3. Try the examples in the `Examples/` directory
4. Check MATLAB's MEX configuration: `mex -setup -v`

## License

This software is licensed under the GNU General Public License v3.0.
See the LICENSE file for details.

---
**Modified for macOS support**: January 2026
