Fs = 8000;
nBits = 8;
nChannels = 1;
ID = -1;
%% recording the sound (piano)
recObj = audiorecorder(Fs, nBits, nChannels, ID);
recDuration = 3;
disp('Starting to record');
recordblocking(recObj, recDuration);
disp('Recording complete');
y = getaudiodata(recObj);
y = y - mean(y);
%% run this to load the  recorded audio (.wav) instead
[file, path] = uigetfile('*.wav', 'Select piano A.wav');
if isequal(file, 0)
    error('no audio file selected');
end
[loadedY, loadedFs] = audioread(fullfile(path, file));
if size(loadedY, 2) > 1                 % stereo -> mono
    loadedY = mean(loadedY, 2);
end
if loadedFs ~= Fs                       % match sample rate
    loadedY = resample(loadedY, Fs, loadedFs);
end
y = loadedY - mean(loadedY);
%%
figure; plot(y); title('Recorded audio (piano "A" note)'); xlabel('Sample');
sound(y, Fs);
%%
[file, path] = uiputfile('*.wav', 'Save recorded sound');
if isequal(file, 0)
    disp('Save canceled.');
else
    audiowrite(fullfile(path, file), y, Fs);
    fprintf('Sound saved to: %s\n', fullfile(path, file));
end
%%
N  = length(y);
dt = 1/Fs;
T  = N*dt;

FY = fft(y);

df   = 1/T;
Fmax = 1/(2*dt);
f    = 0:df:Fmax;
K    = length(f);

figure;
plot(f, abs(FY(1:K))/N);
xlabel('Frequency, Hz');
ylabel('|Y(f)|/N');
title('Frequency spectrum');

%%
f = [36 119.667 219.667 439 659.333 879.667 1101 1323.33 1546.33 1996.33 2224 2453.33 2916];
A = [0.0019859 0.00215415 0.0104778 0.0126294 0.000501903 0.00243738 0.00107754 0.00121595 0.00032279 0.000296285 0.000269251 0.000213847 0.000322365];

% reshaping
freqs = f(:)';
amps = A(:)';

% time axis
fs = 44100; % must be greater than twice the maximum frequency in f
duration = 3;
t = (0:1/fs:duration-1/fs)';

% constructing the sine waves for each frequency at their own amplitude
% operation ".*" is element wise multiplication!
sines = amps .* sin(2*pi*t*freqs);

% summing them all up
y = sum(sines, 2);

% exponential decay envelope
tau = 0.6;
envelope = exp(-t/tau);

y = y .* envelope;

% normalize
y = y /max(abs(y));

% adding silence at the start
silence = 1;
padding = round(silence*fs);
y = [zeros(padding, 1); y];   
envelope = [zeros(padding, 1); envelope];
t = (0:length(y)-1)' / fs;

% play sound
sound(y, fs)

% save
audiowrite('synth_piano.wav', y, fs);

% plot
figure; plot(t, y); title('Reconstructed audio (piano "A" note)'); hold on;
xlabel('t (s)'); ylabel('amplitude'); xlim([0 t(end)]);