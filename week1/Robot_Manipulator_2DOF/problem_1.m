clc; close all;clear all;
% Initialize arrays to store results
theta1_history = [];
theta2_history = [];
theta3_history = [];
% Parameters
l1 = 1; % Link length 1
l2 = 1; % Link length 2
l3 = 1; % Link length 3
x_end = [];
y_end = [];
x_error = [];
y_error = [];
manipulability_history = [];
step = zeros(10000,1);
% Define the desired end-effector positions (a sample path)
x_path = linspace(0.5, 1.5, 50); % x-coordinates of the path
y_path = linspace(0.5, 1.0, 50); % y-coordinates of the path
% Loop through each target point on the path
for i = 1:length(x_path)
    % Desired end-effector position
    x_desired = x_path(i);
    y_desired = y_path(i);

    % Inverse Kinematics (IK) solution for 3-DOF
    % Assuming an arbitrary initial guess for joint angles
    theta1 = atan2(y_desired, x_desired);
    theta2 = pi/4; % Initialize with a sample value
    theta3 = pi/4; % Initialize with a sample value

    % Calculate Forward Kinematics
    x = l1 * cos(theta1) + l2 * cos(theta1 + theta2) + l3 * cos(theta1 + theta2 + theta3);
    y = l1 * sin(theta1) + l2 * sin(theta1 + theta2) + l3 * sin(theta1 + theta2 + theta3);

    % Error between desired and current position
    error_x = x_desired - x;
    error_y = y_desired - y;

    % Update joint angles to reduce error while considering manipulability
    while norm([error_x, error_y]) > 1e-3
        % Jacobian matrix calculation
        J = [-l1 * sin(theta1) - l2 * sin(theta1 + theta2) - l3 * sin(theta1 + theta2 + theta3), -l2 * sin(theta1 + theta2) - l3 * sin(theta1 + theta2 + theta3), -l3 * sin(theta1 + theta2 + theta3);
              l1 * cos(theta1) + l2 * cos(theta1 + theta2) + l3 * cos(theta1 + theta2 + theta3),  l2 * cos(theta1 + theta2) + l3 * cos(theta1 + theta2 + theta3),  l3 * cos(theta1 + theta2 + theta3)];

        % Manipulability measure (Yoshikawa's measure)
        manipulability = sqrt(det(J * J'));
        manipulability_history = [manipulability_history; manipulability];
        % Avoid singularities by adding a small offset to manipulability
        if manipulability < 0.1
            manipulability = 0.1;
        end

        % Update joint angles to reduce error while considering manipulability
        delta_theta = pinv(J) * [error_x; error_y];
        theta1 = theta1 + delta_theta(1) * manipulability;
        theta2 = theta2 + delta_theta(2) * manipulability;
        theta3 = theta3 + delta_theta(3) * manipulability;

        % Recalculate end-effector position and error
        x = l1 * cos(theta1) + l2 * cos(theta1 + theta2) + l3 * cos(theta1 + theta2 + theta3);
        y = l1 * sin(theta1) + l2 * sin(theta1 + theta2) + l3 * sin(theta1 + theta2 + theta3);

        error_x = x_desired - x;
        error_y = y_desired - y;
    end

    % Store the joint angles, end-effector position, and error
    theta1_history = [theta1_history; theta1];
    theta2_history = [theta2_history; theta2];
    theta3_history = [theta3_history; theta3];
    x_end = [x_end; x];
    y_end = [y_end; y];
    x_error = [x_error; error_x];
    y_error = [y_error; error_y];
end

% Plot Results
figure;
subplot(4,1,1);
plot(x_path, y_path, '-.r', 'LineWidth', 1.5); hold on;
plot(x_end, y_end, '-.b', 'LineWidth', 1.5);
xlabel('X Position (m)');
ylabel('Y Position (m)');
title('End-Effector Path');
legend('Desired Path', 'Actual Path');

subplot(4,1,2);
plot(x_error, 'r', 'LineWidth', 1.5);
xlabel('Step');
ylabel('X Error (m)');
title('Error in X Position');

subplot(4,1,3);
plot(y_error, 'b', 'LineWidth', 1.5);
xlabel('Step');
ylabel('Y Error (m)');
title('Error in Y Position');

subplot(4,1,4);
plot(manipulability_history, 'k', 'LineWidth', 1.5);
xlabel('Step');
ylabel('Manipulability');
title('Manipulability Measure (Yoshikawa)');