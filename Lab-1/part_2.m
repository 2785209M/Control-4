clc
clear

TD = 0.1; 
Tau = 0.01;
KB = 2.2;
Kd = 14.6;
% Generate Initial Transfer Function D(s)
% and divide by Tau to make the denominator monic
num = [TD, 1]/Tau;
den = [Tau, 1]/Tau;

D = tf(num, den);
D = D;
zero_D = zero(D);
pole_D = pole(D);
disp(D);

T = 0.04;
NUM = [1,- exp(zero_D * T)]
DEN = [1, - exp(pole_D * T)]
Dd = tf(NUM, DEN, T)
disp(Dd);

Kd  = 2.2 / ( ( 1 - exp(zero_D * T ) ) / ( 1 - exp ( pole_D * T ) ) );

% bode(KB*D, 'b', Kd*Dd, 'r--');

Kt = 0.042;    % Motor torque constant (N.m/A)
Km = 0.042;    % Back-EMF constant (V/(rad/s)) - often numerically equal to Kt
Jm = 4*10^-6;  % Equivalent moment of inertia (kg.m^2)
Rm = 8.4;      % Motor armature resistance (Ohms)
mh = 0.0106;   % Load Hub Mass
rh = 0.0111;   % Radius of Load Hub
Jm = 4*10^-6;  % Rotor Inertia
rd = 0.0248;   % Radius of disc load
md = 0.053;    % Mass of disk Load
Lm = 1.16*10^-3; % Rotor Inductance

% Calculate the Total Equivalent Inertia
Jeq = Jm + 0.5*mh*(rh^2)+0.5*md*(rd^2);

% Generate The transfer Function
% Multiply the numerator and denominator by the coefficient of S^2 to make
% the denominator monic
num = [Kt] / (Jeq*Rm);
den = [Jeq*Rm, Kt * Km, 0]/ (Jeq*Rm);

% Regenerate the Transfer Function
P = tf(num, den);
disp(P);

P_zoh = c2d(P, T, 'zoh');
disp(P_zoh);
% 
% % Display the data
% L = D*P;
%disp(L);
%print("Zeros");
%disp(zero(C));
%print("Poles");
%disp(pole(C));

% plot the root locus
%rlocus(L, [0:0.001:5]);

% 3 - Further Analysis ---------------
K = 1;
C = K*D;
L = C*P;

% fprintf("C\n");
% disp(pole(C));
% disp(zero(C));
% 
% fprintf("L\n");
% disp(pole(L));
% disp(zero(L));
% 
% fprintf("P\n");
% disp(pole(P));
% disp(zero(P));
% 
% bode (P, C, L);
% legend P C L;

K_A = 0.2;
K_B = 2.2;

bode (K_A*L, K_B*L);
legend('Gain A', 'Gain B');