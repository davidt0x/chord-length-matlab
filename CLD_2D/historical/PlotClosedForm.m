%% Compute digital CLD
%I = imread('circle.bmp'); I = I(:, :, 1) > 0; I = double(I);
%I2 = imread('circles_r30.tif'); I2 = I2(:, :, 1) == 0; I2 = double(I2);
I2 = double(imread('ellipse_20vf_1ab_theta1.tif')); I2 = abs(I2-1);
I = I2;

I_ellipse = double(imread('ellipse_25vf_1.500000e+00ab_theta0.tif')); I_ellipse = abs(I_ellipse-1);

%% Remove the border connected components in the circle image. Also
% sometimes the circles are touching so get rid of these guys too.
I = imclearborder(I);
C = bwconncomp(I);
props = regionprops(C, 'Area', 'PixelIdxList');
erase_comps = props([props.Area] > 797);
for ii=1:size(erase_comps,1)
    I(erase_comps(ii).PixelIdxList) = 0;
end


%% Do the same for the ellipse image
I_ellipse = imclearborder(I_ellipse);
C = bwconncomp(I_ellipse);
props = regionprops(C, 'Area', 'PixelIdxList');
erase_comps = props([props.Area] > mode([props.Area]));
for ii=1:size(erase_comps,1)
    I_ellipse(erase_comps(ii).PixelIdxList) = 0;
end



%%
ChordLists = ChordLength2D(I, 1, 1);
CL = [ChordLists{:}];
C = histc(CL, 1:(max(CL)+1)); C = C/sum(C(:));
z = 1:1:(max(CL)+1);

% Do the LPF on the ensemble of circles
ChordLists2 = ChordLength2D(abs(I-1), 1, 1, false);
CL2 = [ChordLists2{1}];
LPF = zeros(1, max(CL2));
for ii=1:length(CL2)
    LPF(1:CL2(ii)) = LPF(1:CL2(ii)) + [CL2(ii):-1:1];
end
LPF = LPF ./ (size(I,2) .* (size(I,1)-[1:max(CL2)]));

%% Get the closed form
p = ClosedFormCLD(32/2, z);

close all;
figure1 = figure;

axes1 = axes('Parent',figure1,'FontSize',12);

%% Uncomment the following line to preserve the X-limits of the axes
% xlim(axes1,[0 58]);
box(axes1,'on');
hold(axes1,'all');


%% Plot
plot(1:(max(CL(:)+1)), C, 'Parent',axes1, 'LineWidth',2,'Color',[0 0 1],...
    'DisplayName','Calculated CLD');

hold on;
plot(z, p, 'Parent',axes1, 'LineWidth',2,'LineStyle','-.','Color',[1 0 0],...
    'DisplayName','Analytical CLD');
xlim([1 max(CL)]);

% Create xlabel
xlabel('z','FontSize',12);

% Create ylabel
ylabel('p(z)','FontWeight','bold','FontSize',12);

% Create legend
legend(axes1,'show');

figure1 = figure;
axes1 = axes('Parent',figure1,'FontWeight','bold','FontSize',14);
l = ClosedFormLPF(32/2, mean(I2(:)), 1:max(CL2(:)));
plot(1:max(CL2(:)), LPF,'LineWidth',3,'Color',[0 0 1],...
    'DisplayName','Calculated LPF');
hold on;
plot(1:max(CL2(:)), l, 'LineWidth',3,'LineStyle','-.','Color',[1 0 0],...
    'DisplayName','Analytical LPF');
xlim([1 600]);
xlabel('z (pixels)','FontWeight','bold','FontSize',14);
ylabel('L^{matrix}(z)','FontWeight','bold','FontSize',14);
