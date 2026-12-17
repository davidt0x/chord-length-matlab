function [chords] = ChordLength3D(M, azimuth_angle, polar_angle)

if(~isa(M, 'uint8'))
    M = uint8(M);
end

% Get the longest line that we can fit in the space of the matrix
max_length = sum(size(M));
maxX = ceil(max_length*cosd(azimuth_angle)*sind(polar_angle));
maxY = ceil(max_length*sind(azimuth_angle)*sind(polar_angle));
maxZ = ceil(max_length*cosd(polar_angle));

ll = 1;

% Predicate for testing whether angles are within 2 degrees of eachother.
angeq = @(x,y) abs(x - y) < 2;

stepx = 2;
stepy = 2;
stepz = 2;

% If the aziumth angle is past 90 degrees but less then 270 we want to start 
% the scan lines at the far edge of the microstructure in the x dimension
xrange = 1:stepx:size(M,1);
if(azimuth_angle > 90 && azimuth_angle < 270)
    xrange = size(M, 1):-stepx:1;
end

% If the aziumth angle is past 180 degrees we want to start 
% the scan lines at the far edge of the microstructure in the y dimension
yrange = 1:stepy:size(M,2);
if(azimuth_angle > 180)
    yrange = size(M, 2):-stepy:1;
end

chords = zeros(round(numel(M)/2), 1);

if( ~angeq(polar_angle, 90) )
    for xx=xrange
        for yy=yrange    
            sp = [xx yy 1];
            ep = sp + [maxX maxY maxZ];
         
            chord_list = ScanChord3DMEX(M, sp, ep);        
            
            if(chord_list(1) >= 0)
                chords(ll:ll+length(chord_list)-1) = chord_list;
                ll = ll + length(chord_list);
            end
            
%             for kk=1:size(new_pixels, 1)
%                 if(new_pixels(kk, 1) < 1) continue; end
%                 if(new_pixels(kk, 2) < 1) continue; end
%                 if(new_pixels(kk, 3) < 1) continue; end
%                 if(new_pixels(kk, 1) > size(M,1)) continue; end
%                 if(new_pixels(kk, 2) > size(M,2)) continue; end
%                 if(new_pixels(kk, 3) > size(M,3)) continue; end
%                 
%                 I(new_pixels(kk, 1), new_pixels(kk, 2), new_pixels(kk, 3)) = ll;  
%             end
%             
%             ll = ll + 1;
        end 
    end
end

% If the are dealing with a vertical line then we have sampled the whole
% volume.
if(angeq(polar_angle, 0))
    chords = chords(1:ll-1);
    return;
end

if(~angeq(azimuth_angle, 90) && ~angeq(azimuth_angle, 270))
    for zz=2:stepz:size(M, 3)
        for yy=yrange

            if(azimuth_angle < 90)
                sp = [1 yy zz];
            elseif(azimuth_angle > 90 && azimuth_angle < 270)
                sp = [size(M,1) yy zz];
            elseif(azimuth_angle >= 270)
                sp = [1 yy zz];
            end

            ep = sp + [maxX maxY maxZ];
            
            chord_list = ScanChord3DMEX(M, sp, ep);        
            
            if(chord_list(1) >= 0)
                chords(ll:ll+length(chord_list)-1) = chord_list;
                ll = ll + length(chord_list);
            end
            
            
        end
    end
end

if(~angeq(azimuth_angle, 0) && ~angeq(azimuth_angle, 180) && ~angeq(azimuth_angle, 360))
    for xx=1:stepx:size(M, 1)
        for zz=1:stepz:size(M, 3)
            if(azimuth_angle <= 180)
                sp = [xx 1 zz]; 
            elseif(azimuth_angle < 360)
                sp = [xx size(M,2) zz];
            end
           
            ep = sp + [maxX maxY maxZ];
            
            chord_list = ScanChord3DMEX(M, sp, ep);        
            
            if(chord_list(1) >= 0)
                chords(ll:ll+length(chord_list)-1) = chord_list;
                ll = ll + length(chord_list);
            end
            
        end    
    end
end

chords = chords(1:ll-1);