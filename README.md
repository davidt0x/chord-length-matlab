# Angularly resolved chord length distributions in MATLAB

Historical reference implementation of the 2D and 3D chord length methods described in [Turner, Niezgoda & Kalidindi (2016)](https://doi.org/10.1088/0965-0393/24/7/075002). The MATLAB functions measure contiguous spans of a selected phase along lines through a binary image or volume. Three C++ MEX functions perform the inner scans.

The six MATLAB files and three C++ files are unchanged from archives circulated in 2016. The exact revision used for each published figure has not been verified. This collection covers the chord length calculations. It omits the paper's datasets, plotting scripts, compiled binaries and the workflow for computing lineal path functions.

## Build

Tested on 64-bit Windows with MATLAB R2024b and Microsoft Visual C++ 2022. Use a MATLAB-supported C++ compiler. Run `mex -setup C++` if MATLAB needs you to select one.

From the repository root, run these commands in MATLAB. The original MEX sources use `int` for array dimensions and require the [legacy array dimension API](https://www.mathworks.com/help/matlab/ref/mex.html). Keep inputs within its 32-bit indexing limits.

```matlab
if ~isfolder('build'), mkdir('build'), end
mex -compatibleArrayDims -outdir build CLD_2D/GetChordsVertical.cpp
mex -compatibleArrayDims -outdir build CLD_2D/ScanChord2DMEX.cpp
mex -compatibleArrayDims -outdir build ChordLength3D/ScanChord3DMEX.cpp
addpath(fullfile(pwd,'CLD_2D'), fullfile(pwd,'ChordLength3D'), fullfile(pwd,'build'))
```

Repeat the `addpath` line in each new session. The default 2D rotation method uses Image Processing Toolbox (`imrotate`). The optional distribution calculation uses Curve Fitting Toolbox (`smooth`). The full 3D sweep uses Parallel Computing Toolbox (`spmd`).

## Quick check

Use binary values 0 and 1, with 1 for the phase of interest. Call the MATLAB wrappers to supply the input types and coordinates expected by the MEX functions.

```matlab
% A rectangle 10 rows high and 16 columns wide
I = false(32,32);
I(12:21,9:24) = true;
R = ChordLength2D(I,1);
S = ChordLength2D(I,1,0,true,'scan');
assert(isequal(R{1},S{1},10*ones(1,16)))
assert(isequal(R{37},S{37},16*ones(1,10)))

% A cuboid 8 by 10 by 6 voxels, scanned along dimension 3
M = zeros(16,18,14,'uint8');
M(5:12,5:14,5:10) = 1;
C = ChordLength3D(M,0,0);
assert(isequal(C,6*ones(20,1)))
```

## Reading the results

- **2D.** `ChordLength2D` returns 73 cells for `0:2.5:180` degrees. The first cell measures along rows at fixed column, and cell 37 measures along columns at fixed row. The default method rotates the image using bilinear interpolation and rounds it before scanning. The optional `'scan'` method traces lines directly. Use square images for this method because the original wrapper uses the row count for both starting ranges.
- **2D distribution.** `[D,L,params] = CalcFullDistribution(R)` bins the chords, weights by length, smooths and normalizes each angular column. The values in `L` give the length coordinates. Use inputs with a nonzero range of chord lengths.
- **3D.** `ChordLength3D(M,azimuth,polar)` returns a vector of lengths for one direction in degrees. Polar angle is measured from dimension 3. The wrapper spaces ray starts two voxels apart on the entry faces, which explains the 20 chords through the 8 by 10 face above.
- **Full sweep.** `[chords,az,pol] = FullChordLength3D(M)` returns 1,387 cells and their angles. It retains only lengths strictly greater than two voxels. `Full3DAngles()` gives the same grid without scanning. Azimuth varies fastest from 0° through 360° in 5° steps, with polar angles from 0° through 90° in 5° steps. The grid includes both azimuth endpoints and repeated directions at the pole.

## Paper

David M. Turner, Stephen R. Niezgoda and Surya R. Kalidindi. [Efficient computation of the angularly resolved chord length distributions and lineal path functions in large microstructure datasets](https://doi.org/10.1088/0965-0393/24/7/075002). *Modelling and Simulation in Materials Science and Engineering* **24** (7), 075002 (2016).

## License

The source code and documentation in this repository are available under the [MIT License](LICENSE).
