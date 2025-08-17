clear all; clc; close all;
%% SMC
load('BAI_BAO_SO_3_FINAL.mat');
ref = the_r.signals.values*180/pi;
the_S = theS.signals.values*180/pi;
the_SE = theSE.signals.values*180/pi;
t_S = uS.signals.values;
t_SE = uSE.signals.values;
%% Time
tout = the_r.time;
%%
%% Joint
%% Error
e_S = ref - the_S;
e_SE = ref - the_SE;
%% Torque Signals

rms_S = rms(e_S,1)
rms_SE = rms(e_SE,1)

% mean_S = mean(e_S(1:1001,:),1)
% mean_SE = mean(e_SE(1:1001,:),1)
% 
% std_S = std(e_S(1:1001,:),1)
% std_SE = std(e_SE(1:1001,:),1)

%% Plot Theta 1...6
for i = 1:6
    plotdata(tout,[ref(:,i), the_S(:,i), the_SE(:,i)],...
        {'-';'--';'--'}, {'k';'b';'r'},'Deg',{'Ref','SMC','Proposed Control'},sprintf('Theta %d',i),[-40 50]);
end
%% Plot Error 1...6
scale1_ = [-1.5 1.5; -1.5 1;-0.8 0.3; -0.5 0.5; -60 10; -0.55 0.55];
for i = 1:6
    plotdata(tout,[e_S(:,i) e_SE(:,i)],...
        {'-';'-'}, {'b';'r'},'Deg',{'SMC','Proposed Control'},sprintf('Theta %d',i),scale1_(i,:));
end
%% Plot Torque 1...6
% scale2_ = [-0.25 0.25; -0.8 0.6; -0.8 0.4; -0.65 0.65; -0.8 0.8; -1.2 1.2];
for i = 1:6
    plotdata(tout,[t_S(:,i) t_SE(:,i)],...
        {'-';'-'}, {'b';'r'},'N.m',{'SMC','Proposed Control'},sprintf('Theta %d',i));
end 