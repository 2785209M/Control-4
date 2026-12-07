s = tf('s');
Gs = 1 / ((s + 1) * (s + 3));

T = 0.025;
Gz = c2d(Gs, T, 'zoh');

z = tf('z', T);
Cz = ((z - 0.9753) * (z - 0.9277)) / (z * (z - 1));

Lz = Cz * Gz;

disp("Digital Plant (Z): ");
Lz

figure;
rlocus(Lz);
hold on;
zeta = 0.69;
zgrid(zeta, []); % Empty brackets omit the natural frequency curves