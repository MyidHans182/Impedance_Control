clc; close all;
% Declare the Parameters
l1 = 0.3; l2 = 0.3; l3 = 0.2;
num_slices = length(out.the.time); % Get the number of time steps

% Preallocate storage for joint angles
the1r = zeros(1, num_slices);
the2r = zeros(1, num_slices);
the3r = zeros(1, num_slices);
the1  = zeros(1, num_slices);
the2  = zeros(1, num_slices);
the3  = zeros(1, num_slices);

% Extract joint angles from Simulink data
for k = 1:num_slices
    the1r(k) = out.the_r.signals.values( k,1);
    the2r(k) = out.the_r.signals.values(k,2);
    the3r(k) = out.the_r.signals.values(k,3);
    the1(k)  = out.the.signals.values(1, k);
    the2(k)  = out.the.signals.values(2, k);
    the3(k)  = out.the.signals.values(3, k);
end

% Preallocate storage for end-effector positions
x  = zeros(1, num_slices);
y  = zeros(1, num_slices);
z  = zeros(1, num_slices);
x_r = zeros(1, num_slices);
y_r = zeros(1, num_slices);
z_r = zeros(1, num_slices);

% Compute forward kinematics for response and desired trajectory
for k = 1:num_slices
    % Response position
    x(k)  = cos(the1(k)) * (l3 * cos(the2(k) + the3(k)) + l2 * cos(the2(k)));
    y(k)  = sin(the1(k)) * (l3 * cos(the2(k) + the3(k)) + l2 * cos(the2(k)));
    z(k)  = l1 + l3 * sin(the2(k) + the3(k)) + l2 * sin(the2(k));

    % Desired position
    x_r(k) = cos(the1r(k)) * (l3 * cos(the2r(k) + the3r(k)) + l2 * cos(the2r(k)));
    y_r(k) = sin(the1r(k)) * (l3 * cos(the2r(k) + the3r(k)) + l2 * cos(the2r(k)));
    z_r(k) = l1 + l3 * sin(the2r(k) + the3r(k)) + l2 * sin(the2r(k));
end

% Plot the results
figure;
plot3(x_r, y_r, z_r, 'k', 'LineWidth', 1.5);
hold on;
plot3(x, y, z, '-.r', 'LineWidth', 1.5);
grid on;

xlabel('X-axis');
ylabel('Y-axis');
zlabel('Z-axis');
legend('Desired Trajectory', 'Response Trajectory');
title('End-Effector Trajectory Comparison');
