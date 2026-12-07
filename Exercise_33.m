T = 0.1;
z = tf('z', T);
L = 2 / ((z-1)*(z+0.1))

figure;
rlocus(L);
hold on;

zgrid(0.8, []);