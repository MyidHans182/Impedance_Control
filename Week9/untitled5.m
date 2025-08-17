% Robot parameters
l1 = 1; % Length of link 1 (m)
l2 = 1; % Length of link 2 (m)
m1 = 1; % Mass of link 1 (kg)
m2 = 1; % Mass of link 2 (kg)
lc1 = l1/2; % Center of mass link 1
lc2 = l2/2; % Center of mass link 2
I1 = (1/12)*m1*l1^2; % Inertia of link 1
I2 = (1/12)*m2*l2^2; % Inertia of link 2
g = 9.81; % Gravity (m/s²)

% Impedance parameters
Md = diag([1, 1]); % Desired inertia
Bd = diag([10, 10]); % Desired damping
Kd = diag([100, 100]); % Desired stiffness

% Simulation parameters
t_sim = 10; % Simulation time (s)
dt = 0.001; % Time step (s)
t = 0:dt:t_sim;

% Desired circular trajectory
freq = 0.5; % Frequency (Hz)
omega = 2*pi*freq;
radius = 0.5; % Radius of circle (m)

% Initialize desired trajectory
x_d = zeros(2, length(t));
xd_d = zeros(2, length(t));
xdd_d = zeros(2, length(t));
for i = 1:length(t)
    x_d(:,i) = [radius*cos(omega*t(i)); 
                radius*sin(omega*t(i))];
    xd_d(:,i) = [-radius*omega*sin(omega*t(i)); 
                 radius*omega*cos(omega*t(i))];
    xdd_d(:,i) = [-radius*omega^2*cos(omega*t(i)); 
                  -radius*omega^2*sin(omega*t(i))];
end

% Initial joint configuration using IK
q0 = zeros(2,1);
x = radius; y = 0;
c2 = (x^2 + y^2 - l1^2 - l2^2)/(2*l1*l2);
s2 = -sqrt(1 - c2^2); % Elbow down
q2 = atan2(s2, c2);
q1 = atan2(y, x) - atan2(l2*s2, l1 + l2*c2);
q0 = [q1; q2];
qd0 = [0; 0]; % Initial velocity

% Simulation variables
q = q0;
qd = qd0;
q_history = zeros(2, length(t));
qd_history = zeros(2, length(t));
x_history = zeros(2, length(t));

% Main simulation loop
for i = 1:length(t)
    % Store states
    q_history(:,i) = q;
    qd_history(:,i) = qd;
    
    % Current desired trajectory
    x_des = x_d(:,i);
    xd_des = xd_d(:,i);
    xdd_des = xdd_d(:,i);
    
    % Forward kinematics
    x = [l1*cos(q(1)) + l2*cos(q(1)+q(2));
         l1*sin(q(1)) + l2*sin(q(1)+q(2))];
    x_history(:,i) = x;
    
    % Compute Jacobian and its derivative
    J = compute_J(q, l1, l2);
    Jd = compute_Jd(q, qd, l1, l2);
    
    % End-effector velocity
    xd = J * qd;
    
    % Impedance control law
    e = x - x_des;
    ed = xd - xd_des;
    xdd_ref = xdd_des - Md\(Bd*ed + Kd*e);
    
    % Compute joint acceleration reference
    qdd_ref = pinv(J)*(xdd_ref - Jd*qd);
    
    % Compute dynamics matrices
    M = compute_M(q, l1, l2, lc1, lc2, m1, m2, I1, I2);
    C = compute_C(q, qd, l1, l2, lc1, lc2, m2);
    G = compute_G(q, m1, m2, l1, lc1, lc2, g);
    
    % Compute torque
    tau = M*qdd_ref + C*qd + G;
    
    % Robot dynamics
    qdd = M\(tau - C*qd - G);
    
    % Euler integration
    qd = qd + qdd*dt;
    q = q + qd*dt;
    q = atan2(sin(q), cos(q)); % Wrap angles
end

% Plot results
figure;
subplot(2,1,1);
plot(t, x_history(1,:)); hold on;
plot(t, x_d(1,:), '--');
ylabel('x (m)'); legend('Actual', 'Desired');

subplot(2,1,2);
plot(t, x_history(2,:)), hold on;
plot(t, x_d(2,:), '--');
ylabel('y (m)'); xlabel('Time (s)');

figure;
plot(x_history(1,:), x_history(2,:)), hold on;
plot(x_d(1,:), x_d(2,:), '--');
xlabel('x (m)'); ylabel('y (m)');
title('Trajectory'); legend('Actual', 'Desired');

% Helper functions
function J = compute_J(q, l1, l2)
    q1 = q(1); q2 = q(2);
    J = [-l1*sin(q1)-l2*sin(q1+q2), -l2*sin(q1+q2);
          l1*cos(q1)+l2*cos(q1+q2),  l2*cos(q1+q2)];
end

function Jd = compute_Jd(q, qd, l1, l2)
    q1 = q(1); q2 = q(2);
    qd1 = qd(1); qd2 = qd(2);
    s1 = sin(q1); c1 = cos(q1);
    s12 = sin(q1+q2); c12 = cos(q1+q2);
    
    dJ11 = [-l1*c1 - l2*c12, -l2*c12];
    dJ12 = [-l2*c12, -l2*c12];
    dJ21 = [-l1*s1 - l2*s12, -l2*s12];
    dJ22 = [-l2*s12, -l2*s12];
    
    Jd = [dJ11*[qd1; qd2], dJ12*[qd1; qd2];
           dJ21*[qd1; qd2], dJ22*[qd1; qd2]];
end

function M = compute_M(q, l1, l2, lc1, lc2, m1, m2, I1, I2)
    q2 = q(2);
    M11 = m1*lc1^2 + m2*(l1^2 + lc2^2 + 2*l1*lc2*cos(q2)) + I1 + I2;
    M12 = m2*(lc2^2 + l1*lc2*cos(q2)) + I2;
    M = [M11, M12; M12, m2*lc2^2 + I2];
end

function C = compute_C(q, qd, l1, l2, lc1, lc2, m2)
    q2 = q(2); qd1 = qd(1); qd2 = qd(2);
    h = -m2*l1*lc2*sin(q2);
    C = [h*qd2, h*(qd1 + qd2);
         -h*qd1, 0];
end

function G = compute_G(q, m1, m2, l1, lc1, lc2, g)
    q1 = q(1); q2 = q(2);
    G1 = (m1*lc1 + m2*l1)*g*cos(q1) + m2*lc2*g*cos(q1+q2);
    G2 = m2*lc2*g*cos(q1+q2);
    G = [G1; G2];
end