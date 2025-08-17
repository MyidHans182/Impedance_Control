clc;close all;
l0=1;l1=0.5;l2=0.4;l3=1;l4=1;

the1_r = out.ScopeData.signals(1).values(:,1);
the1 = out.ScopeData.signals(1).values(:,2);

the2_r = out.ScopeData.signals(2).values(:,1);
the2 = out.ScopeData.signals(2).values(:,2);
time = out.ScopeData.time ;
z = zeros(length(time),1);
for the1 = the1  
    for the2 = the2
        x = l2*cos(the1 + the2) + l1*cos(the1);
        y = l2*sin(the1 + the2) + l1*sin(the1);
        x_r = l2*cos(the1_r + the2_r) + l1*cos(the1_r);
        y_r = l2*sin(the1_r + the2_r) + l1*sin(the1_r);
    end
end
step =0.1;
% x_ws = zeros(1,10001);
% y_ws = zeros(1,10001);
% i =0;
% for the1_ws = 0: step:pi/2
%     for the2_ws = 0: step:pi/2
%         i = i +1;
%         x_ws(i) = l2*cos(the1_ws + the2_ws) + l1*cos(the1_ws);
%         y_ws(i) = l2*sin(the1_ws + the2_ws) + l1*sin(the1_ws);
%     end
% end
plot(x_r,y_r,'k','markersize',1.5);
hold on;
plot(x,y,'-.r','markersize',1.5);
hold on;
% plot(x_ws,y_ws,'b','markersize',1);
grid on;
