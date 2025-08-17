clc; close all;

% Load data
% load('data1.mat') % without disturbance
load('data2.mat') % with disturbance

% Extract time
time = out.ScopeData.time;

% Extract reference signals
ref_1 = out.ScopeData.signals(1).values(:,1)*180/pi;
ref_2 = out.ScopeData.signals(2).values(:,1)*180/pi;

% Extract PID responses
PID_the1 = out.ScopeData.signals(1).values(:,2)*180/pi;
PID_the2 = out.ScopeData.signals(2).values(:,2)*180/pi;

PID_e1 = ref_1 - PID_the1;
PID_e2 = ref_2 - PID_the2;

% Extract SMC responses
SMC_the1 = out1.ScopeData.signals(1).values(:,2)*180/pi;
SMC_the2 = out1.ScopeData.signals(2).values(:,2)*180/pi;

SMC_e1 = ref_1 - SMC_the1;
SMC_e2 = ref_2 - SMC_the2;

% Extract TSMC responses
TSMC_the1 = out2.ScopeData.signals(1).values(:,2)*180/pi;
TSMC_the2 = out2.ScopeData.signals(2).values(:,2)*180/pi;

TSMC_e1 = ref_1 - TSMC_the1;
TSMC_e2 = ref_2 - TSMC_the2;

% Define plot parameters
lw = 1.25; % Line width
ms = 1; % Marker size
font_size_legend = 14; % Font size for legend
font_size_label = 14; % Font size for labels
font_size_title = 18; % Font size for title
figure_size = [100, 100, 700, 500]; % Figure size [left, bottom, width, height]
background_color = 'w'; % Background color

% Store the responses and their labels in cell arrays
responses = {ref_1, PID_the1, SMC_the1, TSMC_the1};
labels = {'$\theta_1d$', '$\theta_1 PID$', '$\theta_1 SMC$', '$\theta_1 TSMC$'};
line_styles = {'k', 'b', 'r', '--k'};
%%
% Plot the responses using a loop
figure('Position', figure_size, 'Color', background_color);
hold on;
for i = 1:length(responses)
    plot(time, responses{i}, line_styles{i}, 'LineWidth', lw, 'MarkerSize', ms);
end
grid on;
legend(labels, "Interpreter", 'latex', 'FontSize', font_size_legend);
xlabel('Time (s)', "FontSize", font_size_label, "Interpreter", 'latex');
ylabel('Amplitude (Degree)', "FontSize", font_size_label, "Interpreter", 'latex');
title({'Response $\theta_1$'}, 'FontSize', font_size_title, 'Interpreter', 'latex');
ylim([-90 90])

%%
% Store the responses and their labels for theta_2 in cell arrays
responses_theta2 = {ref_2, PID_the2, SMC_the2, TSMC_the2};
labels_theta2 = {'$\theta_2d$', '$\theta_2 PID$', '$\theta_2 SMC$', '$\theta_2 TSMC$'};
% Plot the responses for theta_2 using a loop
figure('Position', figure_size, 'Color', background_color);
hold on;
for i = 1:length(responses_theta2)
    plot(time, responses_theta2{i}, line_styles{i}, 'LineWidth', lw, 'MarkerSize', ms);
end
grid on;
legend(labels_theta2, "Interpreter", 'latex', 'FontSize', font_size_legend);
xlabel('Time (s)', "FontSize", font_size_label, "Interpreter", 'latex');
ylabel('Amplitude (Degree)', "FontSize", font_size_label, "Interpreter", 'latex');
title({'Response $\theta_2$'}, 'FontSize', font_size_title, 'Interpreter', 'latex');
ylim([-170 170])

%%
% Store the error responses and their labels in cell arrays
errors_theta1 = {PID_e1, SMC_e1, TSMC_e1};
labels_theta1 = {'$\theta_1 PID$', '$\theta_1 SMC$', '$\theta_1 TSMC$'};
errors_theta2 = {PID_e2, SMC_e2, TSMC_e2};
labels_theta2 = {'$\theta_2 PID$', '$\theta_2 SMC$', '$\theta_2 TSMC$'};
line_styles = {'k', 'b', 'r'};

% Plot the error responses for theta_1 using a loop
figure('Position', figure_size, 'Color', background_color);
hold on;
for i = 1:length(errors_theta1)
    plot(time, errors_theta1{i}, line_styles{i}, 'LineWidth', lw, 'MarkerSize', ms);
end
grid on;
legend(labels_theta1, "Interpreter", 'latex', 'FontSize', 14);
xlabel('Time (s)', "FontSize", font_size_label, "Interpreter", 'latex');
ylabel('Amplitude (Degree)', "FontSize", font_size_label, "Interpreter", 'latex');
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
ylabel('Amplitude (Degree)', "FontSize", font_size_label, "Interpreter", 'latex');
title({'Error $\theta_2$'}, 'FontSize', font_size_title, 'Interpreter', 'latex');