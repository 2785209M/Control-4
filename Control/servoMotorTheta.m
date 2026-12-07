% DC Motor Variables
R_m = 8.4; % Ohms
k_t = 0.042; % Nm/A
k_m = 0.042; % V/(rad/s)
J_m = 4.0E-6; % kgm2
L_m = 1.16; % mH
m_h = 0.0106; % kg
r_h = 0.0111; % m
V_min = -10; % V
V_max = 10; % V
m_d = 0.053; % kg
r_d = 0.0248; % m

% Coefficients G(s) = B/(Cs^2 + Ds)
B = k_t; %
C = R_m * (J_m + .5*m_h*r_h^2 + 0.5*m_d*r_d^2);
D = k_t*k_m;

B_f = B/C;
C_f = C/C;
D_f = D/C;

fprintf('B = %.6g\nC = %.6g\nD = %.6g\n', B_f, C_f, D_f);

% Transfer Function
num = B_f;
den = [C_f D_f 0];
plant = tf(num, den);

% Poles & Zeroes 
poles = pole(plant);
z = zero(plant);

fprintf('Poles:\n');
disp(poles)

fprintf('Zeros:\n');
disp(z)

% Lab 1 - Part 2
%2.1
T_D = 1/10; 
tau = 1/100;
Ds = tf([T_D/tau 1/tau], [1 1/tau]); % in monic
fprintf('2.1: D(S) Coefficients: \n')
% Display numerator coefficients of the compensator
disp([T_D/tau, 1/tau]);

%2.2
L = Ds * plant;
%rlocus(L, 0:0.001:5);
r = rlocus(L, [0.2 2.2]);
disp(r)

%2.3
k_A = 0.2;
k_B = 2.2;

%2.5
disp(plant)
T = 0.01;
P_zoh = c2d(plant,T, 'zoh');
disp(P_zoh)

%2.6
Dd = tf([1 -exp(-0.1)], [1 -exp(-1)], 0.01);
k_d = k_B * (1-exp(-1))/(1-exp(-0.1));
disp(Dd)
disp(k_d)

%2.7
%bode(k_B*Ds, 'b', k_d*Dd, 'r--');
%legend('Continuous compensator', 'Discrete compensator');
%grid on;
%title('Compensator Bode Plot');
%make a line at 200 rad/s and plot intercepts on phase
%hold on;
%xline(200, 'k--', '200 rad/s');
%[magContinuous, degContinuous] = bode(k_B*Ds, 200);
%[magDiscrete, degDiscrete] = bode(k_d*Dd, 200);
%fprintf('Phase at 200 rad/s: continuous = %.3f deg, discrete = %.3f deg\n', ...
%    (squeeze(degContinuous)), (squeeze(degDiscrete)));
%hold off

%2.9
fprintf("2.9: Recalculation\n");
T = 0.04;
P_zoh = c2d(plant,T, 'zoh');
Dd = tf([1 -exp(-10*T)], [1 -exp(-100*T)], T);
k_d = k_B * (1-exp(-100*T))/(1-exp(-10*T));
disp('Discrete Plant P_zoh(z):'); 
disp(P_zoh);
disp('Digital Compensator Dd(z):'); 
disp(Dd);
fprintf('Digital Gain K_d = %.4f\n', k_d);

%2.11
C = k_B * Ds;
L = C * plant;
%bode(plant, C, L);
%legend P C L

%2.12
% Find Crossover Frequency, Phase margin, and Gain margin for plant and L
disp("Plant")
[~, phaseMarginP, ~, gainCrossoverP, ~] = margin(plant);
[~, gainMarginP, ~, phaseCrossoverP] = margin(plant);
fprintf('Crossover frequency: %.4f rad/s\nPhase margin: %.2f deg\n', ...
    gainCrossoverP, phaseMarginP);
fprintf('Gain margin: %.4f at %.4f rad/s\n', gainMarginP, phaseCrossoverP);
disp("L" + ...
    "")
[~, phaseMargin, ~, gainCrossover, ~] = margin(L);
[~, gainMargin, ~, phaseCrossover] = margin(L);
fprintf('Crossover frequency: %.4f rad/s\nPhase margin: %.2f deg\n', ...
    gainCrossover, phaseMargin);
fprintf('Gain margin: %.4f at %.4f rad/s\n', gainMargin, phaseCrossover);

%2.13
%nyquist(k_A*L, k_B*L)

%2.14
[GM_A, PM_A, Wcg_A, Wcp_A] = margin((k_A / k_B) * L); 
[GM_B, PM_B, Wcg_B, Wcp_B] = margin(L);
DM_A = (PM_A * pi/180) / Wcp_A;
DM_B = (PM_B * pi/180) / Wcp_B;

fprintf('Case A: PM = %.2f deg at w = %.2f rad/s, Delay Margin = %.4f s\n', PM_A, Wcp_A, DM_A); 
fprintf('Case B: PM = %.2f deg at w = %.2f rad/s, Delay Margin = %.4f s\n', PM_B, Wcp_B, DM_B);

%2.15
bode((k_A / k_B) * L, L)