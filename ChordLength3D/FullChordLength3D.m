function [CLD azimuth_angles polar_angles] = FullChordLength3D(M)

    if(~isa(M, 'uint8'))
        M = uint8(M);
    end

    %[x y z azimuth_angles polar_angles] = uniform_points(30);

    az_range = 0:5:360;
    pol_range = 0:5:90;
    azimuth_angles = zeros(length(az_range)*length(pol_range), 1);
    polar_angles = zeros(length(az_range)*length(pol_range), 1);
    ii = 1;
    for pol=pol_range
        for az=az_range
            azimuth_angles(ii) = az; 
            polar_angles(ii) = pol;
            ii = ii + 1;
        end
    end

    spmd

        fprintf(1, 'Test\n');
        NumberOfSlices = repmat(floor(length(polar_angles)/numlabs), numlabs, 1);

        % We want to distribute the remainder over all labs evenly so we will
        % put and extra ii in the first remainder labs.
        Remainder = rem(length(polar_angles),numlabs);
        for ii=1:Remainder
            NumberOfSlices(ii) = NumberOfSlices(ii) + 1;
        end


        % Calculate the start and end ii for this lab
        if(labindex == 1)
            start_ii = 1;
        else
            start_ii = sum(NumberOfSlices(1:labindex-1))+1;
        end

        end_ii = start_ii + NumberOfSlices(labindex) - 1;

        LocalCLD = cell(length(start_ii:end_ii), 1);

        %h = waitbar(0,'Calculating Full 3D Chord Length Distribution ... ');
        ii = start_ii;
        for kk=1:size(LocalCLD, 1)

            chords = ChordLength3D(M, azimuth_angles(ii), polar_angles(ii));

            chords = chords(chords > 2);
            LocalCLD{kk} = chords'; 

            %fprintf(1, '%d or %d, %g  %g\n', ii, size(CLD,1), azimuth_angles(ii), polar_angles(ii));
            if(mod(kk, 2) == 0)
                fprintf(1, '%d of %d\n', kk, size(LocalCLD,1));
                %waitbar(ii/size(CLD,1));
            end
            ii = ii + 1;
        end

    end

    CLD = cell(length(polar_angles), 1);
    ii = 1;
    for ll=1:size(LocalCLD, 2)
        T = LocalCLD{ll};
        for qq=1:size(T, 1)
            CLD{ii} = T{qq};
            ii = ii + 1;
        end
        
    end
    
end
    
%waitbar(1);
%close(h);
