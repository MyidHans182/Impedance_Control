clc; close all;

% Load data
%% Dm % Bm % Km 
load('Data\111.mat')
load('Data\1110.mat')
load('Data\11100.mat')
load('Data\111000.mat')

% Extract time
time = out.tout;
% Extract reference signals
% ref_1 = out.the_r.signals.values(:,1);
% ref_2 = out.the_r.signals.values(:,2);
num_slices = length(out.tout); % Get the number of time steps
% Preallocate storage for joint angles
ref_1 = zeros(num_slices,1);
ref_2 = zeros(num_slices,1);

%% 
the1 = zeros(num_slices,1);
the2 = zeros(num_slices,1);
%%
Fe_x = zeros(num_slices,1);
Fe_y = zeros(num_slices,1);
Fd_x = zeros(num_slices,1);
Fd_y = zeros(num_slices,1);
u1 = zeros(num_slices,1);
u2 = zeros(num_slices,1);
% Xx = zeros(num_slices,1);
% Xy = zeros(num_slices,1);
% Xe_x = zeros(num_slices,1);
% Xe_y = zeros(num_slices,1);
% Xd_x = zeros(num_slices,1);
% Xd_y = zeros(num_slices,1);

% Extract joint angles from Simulink data
for k = 1:num_slices
    %% ref1 and ref2
    ref_1(k) = out.the_r.signals.values(1,1,k);
    ref_2(k) = out.the_r.signals.values(2,1,k);

    %% the1 and the2
    the1(k) = out.the.signals.values(k,1);
    the2(k) = out.the.signals.values(k,2);

    %% Fe and Fd
    Fe_x(k) = out.F.signals.values(1,1,k);
    Fe_y(k) = out.F.signals.values(2,1,k);
    Fd_x(k) = out.F.signals.values(3,1,k);
    Fd_y(k) = out.F.signals.values(4,1,k);

    % %% U Control



    %%
    % Xx(k) = out.X.signals.values(k,1);
    % Xy(k) = out.X.signals.values(k,2);
    % Xe_x(k) = out.Xe.signals.values(1,1,k);
    % Xe_y(k) = out.Xe.signals.values(2,1,k);
    % Xd_x(k) = out.Xd.signals.values(1,1,k);
    % Xd_y(k) = out.Xd.signals.values(2,1,k);
end

%% Error SMC
% ================================================== %
e1 = ref_1 - the1;
e2 = ref_2 - the2;
e3 = Fd_y  - Fe_y;
% ================================================== %


% Define plot parameters
lw = 1.5; % Line width
ms = 1; % Marker size
font_size_legend = 14; % Font size for legend
font_size_label = 14; % Font size for labels
font_size_title = 18; % Font size for title
figure_size = [100, 100, 700, 500]; % Figure size [left, bottom, width, height]
background_color = 'w'; % Background color
% ==================================================================================================== %
responses = {ref_1, the1};
labels = {'Desired', 'SMC'};
line_styles = {'k', '-.b'};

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

% % ==================================================================================================== %
responses_theta2 = {ref_2, the2};
labels_theta2 = {'Desired', 'SMC'};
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

% Plot the error responses for theta_1 using a loop
figure('Position', figure_size, 'Color', background_color);
hold on;
plot(time, e1, 'k', 'LineWidth', lw, 'MarkerSize', ms);
grid on;
legend('SMC', "Interpreter", 'latex', 'FontSize', 14);
xlabel('Time (s)', "FontSize", font_size_label, "Interpreter", 'latex');
ylabel('Amplitude (Radian)', "FontSize", font_size_label, "Interpreter", 'latex');
title({'Error $\theta_1$'}, 'FontSize', font_size_title, 'Interpreter', 'latex');

% Plot the error responses for theta_2 using a loop
figure('Position', figure_size, 'Color', background_color);
hold on;
plot(time, e2, 'k', 'LineWidth', lw, 'MarkerSize', ms);
grid on;
legend('SMC', "Interpreter", 'latex', 'FontSize', 14);
xlabel('Time (s)', "FontSize", font_size_label, "Interpreter", 'latex');
ylabel('Amplitude (Radian)', "FontSize", font_size_label, "Interpreter", 'latex');
title({'Error $\theta_2$'}, 'FontSize', font_size_title, 'Interpreter', 'latex');
% 
% Plot the error responses for theta_2 using a loop
figure('Position', figure_size, 'Color', background_color);
hold on;
plot(time, e3, 'k', 'LineWidth', lw, 'MarkerSize', ms);
grid on;
legend('SMC', "Interpreter", 'latex', 'FontSize', 14);
xlabel('Time (s)', "FontSize", font_size_label, "Interpreter", 'latex');
ylabel('Amplitude (Nm)', "FontSize", font_size_label, "Interpreter", 'latex');
title({'Error Force'}, 'FontSize', font_size_title, 'Interpreter', 'latex');
% %====================================================================================================%
% 
% % Plot the error responses for theta_1 using a loop
% figure('Position', figure_size, 'Color', background_color);
% hold on;
% plot(time, u1, 'r', 'LineWidth', lw, 'MarkerSize', ms);
% grid on;
% legend('SMC', "Interpreter", 'latex', 'FontSize', 14);
% xlabel('Time (s)', "FontSize", font_size_label, "Interpreter", 'latex');
% ylabel('Amplitude (V)', "FontSize", font_size_label, "Interpreter", 'latex');
% title({'Control Signal $\theta_1$'}, 'FontSize', font_size_title, 'Interpreter', 'latex');
% 
% % Plot the error responses for theta_2 using a loop
% figure('Position', figure_size, 'Color', background_color);
% hold on;
% plot(time, u2, 'r', 'LineWidth', lw, 'MarkerSize', ms);
% grid on;
% legend('SMC', "Interpreter", 'latex', 'FontSize', 14);
% xlabel('Time (s)', "FontSize", font_size_label, "Interpreter", 'latex');
% ylabel('Amplitude (V)', "FontSize", font_size_label, "Interpreter", 'latex');
% title({'Control Signal $\theta_2$'}, 'FontSize', font_size_title, 'Interpreter', 'latex');
% 
% 
% F_theta1 = {Fd_x, Fe_x};
% labels_F = {'Fd', 'Fe'};
% % Plot the responses for theta_2 using a loop
% figure('Position', figure_size, 'Color', background_color);
% hold on;
% for i = 1:length(F_theta1)
%     plot(time, F_theta1{i}, line_styles{i}, 'LineWidth', lw, 'MarkerSize', ms);
% end
% grid on;
% legend(labels_F, "Interpreter", 'latex', 'FontSize', font_size_legend);
% xlabel('Time (s)', "FontSize", font_size_label, "Interpreter", 'latex');
% ylabel('Amplitude (Nm)', "FontSize", font_size_label, "Interpreter", 'latex');
% title({'X-Direction'}, 'FontSize', font_size_title, 'Interpreter', 'latex');
% 
% 
% 
% 
% X_labels = {'Xdesired','Ximp'};
% figure('Position', figure_size, 'Color', background_color);
% plot(time, Xd_x, 'k', 'LineWidth', lw, 'MarkerSize', ms);
% hold on;
% plot(time, Xx, 'b', 'LineWidth', lw, 'MarkerSize', ms);
% hold on;
% plot(time, Xe_x, '-.r', 'LineWidth', lw, 'MarkerSize', ms);
% grid on;
% legend(X_labels, "Interpreter", 'latex', 'FontSize', font_size_legend);
% xlabel('Time (s)', "FontSize", font_size_label, "Interpreter", 'latex');
% ylabel('Position (m)', "FontSize", font_size_label, "Interpreter", 'latex');
% title({'X-Direction'}, 'FontSize', font_size_title, 'Interpreter', 'latex');
% 
% X_label = {Xy,Xe_y};
% X_labels = {'Ydesired','Yimp'};
% figure('Position', figure_size, 'Color', background_color);
% plot(time, Xd_y, 'k', 'LineWidth', lw, 'MarkerSize', ms);
% hold on;
% plot(time, Xy, 'b', 'LineWidth', lw, 'MarkerSize', ms);
% hold on;
% plot(time, Xe_y, '-.r', 'LineWidth', lw, 'MarkerSize', ms);
% grid on;
% legend(X_labels, "Interpreter", 'latex', 'FontSize', font_size_legend);
% xlabel('Time (s)', "FontSize", font_size_label, "Interpreter", 'latex');
% ylabel('Position (m)', "FontSize", font_size_label, "Interpreter", 'latex');
% title({'Y-Direction'}, 'FontSize', font_size_title, 'Interpreter', 'latex');