% clc; clear all;close all;

L1 = 0.5;
L2 = 0.5;

step =0.01;
for the1 = 0: step:pi/2
    for the2 = 0: step:pi/2
    i =i +1;
    x(i) = L2*cos(the1 + the2) + L1*cos(the1);
    y(i) = L2*sin(the1 + the2) + L1*sin(the1);
    end
end
plot(x,y,'-.r','markersize',1.5);
hold on;
grid on;