clc; close all;
l1=1;l2=1;
step=0.01;
i=0;
a = -0.4;
b =1.3;
R =0.5;
the1_d = out.ScopeData4.signals(1).values(:,1);
the1   = out.ScopeData4.signals(1).values(:,2);
the2_d = out.ScopeData4.signals(2).values(:,1);
the2   = out.ScopeData4.signals(2).values(:,2);
% for the1 = 0:step:the1_d
%     for the2 = 0:step:the2_d
%         i=i+1;
%         % End-Effector Position of Robot
%         x(i) = l2*cos(the1 + the2) + l1*cos(the1);
%         y(i) = l2*sin(the1 + the2) + l1*sin(the1);

%     end
% end

 x_d = l2*cos(the1_d + the2_d) + l1*cos(the1_d);
 y_d = l2*sin(the1_d + the2_d) + l1*sin(the1_d);
 x = l2*cos(the1 + the2) + l1*cos(the1);
 y = l2*sin(the1 + the2) + l1*sin(the1);
figure(1);
plot(x(:),y(:),'-.r','markersize',1.5);
hold on;
plot(x_d(:),y_d(:),'k','markersize',1.5);
grid on;

