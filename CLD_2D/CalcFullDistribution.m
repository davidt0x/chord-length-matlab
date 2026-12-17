function [CLD lengths params] = CalcFullDistribution(ChordLists, NUM_BINS)

if(nargin == 1)
    NUM_BINS = max([ChordLists{:}]);
    NUM_BINS = round(NUM_BINS);
end

CLD = zeros(NUM_BINS+1, size(ChordLists, 1));

scale = (max([ChordLists{:}])-min([ChordLists{:}]))/NUM_BINS;
lengths = min([ChordLists{:}]):scale:max([ChordLists{:}]);

params = zeros(size(ChordLists, 1), 2);
for ii=1:size(ChordLists, 1)
    [CLD(:, ii)] = histc([ChordLists{ii}], lengths);
    %CLD(:, ii) = smooth(CLD(:, ii));
    CLD(:, ii) = lengths.*CLD(:, ii)';
    params(ii, 1) = sum(lengths.*CLD(:, ii)')/sum(CLD(:, ii));
    params(ii, 2) = lengths(find(CLD(:, ii) > 0, 1, 'last'));
    CLD(:, ii) = smooth(smooth(CLD(:, ii), 5));
    CLD(:, ii) = CLD(:, ii) / (scale*sum(CLD(:, ii)));
end



