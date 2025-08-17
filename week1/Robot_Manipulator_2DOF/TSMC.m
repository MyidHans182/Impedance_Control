% Terminal Sliding Mode Control for a 2-DOF Robotic Manipulator

% System parameters
Lambda = diag([5, 5]);  % TSMC parameter (diagonal matrix Λ)
p = 2;                  % Power p in sliding surface
q_power = 1.5;          % Power q in sliding surface

% Manipulator parameters (example values)
M = @(q) [2 + 0.5*cos(q(2)), 0.5 + 0.5*cos(q(2));
          0.5 + 0.5*cos(q(2)), 1];  % Inertia matrix
C = @(q, q_dot) [-0.5*sin(q(2))*q_dot(2), -0.5*sin(q(2))*(q_dot(1) + q_dot(2));
                  0.5*sin(q(2))*q_dot(1), 0];            % Coriolis matrix
G = @(q) [9.81*(1*cos(q(1)) + 0.5*cos(q(1) + q(2)));
          9.81*0.5*cos(q(1) + q(2))];                   % Gravity vector

% Desired trajectory
q_d = [pi/4; pi/6];       % Desired position
q_dot_d = [0; 0];         % Desired velocity
q_2dot_d = [0; 0];        % Desired acceleration

% Initial conditions
q = [0; 0];               % Initial joint positions
q_dot = [0; 0];           % Initial joint velocities

% Control gains
lambda = 10;              % Control gain for error derivative term
K = diag([20, 20]);       % Control gain for sliding mode

% Simulation parameters
dt = 0.01;                % Time step
time = 0:dt:5;            % Time vector

% Storage for simulation results
q_array = zeros(2, length(time));       % Joint positions
q_dot_array = zeros(2, length(time));   % Joint velocities

% Control loop
for k = 1:length(time)
    % Error and error derivative
    err = q - q_d;               % Position error
    err_dot = q_dot - q_dot_d;    % Velocity error
    
    % Terminal sliding surface (s = q_dot + Lambda * |e|^(q/p) * sign(e))
    e_qp = (abs(err).^(q_power/p)) .* sign(err);   % e^(q/p)
    s = q_dot + Lambda * e_qp;                    % Sliding surface
    
    % Control input (τ = desired dynamics + sliding mode)
    tau = M(q) * (q_2dot_d - Lambda * e_qp + lambda * err_dot) + ...
          C(q, q_dot) * q_dot + G(q) - K * s;
    
    % System dynamics (solve for acceleration)
    q_2dot = M(q) \ (tau - C(q, q_dot) * q_dot - G(q));  % q_2dot = M^(-1) * (τ - C*q_dot - G)
    
    % Update system states
    q_dot = q_dot + q_2dot * dt;   % Update velocity
    q = q + q_dot * dt;            % Update position
    
    % Store results
    q_array(:, k) = q;
    q_dot_array(:, k) = q_dot;
end

% Plot results
figure;

% Joint 1 position comparison
subplot(2,1,1);
plot(time, q_array(1,:), 'b', 'LineWidth', 1.5);   % Output position of joint 1
hold on;
plot(time, q_d(1) * ones(size(time)), '--r', 'LineWidth', 1.5); % Desired position of joint 1
xlabel('Time (s)');
ylabel('Joint 1 Position (rad)');
legend('Output Joint 1', 'Desired Joint 1');
title('Comparison of Desired and Output Joint Positions (Joint 1)');
grid on;

% Joint 2 position comparison
subplot(2,1,2);
plot(time, q_array(2,:), 'b', 'LineWidth', 1.5);   % Output position of joint 2
hold on;
plot(time, q_d(2) * ones(size(time)), '--r', 'LineWidth', 1.5); % Desired position of joint 2
xlabel('Time (s)');
ylabel('Joint 2 Position (rad)');
legend('Output Joint 2', 'Desired Joint 2');
title('Comparison of Desired and Output Joint Positions (Joint 2)');
grid on;
