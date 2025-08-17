clc; close all;

%% Respone
figure(1);
plot(out.ScopeData3.time,out.ScopeData3.signals(1).values(:,1),'k','LineWidth', 1.5, 'MarkerSize', 1);
hold on;
plot(out.ScopeData3.time,out.ScopeData3.signals(1).values(:,2),'b','LineWidth', 1.5, 'MarkerSize', 1);
hold on;
plot(out.ScopeData3.time,out.ScopeData3.signals(1).values(:,3),'r','LineWidth', 1.5, 'MarkerSize', 1);
hold on;
grid on;
legend({'Reference','SMC','PID'}, "Interpreter", 'latex', 'FontSize', 14);
xlabel('Time (s)', "FontSize", 13, "Interpreter", 'latex');
ylabel('Amplitude (deg)', "FontSize", 12, "Interpreter", 'latex');
title({'Respone'}, 'FontSize', 19, 'interpreter','latex');

%% Control Signal
figure(2);
plot(out.ScopeData3.time,out.ScopeData3.signals(2).values(:,1),'k','LineWidth', 1.5, 'MarkerSize', 1);
hold on;
plot(out.ScopeData3.time,out.ScopeData3.signals(2).values(:,2),'-.b','LineWidth', 1.5, 'MarkerSize', 1);
hold on;

grid on;
legend({'SMC','PID'}, "Interpreter", 'latex', 'FontSize', 14);
xlabel('Time (s)', "FontSize", 13, "Interpreter", 'latex');
ylabel('Amplitude (deg)', "FontSize", 12, "Interpreter", 'latex');
title({'Signal Control'}, 'FontSize', 19, 'interpreter','latex');

%% Error
figure(3);
plot(out.ScopeData3.time,out.ScopeData3.signals(3).values(:,1),'k','LineWidth', 1.5, 'MarkerSize', 1);
hold on;
plot(out.ScopeData3.time,out.ScopeData3.signals(3).values(:,2),'-.b','LineWidth', 1.5, 'MarkerSize', 1);
hold on;

grid on;
legend({'SMC','PID'}, "Interpreter", 'latex', 'FontSize', 14);
xlabel('Time (s)', "FontSize", 13, "Interpreter", 'latex');
ylabel('Amplitude (deg)', "FontSize", 12, "Interpreter", 'latex');
title({'Error'}, 'FontSize', 19, 'interpreter','latex');


%% Surface
figure(4);
plot(out.ScopeData3.time,out.ScopeData3.signals(4).values(:,1),'k','LineWidth', 1.5, 'MarkerSize', 1);
grid on;
legend({'surface s'}, "Interpreter", 'latex', 'FontSize', 14);
xlabel('Time (s)', "FontSize", 13, "Interpreter", 'latex');
ylabel('Amplitude (deg)', "FontSize", 12, "Interpreter", 'latex');
title({'Surface '}, 'FontSize', 19, 'interpreter','latex');