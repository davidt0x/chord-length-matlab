function ChordLists = ChordLength2D(I, scale, MIN_CHORD_LENGTH, ignore_edge_chords, method)

if(nargin < 2)
    scale = 1;
end

if(nargin  < 3)
    MIN_CHORD_LENGTH = 0;
end

if(nargin < 4)
    ignore_edge_chords = true;
end

if(nargin < 5)
    method = 'rotate';
end

% Convert I to an 8 bit unsigned integer image because imrotate is
% significantly faster for this type of image.
I = uint8(I);

% Pad the image with 0's
K = zeros(size(I)+2);
K(2:end-1,2:end-1) = I;
I = K;

% Generate chord length distributions for all of these angles.
thetas = 0:2.5:180;

ChordLists = cell(length(thetas), 1);

for ii=1:length(thetas)

    if(strcmpi('rotate', method))
    
        % Rotate the image by the orientation of the chord we are looking. This
        % will align the chords of interest along the vertical direction.
        RI = round(imrotate(I, thetas(ii), 'bilinear'));

        % Get the list of chords along the vertical direction
        chord_lengths = GetChordsVertical(RI, ignore_edge_chords);

        chord_lengths(chord_lengths < MIN_CHORD_LENGTH) = [];

        % Go through the scanned chord lengths and convert them to real lengths.
        %chord_lengths = conv_len(chord_lengths);
        %chord_lengths = chord_lengths';

    elseif(strcmpi('scan', method))
        
        chord_lengths = ChordLengthScan2D(I, thetas(ii), ignore_edge_chords);
        chord_lengths(chord_lengths < MIN_CHORD_LENGTH) = [];
        
    end

    chord_lengths = chord_lengths .* scale;
    ChordLists{ii} = chord_lengths;
    
end