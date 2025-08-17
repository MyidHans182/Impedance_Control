clc;close all ;clear all;

syms e1 e2 e3 l1 l2 l3
% l1=0.3;l2=0.3;l3=0.2;l4=1;
% End-Effector Position of Robot
 x=cos(e1)*(l3*cos(e2 + e3) + l2*cos(e2));
 y=sin(e1)*(l3*cos(e2 + e3) + l2*cos(e2));
 z=      l1+    l3*sin(e2 + e3) + l2*sin(e2);

 Jac = [diff(x,e1),diff(x,e2),diff(x,e3);
        diff(y,e1),diff(y,e2),diff(y,e3);
        diff(z,e1),diff(z,e2),diff(z,e3);];
 Jac = simplify(Jac,100)