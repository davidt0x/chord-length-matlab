# Chord length distributions and 2D lineal paths in MATLAB

Historical reference implementation of the 2D and 3D chord length methods described in [Turner, Niezgoda & Kalidindi (2016)](https://doi.org/10.1088/0965-0393/24/7/075002). The MATLAB functions measure contiguous spans of a selected phase along lines through a binary image or volume. Three C++ MEX functions perform the inner scans.

The six MATLAB chord routines and three C++ sources are unchanged from archives circulated in 2016. The [2D lineal path example](#2d-lineal-path-function) uses a recovered worksheet and a new wrapper. The exact revision used for each published figure has not been verified. The datasets, compiled binaries and a 3D lineal path calculation are outside this collection.

## Build

Tested on 64-bit Windows with MATLAB R2024b and Microsoft Visual C++ 2022. Use a MATLAB-supported C++ compiler. Run `mex -setup C++` if MATLAB needs you to select one.

From the repository root, run these commands in MATLAB. The original MEX sources use `int` for array dimensions and require the [legacy array dimension API](https://www.mathworks.com/help/matlab/ref/mex.html). Keep inputs within its 32-bit indexing limits.

```matlab
if ~isfolder('build'), mkdir('build'), end
mex -compatibleArrayDims -outdir build ChordLength2D/GetChordsVertical.cpp
mex -compatibleArrayDims -outdir build ChordLength2D/ScanChord2DMEX.cpp
mex -compatibleArrayDims -outdir build ChordLength3D/ScanChord3DMEX.cpp
addpath(fullfile(pwd,'ChordLength2D'), fullfile(pwd,'ChordLength3D'), fullfile(pwd,'build'))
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

## 2D lineal path function

After the build above, use `LinealPath2D` to measure the phase marked by ones. For the matrix around inclusions, pass `~inclusions` for a binary inclusion mask. The wrapper calls `ChordLength2D(phase,1,1,false)` to retain boundary chords and takes the first cell (0°, vertical). It uses the original image dimensions for normalization. The rotation method computes all 73 angles even though this example uses only the first.

```matlab
phase = logical([1 0 1; 1 1 0; 0 1 1; 0 1 1]);
[L,z,worksheet] = LinealPath2D(phase);
assert(isequal(z,0:3))
assert(isequal(L,[8/12 4/9 1/6 0]))
assert(isequal(worksheet,[8/9 4/6 1/3]))

% Independent check of every vertical placement, including the edges
for j = 1:numel(z)
    hits = conv2(double(phase),ones(z(j)+1,1),'valid') == z(j)+1;
    assert(L(j) == nnz(hits)/numel(hits))
end
```

**Length conventions.** A segment of `k` consecutive pixels has endpoint separation `z = k-1`. A chord of `c` pixels contains `max(c-k+1,0)` such segments. For an image with `H` rows and `W` columns the numerator is the same in both calculations.

| Output | Index | Denominator | Interpretation |
| --- | --- | --- | --- |
| `L` (new) | `z = 0:H-1` | `W*(H-z)` | All possible placements of `k = z+1` pixels. The first value is the phase fraction. |
| `worksheet` (historical) | `k = 1:max(c)` | `W*(H-k)` | One fewer start per column. Values can exceed one and a full-height chord gives `Inf` at `k = H`. |

**Historical sources.** [PlotClosedForm.m](ChordLength2D/historical/PlotClosedForm.m) preserves the original worksheet, including its indexing and normalization. Running the entire worksheet requires two TIFFs and `ClosedFormCLD.m`, which are not included. The example above needs none of them. [ClosedFormLPF.m](ChordLength2D/ClosedFormLPF.m) evaluates the analytical matrix-phase expression in equation (3) for equal-radius circles. For example, `ClosedFormLPF(16,0.182,0:100)` uses a radius of 16 pixels and a circle fraction of 0.182. The worksheet removes border-connected inclusions before taking the complement, then retains boundary-touching matrix chords. The wrapper measures the supplied phase directly.

## Paper

David M. Turner, Stephen R. Niezgoda and Surya R. Kalidindi. [Efficient computation of the angularly resolved chord length distributions and lineal path functions in large microstructure datasets](https://doi.org/10.1088/0965-0393/24/7/075002). *Modelling and Simulation in Materials Science and Engineering* **24** (7), 075002 (2016).

## License

The source code and documentation in this repository are available under the [MIT License](LICENSE).
