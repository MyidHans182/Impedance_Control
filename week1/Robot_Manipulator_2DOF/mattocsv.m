data = load('data22.mat');

% Trích xuất các trường từ struct V2_ESO
time_data = data.data_exp_2.time;
signals_data1 = data.data_exp_2.signals(1).values; % Điều chỉnh tên trường nếu cần
signals_data2 = data.data_exp_2.signals(2).values; % Điều chỉnh tên trường nếu cần
signals_data3 = data.data_exp_2.signals(3).values; % Điều chỉnh tên trường nếu cần

% Kiểm tra kích thước của từng trường
disp(size(time_data));
disp(size(signals_data));
data_table = table(time_data, signals_data1,signals_data2,signals_data3, 'VariableNames', {'Time', 'Vout','Vr','U'});
writetable(data_table, 'data.csv');
