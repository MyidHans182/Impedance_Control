clc;close all;
l1=0.5;l2=0.5;


num_slices = length(out.tout);
time = out.tout;
the1_r = zeros(num_slices,1);
the2_r = zeros(num_slices,1);
the1 = zeros(num_slices,1);
the2 = zeros(num_slices,1);
Px = zeros(num_slices,1);
Py = zeros(num_slices,1);


for k = 1:num_slices
    the1_r(k) = out.theta_r.signals.values(1,:,k);
    the2_r(k) = out.theta_r.signals.values(2,:,k);
    the1(k) =   out.theta.signals.values(1,:,k);
    the2(k) =   out.theta.signals.values(2,:,k);
    Px(k) =   out.X_d.signals.values(1,:,k);
    Py(k) =   out.X_d.signals.values(2,:,k);
end
for the1 = the1  
    for the2 = the2
        x = l2*cos(the1 + the2) + l1*cos(the1);
        y = l2*sin(the1 + the2) + l1*sin(the1);
        x_r = l2*cos(the1_r + the2_r) + l1*cos(the1_r);
        y_r = l2*sin(the1_r + the2_r) + l1*sin(the1_r);
    end
end
plot(x_r,y_r,'k','markersize',1.5);
hold on;
plot(x,y,'-.r','markersize',1.5);
hold on; 
plot([-0.2 0.6],[0.4 0.4],'-.b','markersize',1.5);
hold on;
plot(Px,Py,'-.g','markersize',1.5);
hold on;
grid on;
