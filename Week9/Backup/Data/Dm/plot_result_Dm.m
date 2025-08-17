clc; close all;

% Load all datasets
datasets = {'Data\Dm\110001000.mat', 'Data\Dm\1010001000.mat', 'Data\Dm\10010001000.mat'}; % Add your 5th dataset

num_datasets = length(datasets);
data_outs = cell(1, num_datasets);
for d = 1:num_datasets
    data_outs{d} = load(datasets{d});
end

% Extract time and reference from the first dataset (assuming they are consistent)
out = data_outs{1}.out;
time = out.tout;
num_slices = length(time);
ref_1 = zeros(num_slices, 1);
ref_2 = zeros(num_slices, 1);
for k = 1:num_slices
    ref_1(k) = out.the_r.signals.values(1,1,k);
    ref_2(k) = out.the_r.signals.values(2,1,k);
end

% Preallocate storage for all datasets
all_the1 = zeros(num_slices, num_datasets);
all_the2 = zeros(num_slices, num_datasets);
all_Fe_y = zeros(num_slices, num_datasets);
all_Fd_y = zeros(num_slices, num_datasets);
all_u1 = zeros(num_slices, num_datasets);
all_u2 = zeros(num_slices, num_datasets);
% Extract data from each dataset
for d = 1:num_datasets
    out = data_outs{d}.out;
    the1 = zeros(num_slices, 1);
    the2 = zeros(num_slices, 1);
    Fe_y = zeros(num_slices, 1);
    Fd_y = zeros(num_slices, 1);
    for k = 1:num_slices
        the1(k) = out.the.signals.values(k, 1);
        the2(k) = out.the.signals.values(k, 2);
        Fe_y(k) = out.F.signals.values(2, 1, k);
        Fd_y(k) = out.F.signals.values(4, 1, k);
    end
    all_the1(:, d) = the1;
    all_the2(:, d) = the2;
    all_Fe_y(:, d) = Fe_y;
    all_Fd_y(:, d) = Fd_y;
    u_data = out.u.signals.values;
    all_u1(:, d) = squeeze(u_data(1,1,:)); 
    all_u2(:, d) = squeeze(u_data(2,1,:)); 
end

% Compute errors for all datasets
all_e1 = ref_1 - all_the1;
all_e2 = ref_2 - all_the2;
all_e3 = all_Fd_y - all_Fe_y;

% Define plot parameters
lw = 1.5; ms = 1;
font_size_legend = 10; font_size_label = 14; font_size_title = 18;
figure_size = [100, 100, 700, 500]; background_color = 'w';
colors = {'-.k', '-.b', '-.r', '-.m', '-.g'}; % Colors for each dataset
line_styles = {'-', '--', ':', '-.', '-'}; % Line styles
dataset_labels = {'Dm=1', 'Dm=10', 'Dm=100'}; % Customize labels

%% Plot θ1 Response
figure('Position', figure_size, 'Color', background_color);
hold on;
plot(time, ref_1, 'k', 'LineWidth', lw, 'DisplayName', 'Desired');
for d = 1:num_datasets
    plot(time, all_the1(:, d),  colors{d}, ...
        'LineWidth', lw, 'DisplayName', ['Bm = 1000, Km = 1000 (' dataset_labels{d} ')']);
end
grid on;
legend('Interpreter', 'latex', 'FontSize', font_size_legend);
xlabel('Time (s)', 'FontSize', font_size_label, 'Interpreter', 'latex');
ylabel('Amplitude (Radian)', 'FontSize', font_size_label, 'Interpreter', 'latex');
title('Response $\theta_1$', 'FontSize', font_size_title, 'Interpreter', 'latex');
axes('position',[0.55 0.35 0.35 0.35]);
box on;
index = time > 3.5 & time < 5;
hold on;
plot(time(index), ref_1(index), 'k', 'LineWidth', 1);
for d = 1:num_datasets
    plot(time(index), all_the1(index, d), colors{d}, 'LineWidth', 1);
end
grid on;
% === Tự động tính giá trị Ymin và Ymax cho zoom ===
% Y_zoom = [ref_1(index), all_the1(index, :)]; % Ghép theo chiều ngang [n × (1+d)]
% y_min = min(Y_zoom, [], 'all');
% y_max = max(Y_zoom, [], 'all');

% Tăng một chút khoảng cách để nhìn dễ hơn
% padding =0.005* (y_max - y_min);
% ylim([y_min - padding, y_max + padding]);
ylim([-0.01 0.06])
xlim([3.5, 5]); % Thời gian zoom vào
set(gca, 'FontSize', 8);
exportgraphics(gcf, 'D:\Hoang_Project\Years\2024\Study\Advanced_Control_VuAnh\Week9\Backup\Data\Dm\respone_the1.png', 'Resolution', 300);
%% Plot θ2 Response
figure('Position', figure_size, 'Color', background_color);
hold on;
plot(time, ref_2, 'k', 'LineWidth', lw, 'DisplayName', 'Desired');
for d = 1:num_datasets
    plot(time, all_the2(:, d), colors{d}, ...
        'LineWidth', lw, 'DisplayName', ['Bm =1000, Km = 1000 (' dataset_labels{d} ')']);
end
grid on;
legend('Interpreter', 'latex', 'FontSize', font_size_legend);
xlabel('Time (s)', 'FontSize', font_size_label, 'Interpreter', 'latex');
ylabel('Amplitude (Radian)', 'FontSize', font_size_label, 'Interpreter', 'latex');
title('Response $\theta_2$', 'FontSize', font_size_title, 'Interpreter', 'latex');
axes('position',[0.35 0.15 0.35 0.35]);
box on;
index = time > 3.5 & time < 5;
hold on;
plot(time(index), ref_2(index), 'k', 'LineWidth', 1);
for d = 1:num_datasets
    plot(time(index), all_the2(index, d), colors{d}, 'LineWidth', 1);
end
grid on;
xlim([3.5, 5]); % Thời gian zoom vào
set(gca, 'FontSize', 8);
exportgraphics(gcf, 'D:\Hoang_Project\Years\2024\Study\Advanced_Control_VuAnh\Week9\Backup\Data\Dm\respone_the2.png', 'Resolution', 300);
%% Plot θ1 Error
figure('Position', figure_size, 'Color', background_color);
hold on;
for d = 1:num_datasets
    plot(time, all_e1(:, d), colors{d}, ...
        'LineWidth', lw, 'DisplayName', ['Bm =1000, Km = 1000 (' dataset_labels{d} ')']);
end
grid on;
legend('Interpreter', 'latex', 'FontSize', font_size_legend);
xlabel('Time (s)', 'FontSize', font_size_label, 'Interpreter', 'latex');
ylabel('Amplitude (Radian)', 'FontSize', font_size_label, 'Interpreter', 'latex');
title('Error $\theta_1$', 'FontSize', font_size_title, 'Interpreter', 'latex');
exportgraphics(gcf, 'D:\Hoang_Project\Years\2024\Study\Advanced_Control_VuAnh\Week9\Backup\Data\Dm\Error_the1.png', 'Resolution', 300);

%% Plot θ2 Error
figure('Position', figure_size, 'Color', background_color);
hold on;
for d = 1:num_datasets
    plot(time, all_e2(:, d), colors{d}, ...
        'LineWidth', lw, 'DisplayName', ['Bm =1000, Km = 1000 (' dataset_labels{d} ')']);
end
grid on;
legend('Interpreter', 'latex', 'FontSize', font_size_legend);
xlabel('Time (s)', 'FontSize', font_size_label, 'Interpreter', 'latex');
ylabel('Amplitude (Radian)', 'FontSize', font_size_label, 'Interpreter', 'latex');
title('Error $\theta_2$', 'FontSize', font_size_title, 'Interpreter', 'latex');
exportgraphics(gcf, 'D:\Hoang_Project\Years\2024\Study\Advanced_Control_VuAnh\Week9\Backup\Data\Dm\Error_the2.png', 'Resolution', 300);

%% Plot Force Error
figure('Position', figure_size, 'Color', background_color);
hold on;
for d = 1:num_datasets
    plot(time, all_e3(:, d), colors{d}, ...
        'LineWidth', lw, 'DisplayName', ['Bm =1000, Km = 1000 (' dataset_labels{d} ')']);
end
grid on;
legend('Interpreter', 'latex', 'FontSize', font_size_legend);
xlabel('Time (s)', 'FontSize', font_size_label, 'Interpreter', 'latex');
ylabel('Amplitude (Nm)', 'FontSize', font_size_label, 'Interpreter', 'latex');
title('Error Force', 'FontSize', font_size_title, 'Interpreter', 'latex');
exportgraphics(gcf, 'D:\Hoang_Project\Years\2024\Study\Advanced_Control_VuAnh\Week9\Backup\Data\Dm\Error_force.png', 'Resolution', 300);

%% Plot Force
figure('Position', figure_size, 'Color', background_color);
hold on;
plot(time, Fd_y, 'k', 'LineWidth', lw, 'DisplayName', 'Desired');
for d = 1:num_datasets
    plot(time, all_Fe_y(:, d), colors{d}, ...
        'LineWidth', lw, 'DisplayName', ['Bm =1000, Km = 1000 (' dataset_labels{d} ')']);
end
grid on;
legend('Interpreter', 'latex', 'FontSize', font_size_legend);
xlabel('Time (s)', 'FontSize', font_size_label, 'Interpreter', 'latex');
ylabel('Amplitude (Nm)', 'FontSize', font_size_label, 'Interpreter', 'latex');
title('Response Force', 'FontSize', font_size_title, 'Interpreter', 'latex');
exportgraphics(gcf, 'D:\Hoang_Project\Years\2024\Study\Advanced_Control_VuAnh\Week9\Backup\Data\Dm\Respone_Force.png', 'Resolution', 300);

%% Plot Control Signal
%% Plot Control Signal u1
figure('Position', figure_size, 'Color', background_color);
hold on;
for d = 1:num_datasets
    plot(time, all_u1(:, d), ...
        colors{d}, ...
        'LineWidth', lw, 'DisplayName', [dataset_labels{d}]);
end
grid on;
legend('Interpreter', 'latex', 'FontSize', font_size_legend, 'Location', 'best');
xlabel('Time (s)', 'FontSize', font_size_label, 'Interpreter', 'latex');
ylabel('Control Signal $u_1$ (Nm)', 'FontSize', font_size_label, 'Interpreter', 'latex');
title('Control Signal $u_1$', 'FontSize', font_size_title, 'Interpreter', 'latex');
exportgraphics(gcf, 'D:\Hoang_Project\Years\2024\Study\Advanced_Control_VuAnh\Week9\Backup\Data\Dm\control_u1.png', 'Resolution', 300);

%% Plot Control Signal u2
figure('Position', figure_size, 'Color', background_color);
hold on;
for d = 1:num_datasets
    plot(time, all_u2(:, d), ...
        colors{d}, ...
        'LineWidth', lw, 'DisplayName', dataset_labels{d});
end
grid on;
legend('Interpreter', 'latex', 'FontSize', font_size_legend, 'Location', 'best');
xlabel('Time (s)', 'FontSize', font_size_label, 'Interpreter', 'latex');
ylabel('Control Signal $u_2$ (Nm)', 'FontSize', font_size_label, 'Interpreter', 'latex');
title('Control Signal $u_2$', 'FontSize', font_size_title, 'Interpreter', 'latex');
exportgraphics(gcf, 'D:\Hoang_Project\Years\2024\Study\Advanced_Control_VuAnh\Week9\Backup\Data\Dm\control_u2.png', 'Resolution', 300);
