clc; close all;clear all;
% Given joint angles (example values in radians)
theta1 = pi/4;
theta2 = pi/6;
theta3 = pi/3;

% Known (incorrect) link lengths
l1_known = 1;
l2_known = 1;
l3_known = 1;

% Real link lengths
l1_real = 0.95;
l2_real = 0.95;
l3_real = 0.95;

% Forward Kinematics with Known Link Lengths
x_computed = l1_known * cos(theta1) + l2_known * cos(theta1 + theta2) + l3_known * cos(theta1 + theta2 + theta3);
y_computed = l1_known * sin(theta1) + l2_known * sin(theta1 + theta2) + l3_known * sin(theta1 + theta2 + theta3);

% Forward Kinematics with Real Link Lengths
x_real = l1_real * cos(theta1) + l2_real * cos(theta1 + theta2) + l3_real * cos(theta1 + theta2 + theta3);
y_real = l1_real * sin(theta1) + l2_real * sin(theta1 + theta2) + l3_real * sin(theta1 + theta2 + theta3);

% Plot Computed, Real, and Calibrated Configurations
figure;
hold on;
plot([0, l1_known * cos(theta1), l1_known * cos(theta1) + l2_known * cos(theta1 + theta2), x_computed], ...
     [0, l1_known * sin(theta1), l1_known * sin(theta1) + l2_known * sin(theta1 + theta2), y_computed], ...
     'ro-', 'DisplayName', 'Computed (Known Lengths)', 'LineWidth', 1.5);
plot([0, l1_real * cos(theta1), l1_real * cos(theta1) + l2_real * cos(theta1 + theta2), x_real], ...
     [0, l1_real * sin(theta1), l1_real * sin(theta1) + l2_real * sin(theta1 + theta2), y_real], ...
     'bo-', 'DisplayName', 'Real (Actual Lengths)', 'LineWidth', 1.5);

% Add end-effector positions
scatter(x_computed, y_computed, 100, 'r', 'filled', 'DisplayName', 'End-Effector (Computed)');
scatter(x_real, y_real, 100, 'b', 'filled', 'DisplayName', 'End-Effector (Real)');

xlabel('X Position');
ylabel('Y Position');
ylim([0 3])
xlim([0 2])

title('Kinematic Calibration of 3-Link Manipulator');
legend;
grid on;
axis equal;
hold off;
