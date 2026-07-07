clear; clc; close all;

%% 基本参数设置
f = @(x) sqrt(x).*log(x);  % 被积函数（注意：在x=0处需要特殊处理）
exact_value = -4/9;        % 精确值

fprintf('积分精确值: %.10f\n', exact_value);
fprintf('============================================\n');

%% 第一部分：基本积分公式（梯形、辛普森、柯特斯）
fprintf('1. 基本积分公式计算结果:\n');
fprintf('--------------------------------------------\n');

% 梯形公式 (n=1)
T = (1-0)/2 * (f(0) + f(1));
fprintf('梯形公式:   %.8f, 误差: %.2e\n', T, abs(T - exact_value));

% 辛普森公式 (n=2)
% 使用极限处理x=0处的奇点
x_simp = [0, 0.5, 1];
y_simp = [0, f(0.5), f(1)];  % lim(x→0+) sqrt(x)*ln(x) = 0
S = (1-0)/6 * (y_simp(1) + 4*y_simp(2) + y_simp(3));
fprintf('辛普森公式: %.8f, 误差: %.2e\n', S, abs(S - exact_value));

% 柯特斯公式 (n=4)
x_cotes = [0, 0.25, 0.5, 0.75, 1];
y_cotes = [0, f(0.25), f(0.5), f(0.75), f(1)];
C = (1-0)/90 * (7*y_cotes(1) + 32*y_cotes(2) + 12*y_cotes(3) + 32*y_cotes(4) + 7*y_cotes(5));
fprintf('柯特斯公式: %.8f, 误差: %.2e\n', C, abs(C - exact_value));

fprintf('\n');

%% 第二部分：复化求积公式（不同步长h）
fprintf('2. 复化求积公式计算结果:\n');
fprintf('============================================\n');

% 定义不同的步长
h_values = [1/4, 1/8, 1/16, 1/32, 1/64];
methods = {'复化梯形', '复化辛普森', '复化柯特斯'};

% 初始化误差矩阵
errors = zeros(length(methods), length(h_values));

for h_idx = 1:length(h_values)
    h = h_values(h_idx);
    n = 1/h;  % 子区间数
    
    fprintf('\n步长 h = %.4f, 子区间数 n = %d\n', h, n);
    fprintf('--------------------------------------------\n');
    
    % 复化梯形公式
    x = 0:h:1;
    y = zeros(size(x));
    for i = 1:length(x)
        if x(i) == 0
            y(i) = 0;  % 处理x=0处的奇点
        else
            y(i) = f(x(i));
        end
    end
    T_comp = h * (sum(y) - 0.5*(y(1) + y(end)));
    error_T = abs(T_comp - exact_value);
    errors(1, h_idx) = error_T;
    fprintf('复化梯形:   %.8f, 误差: %.2e\n', T_comp, error_T);
    
    % 复化辛普森公式 (n必须为偶数)
    if mod(n, 2) == 0
        x_simp = 0:h:1;
        y_simp = zeros(size(x_simp));
        for i = 1:length(x_simp)
            if x_simp(i) == 0
                y_simp(i) = 0;
            else
                y_simp(i) = f(x_simp(i));
            end
        end
        
        sum_odd = 0;
        sum_even = 0;
        for i = 2:length(x_simp)-1
            if mod(i, 2) == 1  % 奇数索引
                sum_odd = sum_odd + y_simp(i);
            else  % 偶数索引
                sum_even = sum_even + y_simp(i);
            end
        end
        
        S_comp = h/3 * (y_simp(1) + y_simp(end) + 4*sum_odd + 2*sum_even);
        error_S = abs(S_comp - exact_value);
        errors(2, h_idx) = error_S;
        fprintf('复化辛普森: %.8f, 误差: %.2e\n', S_comp, error_S);
    else
        fprintf('复化辛普森: n必须为偶数，跳过计算\n');
        errors(2, h_idx) = NaN;
    end
    
    % 复化柯特斯公式 (n必须为4的倍数)
    if mod(n, 4) == 0
        x_cotes = 0:h:1;
        y_cotes = zeros(size(x_cotes));
        for i = 1:length(x_cotes)
            if x_cotes(i) == 0
                y_cotes(i) = 0;
            else
                y_cotes(i) = f(x_cotes(i));
            end
        end
        
        % 柯特斯公式系数
        C_comp = 0;
        for i = 1:4:length(x_cotes)-4
            segment_x = x_cotes(i:i+4);
            segment_y = y_cotes(i:i+4);
            C_comp = C_comp + (2*h)/45 * (7*segment_y(1) + 32*segment_y(2) + 12*segment_y(3) + 32*segment_y(4) + 7*segment_y(5));
        end
        
        error_C = abs(C_comp - exact_value);
        errors(3, h_idx) = error_C;
        fprintf('复化柯特斯: %.8f, 误差: %.2e\n', C_comp, error_C);
    else
        fprintf('复化柯特斯: n必须为4的倍数，跳过计算\n');
        errors(3, h_idx) = NaN;
    end
end

% %% 第三部分：龙贝格积分法
% fprintf('\n3. 龙贝格积分法:\n');
% fprintf('============================================\n');
% 
% % 龙贝格积分实现
% a = 0; b = 1;
% max_iter = 10;
% tol = 1e-8;
% 
% R = zeros(max_iter, max_iter);
% R(1,1) = (b-a)/2 * (limit(f,0) + f(1));  % 梯形公式
% 
% for k = 2:max_iter
%     % 计算复合梯形公式
%     n = 2^(k-2);
%     h = (b-a)/n;
%     sum_val = 0;
%     for i = 1:2^(k-2)
%         x_i = a + (2*i-1)*h/2;
%         sum_val = sum_val + f(x_i);
%     end
%     R(k,1) = 0.5 * R(k-1,1) + h/2 * sum_val;
% 
%     % Richardson外推
%     for j = 2:k
%         R(k,j) = (4^(j-1)*R(k,j-1) - R(k-1,j-1)) / (4^(j-1) - 1);
%     end
% 
%     if abs(R(k,k) - R(k-1,k-1)) < tol
%         break;
%     end
% end
% 
% romberg_result = R(k,k);
% fprintf('龙贝格积分结果: %.10f\n', romberg_result);
% fprintf('误差: %.2e\n', abs(romberg_result - exact_value));
% fprintf('迭代次数: %d\n', k);
% 
% %% 第四部分：自适应辛普森积分（达到10^-4精度）
% fprintf('\n4. 自适应辛普森积分 (精度 10^-4):\n');
% fprintf('============================================\n');
% 
% adaptive_result = adaptive_simpson(f, 0, 1, 1e-4);
% fprintf('自适应辛普森结果: %.10f\n', adaptive_result);
% fprintf('误差: %.2e\n', abs(adaptive_result - exact_value));

%% 第五部分：误差分析和图形显示
fprintf('\n3. 误差分析和图形显示:\n');
fprintf('============================================\n');

% 绘制误差随步长变化图
figure;
loglog(h_values, errors(1,:), 'ro-', 'LineWidth', 2, 'MarkerSize', 8);
hold on;
loglog(h_values, errors(2,:), 'bs-', 'LineWidth', 2, 'MarkerSize', 8);
loglog(h_values, errors(3,:), 'g^-', 'LineWidth', 2, 'MarkerSize', 8);

xlabel('步长 h');
ylabel('误差');
title('不同复化求积公式的误差随步长变化');
legend('复化梯形', '复化辛普森', '复化柯特斯', 'Location', 'best');
grid on;

% 显示收敛阶
fprintf('收敛阶分析:\n');
for i = 1:length(methods)
    valid_errors = errors(i, ~isnan(errors(i,:)));
    if length(valid_errors) >= 2
        order = log(valid_errors(1:end-1)./valid_errors(2:end)) / log(2);
        fprintf('%s公式的近似收敛阶: ', methods{i});
        fprintf('%.2f ', order);
        fprintf('\n');
    end
end

%% 辅助函数：处理x=0处的极限
function y = limit(f, x0)
    if x0 == 0
        y = 0;  % lim(x→0+) sqrt(x)*ln(x) = 0
    else
        y = f(x0);
    end
end

%% 自适应辛普森积分函数
function result = adaptive_simpson(f, a, b, tol)
    % 计算整个区间的辛普森积分
    c = (a + b) / 2;
    fa = limit(f, a);
    fb = limit(f, b);
    fc = f(c);
    
    S_total = (b - a) * (fa + 4*fc + fb) / 6;
    
    % 递归计算
    result = adaptive_simpson_recursive(f, a, b, tol, S_total);
end

function result = adaptive_simpson_recursive(f, a, b, tol, S_total)
    c = (a + b) / 2;
    
    % 计算左半区间和右半区间的辛普森积分
    d = (a + c) / 2;
    e = (c + b) / 2;
    
    fa = limit(f, a);
    fb = limit(f, b);
    fc = f(c);
    fd = f(d);
    fe = f(e);
    
    S_left = (c - a) * (fa + 4*fd + fc) / 6;
    S_right = (b - c) * (fc + 4*fe + fb) / 6;
    S_sum = S_left + S_right;
    
    % 误差估计
    error_est = abs(S_sum - S_total) / 15;
    
    if error_est < tol
        result = S_sum + (S_sum - S_total) / 15;  % Richardson外推
    else
        result = adaptive_simpson_recursive(f, a, c, tol/2, S_left) + ...
                 adaptive_simpson_recursive(f, c, b, tol/2, S_right);
    end
end