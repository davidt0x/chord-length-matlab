function [L, z, worksheet] = LinealPath2D(phase)
%LINEALPATH2D Vertical lineal path probabilities for a binary image.
%   [L,z] = LinealPath2D(phase) measures runs of ones, including those
%   touching the image boundary. At separation z, all z+1 pixels must be
%   in the phase. L(1) is the phase fraction, at z = 0.
%
%   [L,z,worksheet] also returns the historical PlotClosedForm values
%   indexed by pixel count k = 1:max(chord lengths). The worksheet uses
%   W*(H-k) for its denominator, so values can exceed 1 or reach Inf.
%   An absent phase gives an empty worksheet vector.
%
%   This wrapper was added for the reference release. The recovered
%   calculation is in historical/PlotClosedForm.m.

validateattributes(phase, {'numeric','logical'}, {'real','nonsparse','2d','nonempty'});
if any(phase(:) ~= 0 & phase(:) ~= 1)
    error('LinealPath2D:NonBinary','Use zeros and ones for the two phases.');
end

[H,W] = size(phase);
chords = ChordLength2D(phase, 1, 1, false);
c = chords{1};  % 0 degrees, along rows at fixed column

% One reverse sum counts runs at least k pixels long. A second sums
% their contributions max(c-k+1,0) to the number of valid placements.
freq = accumarray(c(:), ones(numel(c),1), [H,1]);
placements = cumsum(cumsum(freq,'reverse'),'reverse').';
z = 0:(H-1);
L = placements ./ (W * (H-z));

if nargout > 2
    k = 1:max([0; c(:)]);
    worksheet = placements(k) ./ (W * (H-k));
end
end
