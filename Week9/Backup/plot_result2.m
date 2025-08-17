clc; close all;

% Load data
load("D:\Hoang_Project\Years\2024\Study\Advanced_Control_VuAnh\Week9\Backup\Data\250313.mat")
% Extract time
time = out.tout  ;
% Extract reference signals
ref_1 = out.the_r.signals.values(:,1);
ref_2 = out.the_r.signals.values(:,2);
num_slices = length(out.tout); % Get the number of time steps
% Preallocate storage for joint angles
the1_pd = zeros(num_slices,1);
the2_pd = zeros(num_slices,1);
the1_smc = zeros(num_slices,1);
the2_smc = zeros(num_slices,1);
the1_tsmc = zeros(num_slices,1);
the2_tsmc = zeros(num_slices,1);

u1_pd = zeros(num_slices,1);
u2_pd = zeros(num_slices,1);
u1_smc = zeros(num_slices,1);
u2_smc = zeros(num_slices,1);
u1_tsmc = zeros(num_slices,1);
u2_tsmc = zeros(num_slices,1);


% Extract joint angles from Simulink data
for k = 1:num_slices
    the1_pd(k) = out.the_pd.signals.values(1,1,k);
    the2_pd(k) = out.the_pd.signals.values(2,1,k);
    the1_smc(k) = out.the_smc.signals.values(1,1,k);
    the2_smc(k) = out.the_smc.signals.values(2,1,k);
    the1_tsmc(k) = out.the_tsmc.signals.values(1,1,k);
    the2_tsmc(k) = out.the_tsmc.signals.values(2,1,k);

    u1_pd(k) = out.u_control.signals.values(1,1,k);
    u2_pd(k) = out.u_control.signals.values(2,1,k);
    u1_smc(k) = out.u_control.signals.values(3,1,k);
    u2_smc(k) = out.u_control.signals.values(4,1,k);
    u1_tsmc(k) =out.u_control.signals.values(5,1,k);
    u2_tsmc(k) = out.u_control.signals.values(6,1,k);
end

%% Error PID, SMC, TSMC
% ================================================== %
PID_e1 = ref_1 - the1_pd;
PID_e2 = ref_2 - the2_pd;
% ================================================== %
SMC_e1 = ref_1 - the1_smc;
SMC_e2 = ref_2 - the2_smc;
% ================================================== %
TSMC_e1 = ref_1 - the1_tsmc;
TSMC_e2 = ref_2 - the2_tsmc;
% ================================================== %

% Define plot parameters
lw = 1.25; % Line width
ms = 1; % Marker size
font_size_legend = 14; % Font size for legend
font_size_label = 14; % Font size for labels
font_size_title = 18; % Font size for title
figure_size = [100, 100, 700, 500]; % Figure size [left, bottom, width, height]
background_color = 'w'; % Background color
% ==================================================================================================== %
responses = {ref_1, the1_pd, the1_smc, the1_tsmc};
labels = {'$\theta_1d$', '$\theta_1 PD$', '$\theta_1 SMC$', '$\theta_1 TSMC$'};
line_styles = {'k', '-.b', '-.r', '-.m'};

figure('Position', figure_size, 'Color', background_color);
hold on;
for i = 1:length(responses)
    plot(time, responses{i}, line_styles{i}, 'LineWidth', lw, 'MarkerSize', ms);
end
grid on;
legend(labels, "Interpreter", 'latex', 'FontSize', font_size_legend);
xlabel('Time (s)', "FontSize", font_size_label, "Interpreter", 'latex');
ylabel('Amplitude (Radian)', "FontSize", font_size_label, "Interpreter", 'latex');
title({'Response $\theta_1$'}, 'FontSize', font_size_title, 'Interpreter', 'latex');

% ==================================================================================================== %
responses_theta2 = {ref_2, the2_pd, the2_smc, the2_tsmc};
labels_theta2 = {'$\theta_2d$', '$\theta_2 PD$', '$\theta_2 SMC$', '$\theta_2 TSMC$'};
% Plot the responses for theta_2 using a loop
figure('Position', figure_size, 'Color', background_color);
hold on;
for i = 1:length(responses_theta2)
    plot(time, responses_theta2{i}, line_styles{i}, 'LineWidth', lw, 'MarkerSize', ms);
end
grid on;
legend(labels_theta2, "Interpreter", 'latex', 'FontSize', font_size_legend);
xlabel('Time (s)', "FontSize", font_size_label, "Interpreter", 'latex');
ylabel('Amplitude (Radian)', "FontSize", font_size_label, "Interpreter", 'latex');
title({'Response $\theta_2$'}, 'FontSize', font_size_title, 'Interpreter', 'latex');
%====================================================================================================%


% Store the error responses and their labels in cell arrays
errors_theta1 = {PID_e1, SMC_e1, TSMC_e1};
labels_theta1 = {'$\theta_1 PD$', '$\theta_1 SMC$', '$\theta_1 TSMC$'};
errors_theta2 = {PID_e2, SMC_e2, TSMC_e2};
labels_theta2 = {'$\theta_2 PD$', '$\theta_2 SMC$', '$\theta_2 TSMC$'};
line_styles = {'-.k', '-.b', '-.r'};

% Plot the error responses for theta_1 using a loop
figure('Position', figure_size, 'Color', background_color);
hold on;
for i = 1:length(errors_theta1)
    plot(time, errors_theta1{i}, line_styles{i}, 'LineWidth', lw, 'MarkerSize', ms);
end
grid on;
legend(labels_theta1, "Interpreter", 'latex', 'FontSize', 14);
xlabel('Time (s)', "FontSize", font_size_label, "Interpreter", 'latex');
ylabel('Amplitude (Radian)', "FontSize", font_size_label, "Interpreter", 'latex');
title({'Error $\theta_1$'}, 'FontSize', font_size_title, 'Interpreter', 'latex');

% Plot the error responses for theta_2 using a loop
figure('Position', figure_size, 'Color', background_color);
hold on;
for i = 1:length(errors_theta2)
    plot(time, errors_theta2{i}, line_styles{i}, 'LineWidth', lw, 'MarkerSize', ms);
end
grid on;
legend(labels_theta2, "Interpreter", 'latex', 'FontSize', 14);
xlabel('Time (s)', "FontSize", font_size_label, "Interpreter", 'latex');
ylabel('Amplitude (Radian)', "FontSize", font_size_label, "Interpreter", 'latex');
title({'Error $\theta_2$'}, 'FontSize', font_size_title, 'Interpreter', 'latex');

%====================================================================================================%
% Store the error responses and their labels in cell arrays
u_theta1 = {u1_pd, u1_smc, u1_tsmc};
labels_theta1 = {'$\theta_1 PD$', '$\theta_1 SMC$', '$\theta_1 TSMC$'};
u_theta2 = {u2_pd, u2_smc, u2_tsmc};
labels_theta2 = {'$\theta_2 PD$', '$\theta_2 SMC$', '$\theta_2 TSMC$'};
line_styles = {'-.k', '-.b', '-.r'};

% Plot the error responses for theta_1 using a loop
figure('Position', figure_size, 'Color', background_color);
hold on;
for i = 1:length(u_theta1)
    plot(time, u_theta1{i}, line_styles{i}, 'LineWidth', lw, 'MarkerSize', ms);
end
grid on;
legend(labels_theta1, "Interpreter", 'latex', 'FontSize', 14);
xlabel('Time (s)', "FontSize", font_size_label, "Interpreter", 'latex');
ylabel('Amplitude (V)', "FontSize", font_size_label, "Interpreter", 'latex');
title({'Control Signal $\theta_1$'}, 'FontSize', font_size_title, 'Interpreter', 'latex');

% Plot the error responses for theta_2 using a loop
figure('Position', figure_size, 'Color', background_color);
hold on;
for i = 1:length(u_theta2)
    plot(time, u_theta2{i}, line_styles{i}, 'LineWidth', lw, 'MarkerSize', ms);
end
grid on;
legend(labels_theta2, "Interpreter", 'latex', 'FontSize', 14);
xlabel('Time (s)', "FontSize", font_size_label, "Interpreter", 'latex');
ylabel('Amplitude (V)', "FontSize", font_size_label, "Interpreter", 'latex');
title({'Control Signal $\theta_2$'}, 'FontSize', font_size_title, 'Interpreter', 'latex');