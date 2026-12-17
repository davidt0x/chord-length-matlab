function [azimuth_angles polar_angles] = Full3DAngles()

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
end

