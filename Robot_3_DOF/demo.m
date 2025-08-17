clear all;
tspan = [0 15];
x0 = [0; 0; 0; 0]; % [theta1, theta2, theta1_dot, theta2_dot]
options = odeset('RelTol', 1e-6);

[t, x] = ode45(@(t,x) robot_dynamics(t,x), tspan, x0, options);

function dxdt = robot_dynamics(t, x)
    theta1 = x(1); theta2 = x(2); theta1_dot = x(3); theta2_dot = x(4);
    
    % Desired trajectory
    xd = 0.1 + 0.3 * t / 15; yd = -0.2 * t / 15;
    [theta1_d, theta2_d] = inverse_kinematics(xd, yd);
    theta1_dd = 0; theta2_dd = 0; % Giả định gia tốc mong muốn = 0
    
    % Computed Torque Control
    [u1, u2] = computed_torque_control(theta1, theta2, theta1_dot, theta2_dot, theta1_d, theta2_d, theta1_dd, theta2_dd);
    
    % Environment force
    [x_end, y_end] = forward_kinematics(theta1, theta2);
    [fx, fy] = environment(x_end, y_end);
    tau_c = jacobian_transpose(theta1, theta2) * [fx; fy];
    u1 = u1 - tau_c(1); u2 = u2 - tau_c(2);
    
    % Impedance Control
    [xr, yr] = impedance_control(x_end, y_end, xd, yd, fx, fy);
    [theta1_r, theta2_r] = inverse_kinematics(xr, yr);
    theta1_dd = 0; theta2_dd = 0; % Cần tinh chỉnh
    
    % Robot dynamics
    [~, ~, theta1_ddot, theta2_ddot] = robot_dynamics_model(theta1, theta2, theta1_dot, theta2_dot, u1, u2);
    dxdt = [theta1_dot; theta2_dot; theta1_ddot; theta2_ddot];
end

function [theta1_d, theta2_d] = inverse_kinematics(x, y)
    l1 = 0.16; l2 = 0.16;
    c2 = (x^2 + y^2 - l1^2 - l2^2) / (2 * l1 * l2);
    s2 = sqrt(1 - c2^2);
    theta2_d = atan2(s2, c2);
    theta1_d = atan2(y, x) - atan2(l2 * s2, l1 + l2 * c2);
end

function [x, y] = forward_kinematics(theta1, theta2)
    l1 = 0.16; l2 = 0.16;
    x = l1 * cos(theta1) + l2 * cos(theta1 + theta2);
    y = l1 * sin(theta1) + l2 * sin(theta1 + theta2);
end

function [u1, u2] = computed_torque_control(theta1, theta2, theta1_dot, theta2_dot, theta1_d, theta2_d, theta1_dd, theta2_dd)
    % (Code tương tự như trên)
end

function [fx, fy] = environment(x, y)
    Ke = 2000; Be = 0.1;
    Xe = 0.2; Ye = 0;
    x_dot = 0.02; % Giả định
    fx = Ke * (x - Xe) + Be * x_dot;
    fy = 0;
end

function [xr, yr] = impedance_control(x, y, xd, yd, fx, fy)
    Mr = 2 * eye(2); Dr = 2 * eye(2); Kr = 90 * eye(2);
    e = [xd - x; yd - y]; e_dot = [0; 0];
    u = Mr * [0; 0] + Dr * e_dot + Kr * e - [fx; fy];
    xr = x + u(1) * 0.01;
    yr = y + u(2) * 0.01;
end

function [theta1_dot, theta2_dot, theta1_ddot, theta2_ddot] = robot_dynamics_model(theta1, theta2, theta1_dot, theta2_dot, u1, u2)
    % (Code tương tự như trên)
end

function J = jacobian_transpose(theta1, theta2)
    l1 = 0.16; l2 = 0.16;
    J11 = -l1 * sin(theta1) - l2 * sin(theta1 + theta2);
    J12 = -l2 * sin(theta1 + theta2);
    J21 = l1 * cos(theta1) + l2 * cos(theta1 + theta2);
    J22 = l2 * cos(theta1 + theta2);
    J = [J11, J21; J12, J22];
end

% Plot results
plot(t, x(:,1), 'b', t, 0.1 + 0.3 * t / 15, 'r--');
legend('x', 'x_d');
title('X Position');