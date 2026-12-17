function [ChordList] = ChordLengthScan2D(M, theta, ignore_edge_chords)

    if(nargin < 3)
        ignore_edge_chords = true;
    end

    % Get the longest line that we can fit in the space of the matrix
    max_length = sum(size(M));
   
    % Stepsizes to use when scaning line by line through the image
    stepx = 1;
    stepy = 1;

    % Predicate for testing whether angles are within 2 degrees of eachother.
    angeq = @(x,y) abs(x - y) < 2;

    ll = 1;
    
    % Draw each scanline
    if(theta <= 90)
        xrange = 1:stepx:size(M,1);
    else
        xrange = size(M,1):-stepx:1;
    end

    ChordList = zeros(1, numel(M));
    numChords = 0;
    
    if(theta ~= 0 && theta ~= 180)
        for xx=xrange
            
            start_p = [xx 1];
            end_p = start_p + round(max_length*[cosd(theta) sind(theta)]);

            C = ScanChord2DMEX(M, start_p, end_p, ignore_edge_chords);

            if(size(C,2) == 0)
                continue;
            end
               
            ChordList(1,(numChords+1):(numChords+length(C))) = C;
            numChords = numChords + length(C);
            
            ll = ll + 1;
        end
    end

    yrange = 1:stepy:size(M,1);

    if(theta ~= 90)
        for yy=yrange
            if(theta <= 90)
                start_p = [1 yy];
                end_p = start_p + round(max_length*[cosd(theta) sind(theta)]);
            else
                start_p = [size(M,1) yy];
                end_p = start_p + round(max_length*[cosd(theta) sind(theta)]); 
            end

            C = ScanChord2DMEX(M, start_p, end_p, ignore_edge_chords);

            if(size(C,2) == 0)
                continue;
            end
            
            ChordList(1,(numChords+1):(numChords+length(C))) = C;
            numChords = numChords + length(C);
            
            ll = ll + 1;
        end
    end

    if(numChords == 0)
        ChordList = [];
    else
        ChordList = ChordList(1:numChords);
    end
end