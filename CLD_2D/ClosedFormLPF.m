function [l] = ClosedFormLPF(R, vf_of_circles, z)

    vf = vf_of_circles;
    l = (1 - vf).*exp( ( (-2*vf) / (pi*(1-vf)) ).*[z./R]);

end
