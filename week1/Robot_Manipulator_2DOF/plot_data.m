clc; close all;
lw = 1.25;
% load('data1.mat')% without disturbance
load('data2.mat')% with disturbance

%% PID
ref_1 = out.ScopeData.signals(1).values(:,1);
PID_the1 = out.ScopeData.signals(1).values(:,2);
ref_2 = out.ScopeData.signals(2).values(:,1);
PID_the2 = out.ScopeData.signals(2).values(:,2);

PID_e1 = ref_1 - PID_the1;
PID_e2 = ref_2 - PID_the1;
% PID_u1 = out.ScopeData.signals(5).values(:,1,1);
% PID_u2 = out.ScopeData.signals(5).values(:,1,2);

%SMC
SMC_the1 = out1.ScopeData.signals(1).values(:,2);
SMC_the2 = out1.ScopeData.signals(2).values(:,2);

SMC_e1 = ref_1 - SMC_the1;
SMC_e2 = ref_2 - SMC_the2;

SMC_u1 = out1.ScopeData.signals(5).values(:,1,1);
SMC_u2 = out1.ScopeData.signals(5).values(:,1,2);


%TSMC
TSMC_the1 = out2.ScopeData.signals(1).values(:,2);
TSMC_the2 = out2.ScopeData.signals(2).values(:,2);

TSMC_e1 = ref_1 - TSMC_the1;
TSMC_e2 = ref_2 - TSMC_the2;

TSMC_u1 = out2.ScopeData.signals(5).values(:,1,1);
TSMC_u2 = out2.ScopeData.signals(5).values(:,1,2);

% %CTC
% CTC_the1 = out1.ScopeData.signals(1).values(:,2);
% CTC_the2 = out1.ScopeData.signals(2).values(:,2);
% 
% CTC_e1 = ref_1 - CTC_the1;
% CTC_e2 = ref_2 - CTC_the2;

% CTC_u1 = out2.ScopeData.signals(5).values(1,:,:);
% CTC_u2 = out2.ScopeData.signals(5).values(2,:,:);



%Time
time = out.ScopeData.time;

%% Respone the1
figure(1);
plot(time,ref_1,'k','LineWidth', lw, 'MarkerSize', 1);
hold on;
plot(time,PID_the1,'-.k','LineWidth', lw, 'MarkerSize', 1);
hold on;
plot(time,SMC_the1,'-.b','LineWidth', lw, 'MarkerSize', 1);
hold on;
plot(time,TSMC_the1,'-.r','LineWidth', lw, 'MarkerSize', 1);
hold on;
% plot(time,CTC_the1,'-.k','LineWidth', lw, 'MarkerSize', 1);
% hold on;
grid on;
legend({'$\theta_1d$','$\theta_1 PID$','$\theta_1 SMC$','$\theta_1 TSMC$'}, "Interpreter", 'latex', 'FontSize', 14);
xlabel('Time (s)', "FontSize", 13, "Interpreter", 'latex');
ylabel('Amplitude (radian)', "FontSize", 12, "Interpreter", 'latex');
title({'Respone $\theta_1$'}, 'FontSize', 19, 'interpreter','latex');

%% Respone the2
figure(2);
plot(time,ref_2,'k','LineWidth', lw, 'MarkerSize', 1);
hold on;
plot(time,PID_the2,'-.k','LineWidth', lw, 'MarkerSize', 1);
hold on;
plot(time,SMC_the2,'-.b','LineWidth', lw, 'MarkerSize', 1);
hold on;
plot(time,TSMC_the2,'-.r','LineWidth', lw, 'MarkerSize', 1);
hold on;
ylim([-2 2])
grid on;
legend({'$\theta_2d$','$\theta_2 PID$','$\theta_2 SMC$','$\theta_2 TSMC$'}, "Interpreter", 'latex', 'FontSize', 14);
xlabel('Time (s)', "FontSize", 13, "Interpreter", 'latex');
ylabel('Amplitude (radian)', "FontSize", 12, "Interpreter", 'latex');
title({'Respone $\theta_2$'}, 'FontSize', 19, 'interpreter','latex');
ylim([-4 4])

%% Error
figure(3);
plot(time,PID_e1,'k','LineWidth', lw, 'MarkerSize', 1);
hold on;
plot(time,SMC_e1,'-.k','LineWidth', lw, 'MarkerSize', 1);
hold on;
plot(time,TSMC_e1,'-.b','LineWidth', lw, 'MarkerSize', 1);
hold on;
% plot(time,CTC_e1,'r','LineWidth', lw, 'MarkerSize', 1);
% hold on;
grid on;
legend({'$\theta_1 PID$','$\theta_1 SMC$','$\theta_1 TSMC$'}, "Interpreter", 'latex', 'FontSize', 14);
xlabel('Time (s)', "FontSize", 13, "Interpreter", 'latex');
ylabel('Amplitude (radian)', "FontSize", 12, "Interpreter", 'latex');
title({'Error'}, 'FontSize', 19, 'interpreter','latex');
ylim([-2 2])

figure(4);
plot(time,PID_e2,'k','LineWidth', lw, 'MarkerSize', 1);
hold on;
plot(time,SMC_e2,'-.k','LineWidth', lw, 'MarkerSize', 1);
hold on;
plot(time,TSMC_e2,'-.b','LineWidth', lw, 'MarkerSize', 1);
hold on;
grid on;
legend({'$\theta_2 PID$','$\theta_2 SMC$','$\theta_2 TSMC$','$\theta_2 CTC$'}, "Interpreter", 'latex', 'FontSize', 14);
xlabel('Time (s)', "FontSize", 13, "Interpreter", 'latex');
ylabel('Amplitude (radian)', "FontSize", 12, "Interpreter", 'latex');
title({'Error'}, 'FontSize', 19, 'interpreter','latex');
ylim([-2 2])

% %% Control Signal
% figure(5);
% plot(time,PID_u1,'k','LineWidth', lw, 'MarkerSize', 1);
% hold on;
% plot(time,SMC_u1,'b','LineWidth', lw, 'MarkerSize', 1);
% hold on;
% plot(time,TSMC_u1,'r','LineWidth', lw, 'MarkerSize', 1);
% hold on;
% grid on;
% legend({'$\theta_1 SMC$','$\theta_1 TSMC$'}, "Interpreter", 'latex', 'FontSize', 14);
% xlabel('Time (s)', "FontSize", 13, "Interpreter", 'latex');
% ylabel('Amplitude (V)', "FontSize", 12, "Interpreter", 'latex');
% title({'Control Signal'}, 'FontSize', 19, 'interpreter','latex');

% figure(4);
% plot(time,SMC_u2,'k','LineWidth', lw, 'MarkerSize', 1);
% hold on;
% plot(time,TSMC_u2,'b','LineWidth', lw, 'MarkerSize', 1);
% hold on;
% grid on;
% legend({'$\theta_2 SMC$','$\theta_2 TSMC$'}, "Interpreter", 'latex', 'FontSize', 14);
% xlabel('Time (s)', "FontSize", 13, "Interpreter", 'latex');
% ylabel('Amplitude (V)', "FontSize", 12, "Interpreter", 'latex');
% title({'Control Signal'}, 'FontSize', 19, 'interpreter','latex');