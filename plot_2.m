clc;close all;
l1=0.5;l2=0.5;


Px = X_d.signals.values(:,1);
Py = X_d.signals.values(:,2);
P_x=X.signals.values(:,1);
P_y=X.signals.values(:,2);

plot(P_x,P_y,'k','markersize',1.5);
hold on;
plot([-0.2 0.6],[0.4 0.4],'-.b','markersize',1.5);
hold on;
plot(Px,Py,'-.g','markersize',1.5);
hold on;
grid on;
