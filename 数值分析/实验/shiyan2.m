%% 希尔伯特矩阵病态性分析实验
clear; clc; close all;
format long;
warning('off', 'all');  % 关闭警告，避免病态矩阵的警告干扰

fprintf('========== 希尔伯特矩阵病态性分析实验 ==========\n\n');

%% 1. 第一部分：计算条件数随维数的变化
fprintf('1. 希尔伯特矩阵条件数分析 (cond∞)\n');
fprintf('================================================\n\n');

% 定义维数范围
n_values = 2:10;  % 扩展到n=10以便观察趋势
cond_values = zeros(size(n_values));
rank_values = zeros(size(n_values));

fprintf('%-6s %-20s %-15s %-20s\n', 'n', 'cond∞(H_n)', 'log10(cond∞)', '1/cond∞');
fprintf('%s\n', repmat('-', 70, 1));

for idx = 1:length(n_values)
    n = n_values(idx);
    
    % 生成希尔伯特矩阵
    H = hilb(n);  % MATLAB内置函数，等价于 H(i,j) = 1/(i+j-1)
    
    % 计算无穷范数条件数
    cond_inf = cond(H, inf);
    cond_values(idx) = cond_inf;
    
    % 计算矩阵的秩（应为n）
    rank_values(idx) = rank(H);
    
    fprintf('%-6d %-20.6e %-15.3f %-20.6e\n', ...
        n, cond_inf, log10(cond_inf), 1/cond_inf);
end

% 可视化条件数变化
figure('Position', [100, 100, 1200, 500]);

% 子图1：条件数随n的变化（线性坐标）
subplot(1, 3, 1);
semilogy(n_values, cond_values, 'bo-', 'LineWidth', 2, 'MarkerSize', 8, 'MarkerFaceColor', 'b');
xlabel('矩阵维数 n');
ylabel('条件数 cond∞(H_n) (对数尺度)');
title('希尔伯特矩阵条件数随维数变化');
grid on;

% 添加趋势线（指数拟合）
hold on;
% 指数拟合：cond ≈ a * exp(b*n)
coeffs = polyfit(n_values, log(cond_values), 1);
fitted_cond = exp(polyval(coeffs, n_values));
plot(n_values, fitted_cond, 'r--', 'LineWidth', 1.5, 'DisplayName', sprintf('指数拟合: %.2e * exp(%.2f*n)', exp(coeffs(2)), coeffs(1)));
legend('Location', 'best');

% 子图2：条件数的对数尺度
subplot(1, 3, 2);
plot(n_values, log10(cond_values), 'ro-', 'LineWidth', 2, 'MarkerSize', 8, 'MarkerFaceColor', 'r');
xlabel('矩阵维数 n');
ylabel('log_{10}(cond∞)');
title('条件数的对数尺度');
grid on;

% 添加线性拟合
coeffs_log = polyfit(n_values, log10(cond_values), 1);
hold on;
plot(n_values, polyval(coeffs_log, n_values), 'b--', 'LineWidth', 1.5, ...
    'DisplayName', sprintf('线性拟合: y = %.3f*n + %.3f', coeffs_log(1), coeffs_log(2)));
legend('Location', 'best');

% 子图3：1/条件数（衡量可逆性）
subplot(1, 3, 3);
semilogy(n_values, 1./cond_values, 'go-', 'LineWidth', 2, 'MarkerSize', 8, 'MarkerFaceColor', 'g');
xlabel('矩阵维数 n');
ylabel('1/cond∞ (对数尺度)');
title('条件数倒数的变化');
grid on;

%% 2. 第二部分：求解线性方程组并分析精度
fprintf('\n\n2. 线性方程组求解精度分析\n');
fprintf('================================================\n\n');

% 设置更大的n范围以观察精度损失
n_solve = 2:12;
accuracy_results = zeros(length(n_solve), 7);  % 存储结果

fprintf('%-6s %-12s %-15s %-15s %-15s %-15s %-15s\n', ...
    'n', 'cond∞', '最大绝对误差', '最大相对误差', '残差范数', '损失位数', '有效数字位数');
fprintf('%s\n', repmat('-', 115, 1));

for idx = 1:length(n_solve)
    n = n_solve(idx);
    
    % 生成希尔伯特矩阵和精确解
    H = hilb(n);
    x_exact = ones(n, 1);  % 精确解：全1向量
    b = H * x_exact;       % 计算右端项
    
    % 使用MATLAB内置求解器（基于LU分解）
    x_computed = H \ b;
    
    % 计算误差和残差
    abs_error = abs(x_computed - x_exact);
    rel_error = abs_error ./ abs(x_exact);
    
    max_abs_error = max(abs_error);
    max_rel_error = max(rel_error);
    
    % 计算残差
    residual = b - H * x_computed;
    residual_norm = norm(residual, inf);
    
    % 计算条件数
    cond_inf = cond(H, inf);
    
    % 估计损失的有效位数
    digits_loss = log10(cond_inf);
    
    % 估计有效数字位数（假设双精度约16位有效数字）
    effective_digits = max(0, 16 - digits_loss);
    
    % 存储结果
    accuracy_results(idx, :) = [n, cond_inf, max_abs_error, max_rel_error, ...
                                residual_norm, digits_loss, effective_digits];
    
    fprintf('%-6d %-12.2e %-15.6e %-15.6e %-15.6e %-15.2f %-15.2f\n', ...
        n, cond_inf, max_abs_error, max_rel_error, residual_norm, digits_loss, effective_digits);
end

%% 3. 精度损失可视化分析
figure('Position', [100, 100, 1200, 400]);

% 子图1：最大相对误差与条件数的关系
subplot(1, 3, 1);
loglog(accuracy_results(:,2), accuracy_results(:,4), 'bo-', ...
    'LineWidth', 2, 'MarkerSize', 8, 'MarkerFaceColor', 'b');
hold on;
% 绘制参考线：误差 ~ 条件数 * 机器精度
eps_machine = eps;
ref_line = accuracy_results(:,2) * eps_machine;
loglog(accuracy_results(:,2), ref_line, 'r--', 'LineWidth', 1.5, ...
    'DisplayName', '理论边界: cond * ε');
xlabel('条件数 cond∞(H_n)');
ylabel('最大相对误差');
title('相对误差与条件数的关系');
grid on;
legend('Location', 'best');

% 子图2：有效数字位数损失
subplot(1, 3, 2);
plot(accuracy_results(:,1), accuracy_results(:,7), 'ro-', ...
    'LineWidth', 2, 'MarkerSize', 8, 'MarkerFaceColor', 'r');
xlabel('矩阵维数 n');
ylabel('有效数字位数');
title('解的有效数字位数随n的变化');
grid on;
hold on;
% 添加参考线：16位 - log10(cond)
theoretical_digits = 16 - log10(accuracy_results(:,2));
plot(accuracy_results(:,1), theoretical_digits, 'b--', 'LineWidth', 1.5, ...
    'DisplayName', '理论预测: 16 - log_{10}(cond)');
legend('Location', 'best');

% 确定何时失去所有有效数字
zero_digit_index = find(accuracy_results(:,7) < 1, 1);
if ~isempty(zero_digit_index)
    n_zero_digits = accuracy_results(zero_digit_index, 1);
    fprintf('\n当 n = %d 时，解的有效数字位数 < 1\n', n_zero_digits);
    
    % 在图中标记
    subplot(1, 3, 2);
    plot(n_zero_digits, accuracy_results(zero_digit_index,7), 'kx', ...
        'MarkerSize', 15, 'LineWidth', 2, 'DisplayName', '失去所有有效数字');
end

% 子图3：解的各分量误差分布（以n=8为例）
subplot(1, 3, 3);
n_example = 8;
H_example = hilb(n_example);
x_exact_example = ones(n_example, 1);
b_example = H_example * x_exact_example;
x_computed_example = H_example \ b_example;

abs_error_example = abs(x_computed_example - x_exact_example);
bar(1:n_example, abs_error_example);
xlabel('解的分量索引');
ylabel('绝对误差');
title(sprintf('n=%d时解各分量的绝对误差分布', n_example));
grid on;

%% 4. 详细分析：当解完全失去精度时
fprintf('\n\n3. 详细精度损失分析\n');
fprintf('================================================\n\n');

% 分析不同n时的解分量
n_detailed = [5, 8, 10, 12];
fprintf('不同维数下解分量的详细分析:\n');

for idx = 1:length(n_detailed)
    n = n_detailed(idx);
    
    H = hilb(n);
    x_exact = ones(n, 1);
    b = H * x_exact;
    x_computed = H \ b;
    
    % 计算每个分量的相对误差
    rel_errors = abs(x_computed - x_exact) ./ abs(x_exact);
    
    % 统计不同误差范围的分布
    excellent = sum(rel_errors < 1e-10);     % 误差 < 10^{-10}
    good = sum(rel_errors >= 1e-10 & rel_errors < 1e-5);
    poor = sum(rel_errors >= 1e-5 & rel_errors < 1e-1);
    bad = sum(rel_errors >= 1e-1);           % 误差 ≥ 10^{-1}
    
    fprintf('\nn = %d (cond∞ = %.2e):\n', n, cond(H, inf));
    fprintf('  精确解: [%s]\n', strjoin(arrayfun(@(x) sprintf('%.1f', x), x_exact, 'UniformOutput', false), ', '));
    fprintf('  数值解: [%s]\n', strjoin(arrayfun(@(x) sprintf('%.8f', x), x_computed, 'UniformOutput', false), ', '));
    fprintf('  误差分布: 优秀(%d), 良好(%d), 较差(%d), 很差(%d)\n', excellent, good, poor, bad);
    
    % 计算平均有效位数
    if all(x_exact ~= 0)
        % 估计每个分量的有效位数
        digits_components = -log10(rel_errors);
        digits_components(rel_errors == 0) = 16;  % 零误差假设全精度
        avg_digits = mean(digits_components);
        fprintf('  平均有效位数: %.2f\n', avg_digits);
    end
end

%% 5. 楚列斯基分解求解（对比高斯消去法）
fprintf('\n\n4. 楚列斯基分解求解对比\n');
fprintf('================================================\n\n');

% 楚列斯基分解只适用于对称正定矩阵，希尔伯特矩阵满足条件
n_cholesky = [3, 5, 7];
fprintf('楚列斯基分解求解希尔伯特矩阵方程组:\n');
fprintf('%-6s %-15s %-15s %-15s %-15s\n', 'n', 'cond∞', 'Cholesky误差', '直接法误差', '残差比');
fprintf('%s\n', repmat('-', 75, 1));

for idx = 1:length(n_cholesky)
    n = n_cholesky(idx);
    
    H = hilb(n);
    x_exact = ones(n, 1);
    b = H * x_exact;
    
    % 方法1：楚列斯基分解
    try
        R = chol(H);  % H = R'*R
        % 解 R'*y = b
        y = R' \ b;
        % 解 R*x = y
        x_cholesky = R \ y;
        error_cholesky = norm(x_cholesky - x_exact, inf);
    catch
        error_cholesky = Inf;  % 分解失败
    end
    
    % 方法2：MATLAB直接求解（高斯消去）
    x_direct = H \ b;
    error_direct = norm(x_direct - x_exact, inf);
    
    % 计算残差比
    if error_direct > 0
        residual_ratio = error_cholesky / error_direct;
    else
        residual_ratio = NaN;
    end
    
    fprintf('%-6d %-15.2e %-15.6e %-15.6e %-15.2f\n', ...
        n, cond(H, inf), error_cholesky, error_direct, residual_ratio);
end

%% 6. 数值稳定性改进尝试
fprintf('\n\n5. 数值稳定性改进尝试\n');
fprintf('================================================\n\n');

% 尝试高精度计算
fprintf('尝试高精度计算（使用符号计算）:\n');
n_symbolic = 8;

% 创建符号希尔伯特矩阵
H_sym = sym(hilb(n_symbolic));
x_exact_sym = sym(ones(n_symbolic, 1));
b_sym = H_sym * x_exact_sym;

% 符号计算求解
x_symbolic = H_sym \ b_sym;
% 转换为双精度进行比较
x_symbolic_double = double(x_symbolic);

% 双精度求解
H_double = hilb(n_symbolic);
x_double = H_double \ double(b_sym);

% 比较误差
error_symbolic = norm(x_symbolic_double - ones(n_symbolic, 1), inf);
error_double = norm(x_double - ones(n_symbolic, 1), inf);

fprintf('n = %d 时:\n', n_symbolic);
fprintf('  符号计算误差: %.6e\n', error_symbolic);
fprintf('  双精度计算误差: %.6e\n', error_double);
fprintf('  精度提升倍数: %.2f\n', error_double/error_symbolic);

%% 7. 条件数增长的理论分析
fprintf('\n\n6. 条件数增长的理论分析\n');
fprintf('================================================\n\n');

% 希尔伯特矩阵条件数的理论近似：cond(H_n) ~ exp(3.5n)
fprintf('希尔伯特矩阵条件数的经验公式:\n');
fprintf('理论近似: cond(H_n) ≈ exp(3.5n) / 增长极快\n\n');

% 验证理论近似
fprintf('维数  实际cond∞   理论近似exp(3.5n)   比值\n');
for n = [3, 5, 7, 9]
    actual_cond = cond(hilb(n), inf);
    theoretical_cond = exp(3.5 * n);
    fprintf('%-6d %-12.2e %-18.2e %-10.2f\n', n, actual_cond, theoretical_cond, actual_cond/theoretical_cond);
end

%% 8. 实验结论总结
fprintf('\n\n7. 实验结论总结\n');
fprintf('================================================\n\n');

% 基于实验结果总结
fprintf('主要发现:\n');
fprintf('1. 希尔伯特矩阵的条件数随维数n呈指数增长\n');
fprintf('2. 条件数增长规律: log10(cond) ≈ %.3f * n + %.3f\n', coeffs_log(1), coeffs_log(2));
fprintf('3. 有效数字位数损失: 每增加1维，损失约%.2f位有效数字\n', coeffs_log(1));
fprintf('4. 当 n ≥ %d 时，解的有效数字位数 < 1\n', n_zero_digits);
fprintf('5. 残差很小但解误差很大，这是病态问题的典型特征\n');
fprintf('6. 楚列斯基分解在病态问题上不优于高斯消去法\n');
fprintf('7. 高精度计算可以部分缓解但不能根本解决病态问题\n');

% 给出数值建议
fprintf('\n数值计算建议:\n');
fprintf('1. 避免直接使用希尔伯特矩阵进行数值计算\n');
fprintf('2. 当必须使用时，限制 n < 8\n');
fprintf('3. 考虑使用正交多项式基或其他数值稳定方法\n');
fprintf('4. 进行误差分析和条件数估计\n');
fprintf('5. 对于高维问题，考虑正则化或预处理技术\n');

%% 9. 可视化：解的精度与条件数的直接关系
figure('Position', [100, 100, 800, 600]);

% 创建子图网格
for i = 1:4
    n = i + 4;  % 从5到8
    H = hilb(n);
    x_exact = ones(n, 1);
    b = H * x_exact;
    x_computed = H \ b;
    
    subplot(2, 2, i);
    bar(1:n, x_computed);
    hold on;
    plot(1:n, x_exact, 'ro', 'MarkerSize', 8, 'LineWidth', 2);
    xlabel('分量索引');
    ylabel('解的值');
    title(sprintf('n=%d, cond∞=%.2e', n, cond(H, inf)));
    legend('数值解', '精确解(1.0)', 'Location', 'best');
    grid on;
end

sgtitle('希尔伯特矩阵方程组解的精度的恶化过程');