function out = FK(the1,the2)

L1 = 0.5;
L2 = 0.4;
x = L2*cos(the1 + the2) + L1*cos(the1);
y = L2*sin(the1 + the2) + L1*sin(the1);
out = [x;y];
end