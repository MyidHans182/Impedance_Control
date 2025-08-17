% Adaptive Neural Network Control of Two-Link Robot Manipulator in Task Space
clear all; close all; clc;

% Robot parameters (from Section VI)
l1 = 1.0; l2 = 1.0; % Link lengths (m)
g = 9.81; % Gravity (m/s^2)
P = [1.66, 0.42, 0.63, 3.75, 1.25]'; % Robot parameters (kg*m^2)
m1 = P(1); m2 = P(2); m3 = P(3); m4 = P(4); m5 = P(5);
pl = 0.5; % Payload (kg), added at t = 4s

% Desired trajectory (circle in Cartesian space)
tspan = 0:0.01:8; % Simulation time (s)
xd = @(t) [1.0 + 0.2*cos(pi*t); 1.0 + 0.2*sin(pi*t)]; % Desired position
dxd = @(t) [-0.2*pi*sin(pi*t); 0.2*pi*cos(pi*t)]; % Desired velocity
ddxd = @(t) [-0.2*pi^2*cos(pi*t); -0.2*pi^2*sin(pi*t)]; % Desired acceleration

% Controller gains
K = diag([10, 10]); % Feedback gain
Lambda = diag([5, 5]); % Error gain
Gamma = diag([0.02*ones(1,100), zeros(1,100)]); % Adaptation gain for D_x (simplified)
Q = diag([0.1*ones(1,200), zeros(1,200)]); % Adaptation gain for C_x (simplified)
N = diag([5*ones(1,100)]); % Adaptation gain for G_x (simplified)

% Neural network parameters (simplified RBF)
num_nodes_D = 100; % Nodes for D_x
num_nodes_C = 200; % Nodes for C_x
num_nodes_G = 100; % Nodes for G_x
mu = zeros(1, num_nodes_D); % Centers (simplified)
sigma2 = 10.0; % Variance

% Initial conditions
q0 = [pi/4; pi/4]; % Initial joint angles (rad)
dq0 = [0; 0]; % Initial joint velocities (rad/s)
x0 = forward_kinematics(q0, l1, l2); % Initial Cartesian position
dx0 = zeros(2,1); % Initial Cartesian velocity
state0 = [q0; dq0]; % State vector [q; dq]

% Neural network weights (initially zero)
Theta_hat = zeros(num_nodes_D, 4); % For D_x (2x2 matrix, flattened)
A_hat = zeros(num_nodes_C, 4); % For C_x (2x2 matrix, flattened)
B_hat = zeros(num_nodes_G, 2); % For G_x (2x1 vector)

% ODE simulation
[t, state] = ode45(@(t, state) robot_dynamics(t, state, xd, dxd, ddxd, ...
    l1, l2, m1, m2, m3, m4, m5, pl, K, Lambda, Theta_hat, A_hat, B_hat, ...
    mu, sigma2, Gamma, Q, N), tspan, state0);

% Post-processing
x = zeros(length(t), 2); dx = zeros(length(t), 2);
for i = 1:length(t)
    q = state(i, 1:2)';
    dq = state(i, 3:4)';
    J = jacobian(q, l1, l2);
    x(i, :) = forward_kinematics(q, l1, l2)';
    dx(i, :) = J * dq;
end

% Plot results
figure;
subplot(2,1,1); plot(t, x(:,1), 'b', t, xd(t)'(:,1), 'r--');
title('Position Tracking (x_1)'); legend('Actual', 'Desired');
subplot(2,1,2); plot(t, x(:,2), 'b', t, xd(t)'(:,2), 'r--');
title('Position Tracking (x_2)'); legend('Actual', 'Desired');

% Forward kinematics
function x = forward_kinematics(q, l1, l2)
    x = [l1*cos(q(1)) + l2*cos(q(1)+q(2));
         l1*sin(q(1)) + l2*sin(q(1)+q(2))];
end

% Jacobian matrix
function J = jacobian(q, l1, l2)
    J = [-l1*sin(q(1))-l2*sin(q(1)+q(2)), -l2*sin(q(1)+q(2));
          l1*cos(q(1))+l2*cos(q(1)+q(2)),  l2*cos(q(1)+q(2))];
end

% Robot dynamics and control
function dstate = robot_dynamics(t, state, xd, dxd, ddxd, l1, l2, ...
    m1, m2, m3, m4, m5, pl, K, Lambda, Theta_hat, A_hat, B_hat, mu, sigma2, Gamma, Q, N)
    q = state(1:2); dq = state(3:4);
    J = jacobian(q, l1, l2);
    x = forward_kinematics(q, l1, l2);
    dx = J * dq;

    % Desired signals
    x_d = xd(t); dx_d = dxd(t); ddx_d = ddxd(t);
    e = x_d - x; de = dx_d - dx;
    xr = dx_d + Lambda * e; % Reference velocity
    r = xr - dx; % Sliding variable

    % Joint space dynamics (simplified)
    D = [m1 + m2 + 2*m3*cos(q(2)), m2 + m3*cos(q(2));
         m2 + m3*cos(q(2)), m2];
    C = [-m3*dq(2)*sin(q(2)), -m3*(dq(1)+dq(2))*sin(q(2));
          m3*dq(1)*sin(q(2)), 0];
    G = [m4*g*cos(q(1)) + m3*g*cos(q(1)+q(2));
         m5*g*cos(q(1)+q(2))];
    if t >= 4 % Add payload at t = 4s
        G = G + pl * g * [cos(q(1)+q(2)); cos(q(1)+q(2))];
    end

    % Task space dynamics
    J_inv = inv(J);
    Dx = J_inv' * D * J_inv;
    Cx = J_inv' * (C - D * J_inv * diff_jacobian(q, dq, l1, l2)) * J_inv;
    Gx = J_inv' * G;

    % Neural network approximation (simplified)
    xi_q = exp(-((q(1)^2 + q(2)^2) - mu).^2 / sigma2); % Basis functions
    z = [q; dq]; zeta_z = exp(-(sum(z.^2) - mu).^2 / sigma2);
    eta_q = exp(-((q(1)^2 + q(2)^2) - mu).^2 / sigma2);
    Dx_hat = reshape(Theta_hat' * xi_q', 2, 2);
    Cx_hat = reshape(A_hat' * zeta_z', 2, 2);
    Gx_hat = B_hat' * eta_q';

    % Control law (5.4, simplified without sgn term)
    Fx = Dx_hat * ddx_d + Cx_hat * xr + Gx_hat + K * r;
    tau = J' * Fx;

    % Dynamics
    ddq = inv(D) * (tau - C * dq - G);
    dstate = [dq; ddq];
end

% Differential of Jacobian (simplified)
function dJ = diff_jacobian(q, dq, l1, l2)
    dJ = [-l1*cos(q(1))*dq(1)-l2*cos(q(1)+q(2))*(dq(1)+dq(2)), -l2*cos(q(1)+q(2))*(dq(1)+dq(2));
          -l1*sin(q(1))*dq(1)-l2*sin(q(1)+q(2))*(dq(1)+dq(2)), -l2*sin(q(1)+q(2))*(dq(1)+dq(2))];
end