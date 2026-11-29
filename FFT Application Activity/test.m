dt = 0.01;
N = 512;
T = (N-1)*dt;
t = 0:dt:T;
fo = 25;
f1 = 10;
y = sin(2*pi*fo*t) + sin(2*pi*f1*t);
plot(t,y); xlabel('Time, s')
%%
FY = fft(y);
plot(abs(FY)/N);
%%
df = 1/T;
Fmax = 1/(2*dt);
K = 256;
f = 0:df:Fmax;
plot(f, abs(FY(1:K)/N)); xlabel('Frequency, Hz')

clear all; close all;
Fsamp = 8192;
dt = 1/Fsamp;
t = [0:dt:1];
f = 440;
x = sin(2*pi*f*t)
plot(t,x)

axis([0 0.1 -1 1]);

F_undersamp = 400;
dt_undersamp = 1/F_undersamp;
t_undersamp = [0:dt_undersamp:1];
x_undersamp = interp1(t,x,t_undersamp)
hold on
plot(t_undersamp,x_undersamp,'ro--')