function the = Inverse_Kinematic(P_EE2)
    % Declare the parameters
    L1 = 0.5;
    L2 = 0.5;
    x0 = P_EE2(1,1);
    y0 = P_EE2(2,1);
    
    % Check if the point is within reachable workspace
    dist = sqrt(x0^2 + y0^2);
    if dist > (L1 + L2) || dist < abs(L1 - L2)
        % Point is outside reachable workspace
        error('Target position [%f, %f] is outside the robot workspace.', x0, y0);
        % Alternatively, return NaN or a default pose
        % the = [NaN; NaN];
        % return;
    end
    
    % Calculate theta1
    a = 2*x0*L1; 
    b = 2*y0*L1;
    d = x0^2 + y0^2 + L1^2 - L2^2;
    
    % Ensure we don't take sqrt of negative number
    discriminant = a^2 + b^2 - d^2;
    if discriminant < 0
        % This shouldn't happen if workspace check passed
        discriminant = 0;  % Force to zero to avoid complex numbers
    end
    
    anp = atan2(b, a);
    the1 = anp + atan2(-sqrt(discriminant), d);
    
    % Calculate theta2
    the2 = atan2((y0 - L1*sin(the1))/L2, (x0 - L1*cos(the1))/L2) - the1;
    
    the = [the1; the2];
end