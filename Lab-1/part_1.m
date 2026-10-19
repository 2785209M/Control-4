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
S = tf('s'); 
G = Kt / (S * (S*Jeq*Rm + Kt * Km));
[num, den] = tfdata(G, 'v');

% Multiply the numerator and denominator by the coefficient of S^2 to make
% the denominator monic
num = num / (Jeq*Rm);
den = den / (Jeq*Rm);

% Regenerate the Transfer Function
G = tf(num, den);

% Display the data
disp(G);