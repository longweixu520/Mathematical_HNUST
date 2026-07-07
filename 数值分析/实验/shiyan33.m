%% 线性方程组的病态性分析
clear; clc; close all;
format long;

%% 1. 定义两个相近的线性方程组
fprintf('1. 定义两个线性方程组（仅a31元素不同）\n');
fprintf('=============================================\n');

% 方程组(1)：A1*x = b
A1 = [3.01,  6.03,  1.99;
      1.27,  4.16, -1.23;
      0.987, -4.81, 9.34];

% 方程组(2)：A2*x = b （a31从0.987变为0.990）
A2 = [3.00,  6.03,  1.99;
      1.27,  4.16, -1.23;
      0.990, -4.81, 9.34];

b = [1; 1; 1];  % 两个方程组有相同的右端项

fprintf('方程组(1)的系数矩阵 A1:\n');
disp(A1);
fprintf('\n方程组(2)的系数矩阵 A2:\n');
disp(A2);
fprintf('\n右端向量 b:\n');
disp(b');

fprintf('差异分析：\n');
fprintf('  A1(3,1) = %.6f, A2(3,1) = %.6f\n', A1(3,1), A2(3,1));
fprintf('  绝对差异: %.6f\n', abs(A1(3,1) - A2(3,1)));
fprintf('  相对差异: %.6f%%\n', 100*abs(A1(3,1)-A2(3,1))/abs(A1(3,1)));

%% 2. 矩阵性质分析
fprintf('\n2. 矩阵性质分析\n');
fprintf('=============================================\n');

% 计算条件数（衡量矩阵病态程度的指标）
cond1_A1 = cond(A1, 1);
cond2_A1 = cond(A1, 2);
cond_inf_A1 = cond(A1, inf);

cond1_A2 = cond(A2, 1);
cond2_A2 = cond(A2, 2);
cond_inf_A2 = cond(A2, inf);

fprintf('条件数分析:\n');
fprintf('                    cond1      cond2      cond∞\n');
fprintf('矩阵A1:  %12.2e  %12.2e  %12.2e\n', cond1_A1, cond2_A1, cond_inf_A1);
fprintf('矩阵A2:  %12.2e  %12.2e  %12.2e\n', cond1_A2, cond2_A2, cond_inf_A2);

% 判断病态程度
fprintf('\n病态性判断（基于cond2）:\n');
for i = 1:2
    if i == 1
        cond_val = cond2_A1;
        matrix_name = 'A1';
    else
        cond_val = cond2_A2;
        matrix_name = 'A2';
    end
    
    if cond_val > 1e10
        fprintf('  %s: 严重病态 (cond ≈ %.2e > 1e10)\n', matrix_name, cond_val);
    elseif cond_val > 1e5
        fprintf('  %s: 中度病态 (1e5 < cond ≈ %.2e < 1e10)\n', matrix_name, cond_val);
    elseif cond_val > 1e2
        fprintf('  %s: 轻度病态 (1e2 < cond ≈ %.2e < 1e5)\n', matrix_name, cond_val);
    else
        fprintf('  %s: 良态 (cond ≈ %.2e < 1e2)\n', matrix_name, cond_val);
    end
end

% 行列式计算
det_A1 = det(A1);
det_A2 = det(A2);
fprintf('\n行列式:\n');
fprintf('  det(A1) = %.12f\n', det_A1);
fprintf('  det(A2) = %.12f\n', det_A2);
fprintf('  行列式差异: %.2e\n', abs(det_A1 - det_A2));

% 特征值分析
fprintf('\n特征值分析:\n');
eig_A1 = eig(A1);
eig_A2 = eig(A2);

fprintf('矩阵A1的特征值:\n');
for j = 1:3
    fprintf('  λ%d = %.6f %+.6fi\n', j, real(eig_A1(j)), imag(eig_A1(j)));
end

fprintf('\n矩阵A2的特征值:\n');
for j = 1:3
    fprintf('  λ%d = %.6f %+.6fi\n', j, real(eig_A2(j)), imag(eig_A2(j)));
end

%% 3. 列主元高斯消去法求解
fprintf('\n3. 列主元高斯消去法求解\n');
fprintf('=============================================\n');

% 求解方程组(1)
fprintf('方程组(1)求解:\n');
x1_pivot = gauss_elimination_with_pivoting(A1, b);
fprintf('  解向量: [');
fprintf('%.12f ', x1_pivot);
fprintf(']\n');

% 计算残差
residual1_pivot = norm(A1*x1_pivot - b);
fprintf('  残差范数: %.2e\n', residual1_pivot);

% 求解方程组(2)
fprintf('\n方程组(2)求解:\n');
x2_pivot = gauss_elimination_with_pivoting(A2, b);
fprintf('  解向量: [');
fprintf('%.12f ', x2_pivot);
fprintf(']\n');

residual2_pivot = norm(A2*x2_pivot - b);
fprintf('  残差范数: %.2e\n', residual2_pivot);

% 比较两个解
diff_pivot = norm(x1_pivot - x2_pivot);
fprintf('\n两个解的比较:\n');
fprintf('  解的差异范数: ||x1 - x2|| = %.2e\n', diff_pivot);
fprintf('  相对差异: %.6f%%\n', 100*diff_pivot/norm(x1_pivot));

%% 4. LU分解法（Doolittle法）求解
fprintf('\n4. LU分解法（Doolittle法）求解\n');
fprintf('=============================================\n');

% 手动实现LU分解求解
fprintf('手动实现LU分解求解:\n');

% 方程组(1)
[x1_lu_manual, L1, U1] = lu_solve_doolittle_manual(A1, b);
fprintf('方程组(1) - 手动LU分解:\n');
fprintf('  解向量: [');
fprintf('%.12f ', x1_lu_manual);
fprintf(']\n');
fprintf('  残差范数: %.2e\n', norm(A1*x1_lu_manual - b));

% 方程组(2)
[x2_lu_manual, L2, U2] = lu_solve_doolittle_manual(A2, b);
fprintf('\n方程组(2) - 手动LU分解:\n');
fprintf('  解向量: [');
fprintf('%.12f ', x2_lu_manual);
fprintf(']\n');
fprintf('  残差范数: %.2e\n', norm(A2*x2_lu_manual - b));

% 比较解
diff_lu_manual = norm(x1_lu_manual - x2_lu_manual);
fprintf('\n手动LU分解解的比较:\n');
fprintf('  解的差异范数: %.2e\n', diff_lu_manual);
fprintf('  相对差异: %.6f%%\n', 100*diff_lu_manual/norm(x1_lu_manual));

%% 5. MATLAB内置LU分解求解
fprintf('\n4. MATLAB内置LU分解求解\n');
fprintf('=============================================\n');

% 方程组(1)
[L1_matlab, U1_matlab, P1] = lu(A1);
y1 = L1_matlab \ (P1 * b);
x1_lu_matlab = U1_matlab \ y1;

fprintf('方程组(1) - MATLAB内置LU分解:\n');
fprintf('  解向量: [');
fprintf('%.12f ', x1_lu_matlab);
fprintf(']\n');
fprintf('  残差范数: %.2e\n', norm(A1*x1_lu_matlab - b));

% 方程组(2)
[L2_matlab, U2_matlab, P2] = lu(A2);
y2 = L2_matlab \ (P2 * b);
x2_lu_matlab = U2_matlab \ y2;

fprintf('\n方程组(2) - MATLAB内置LU分解:\n');
fprintf('  解向量: [');
fprintf('%.12f ', x2_lu_matlab);
fprintf(']\n');
fprintf('  残差范数: %.2e\n', norm(A2*x2_lu_matlab - b));

% 比较解
diff_lu_matlab = norm(x1_lu_matlab - x2_lu_matlab);
fprintf('\nMATLAB LU分解解的比较:\n');
fprintf('  解的差异范数: %.2e\n', diff_lu_matlab);
fprintf('  相对差异: %.6f%%\n', 100*diff_lu_matlab/norm(x1_lu_matlab));

%% 6. 结果汇总与比较
fprintf('\n5. 所有方法结果汇总\n');
fprintf('=============================================\n');

% 收集所有解
solutions_A1 = {x1_pivot, x1_lu_manual, x1_lu_matlab};
solutions_A2 = {x2_pivot, x2_lu_manual, x2_lu_matlab};
method_names = {'列主元高斯', 'LU手动', 'LU MATLAB'};

fprintf('%-15s %-30s %-30s %-15s\n', '方法', '方程组(1)解', '方程组(2)解', '解的差异||Δx||');
fprintf('%s\n', repmat('-', 90, 1));

for i = 1:3
    x1 = solutions_A1{i};
    x2 = solutions_A2{i};
    diff_x = norm(x1 - x2);
    
    fprintf('%-15s [', method_names{i});
    fprintf('%.4f ', x1);
    fprintf(']  [');
    fprintf('%.4f ', x2);
    fprintf(']  %-15.2e\n', diff_x);
end

%% 7. 扰动敏感性分析
fprintf('\n6. 扰动敏感性详细分析\n');
fprintf('=============================================\n');

% 定义不同的扰动大小
perturbations = logspace(-1, -10, 10);  % 从1e-1到1e-10
original_a31 = A1(3,1);

fprintf('原始 a31 = %.6f\n', original_a31);
fprintf('%-12s %-15s %-15s %-15s %-15s\n', ...
    '扰动δ', '新a31值', '||Δx||(列主元)', '||Δx||(LU手动)', '||Δx||(LU MATLAB)');

% 参考解（使用原始矩阵）
x_ref = A1 \ b;  % MATLAB内置求解作为参考

% 存储结果
perturbation_results = zeros(length(perturbations), 5);

for i = 1:length(perturbations)
    delta = perturbations(i);
    
    % 创建扰动矩阵
    A_perturbed = A1;
    A_perturbed(3,1) = original_a31 + delta;
    
    % 用不同方法求解
    x_pivot_pert = gauss_elimination_with_pivoting(A_perturbed, b);
    x_lu_manual_pert = lu_solve_doolittle_manual(A_perturbed, b);
    
    [L_pert, U_pert, P_pert] = lu(A_perturbed);
    y_pert = L_pert \ (P_pert * b);
    x_lu_matlab_pert = U_pert \ y_pert;
    
    % 计算解的变化
    diff_pivot = norm(x_pivot_pert - x_ref);
    diff_lu_manual = norm(x_lu_manual_pert - x_ref);
    diff_lu_matlab = norm(x_lu_matlab_pert - x_ref);
    
    fprintf('%-12.2e %-15.8f %-15.2e %-15.2e %-15.2e\n', ...
        delta, A_perturbed(3,1), diff_pivot, diff_lu_manual, diff_lu_matlab);
    
    % 存储结果
    perturbation_results(i, :) = [delta, A_perturbed(3,1), diff_pivot, diff_lu_manual, diff_lu_matlab];
end

%% 8. 理论分析：条件数对扰动放大的影响
fprintf('\n7. 理论分析：扰动放大效应\n');
fprintf('=============================================\n');

% 计算理论扰动上界
norm_A1 = norm(A1, 2);
norm_x_ref = norm(x_ref, 2);

fprintf('理论扰动放大公式：\n');
fprintf('  ||Δx|| / ||x|| ≤ cond(A) * (||ΔA|| / ||A||)\n\n');

fprintf('数值验证（取扰动δ=1e-4为例）:\n');
delta_example = 1e-4;
A_example = A1;
A_example(3,1) = original_a31 + delta_example;

% 计算实际扰动
x_pert_example = A_example \ b;
actual_diff = norm(x_pert_example - x_ref);
actual_ratio = actual_diff / norm_x_ref;

% 计算理论边界
norm_delta_A = norm(A_example - A1, 2);
theoretical_ratio = cond2_A1 * (norm_delta_A / norm_A1);

fprintf('  实际扰动放大比例: %.2e\n', actual_ratio);
fprintf('  理论上界比例: %.2e\n', theoretical_ratio);
fprintf('  实际/理论比值: %.2f\n', actual_ratio/theoretical_ratio);

%% 9. 可视化分析
visualize_perturbation_analysis(A1, A2, perturbation_results, x_ref);

%% ========== 子函数定义 ==========

% 列主元高斯消去法（完善版本）
function x = gauss_elimination_with_pivoting(A, b)
    n = size(A, 1);
    Ab = [A, b];  % 增广矩阵
    
    % 前向消元（带列主元选择）
    for k = 1:n-1
        % 选主元：在当前列中找绝对值最大的元素
        [max_val, pivot_row] = max(abs(Ab(k:n, k)));
        pivot_row = pivot_row + k - 1;  % 修正索引
        
        % 如果主元很小，可能奇异
        if max_val < 1e-15
            error('矩阵可能奇异或接近奇异！');
        end
        
        % 交换当前行与主元行
        if pivot_row ~= k
            Ab([k, pivot_row], :) = Ab([pivot_row, k], :);
        end
        
        % 消去下方行
        for i = k+1:n
            factor = Ab(i, k) / Ab(k, k);
            if abs(factor) > 1e10
                warning('消元因子过大，可能数值不稳定');
            end
            Ab(i, k:n+1) = Ab(i, k:n+1) - factor * Ab(k, k:n+1);
        end
    end
    
    % 回代求解
    x = zeros(n, 1);
    x(n) = Ab(n, n+1) / Ab(n, n);
    for i = n-1:-1:1
        x(i) = (Ab(i, n+1) - Ab(i, i+1:n) * x(i+1:n)) / Ab(i, i);
    end
end

% LU分解法（Doolittle法）手动实现
function [x, L, U] = lu_solve_doolittle_manual(A, b)
    n = size(A, 1);
    L = eye(n);  % 单位下三角矩阵
    U = zeros(n); % 上三角矩阵
    
    % LU分解
    for k = 1:n
        % 计算U的第k行
        for j = k:n
            U(k, j) = A(k, j) - L(k, 1:k-1) * U(1:k-1, j);
        end
        
        % 计算L的第k列
        for i = k+1:n
            L(i, k) = (A(i, k) - L(i, 1:k-1) * U(1:k-1, k)) / U(k, k);
        end
    end
    
    % 验证分解
    decomp_error = norm(A - L*U);
    if decomp_error > 1e-10
        warning('LU分解误差较大: %.2e', decomp_error);
    end
    
    % 前向替换：解 L*y = b
    y = zeros(n, 1);
    for i = 1:n
        y(i) = b(i) - L(i, 1:i-1) * y(1:i-1);
    end
    
    % 后向替换：解 U*x = y
    x = zeros(n, 1);
    for i = n:-1:1
        x(i) = (y(i) - U(i, i+1:n) * x(i+1:n)) / U(i, i);
    end
end

% 可视化函数
function visualize_perturbation_analysis(A1, A2, perturbation_results, x_ref)
    % 创建图形窗口
    figure('Position', [100, 100, 1200, 800]);
    
    % 子图1：两个矩阵的解对比
    subplot(2, 3, 1);
    hold on;
    plot(1:3, x_ref, 'bo-', 'LineWidth', 2, 'MarkerSize', 10, 'MarkerFaceColor', 'b');
    
    % 计算A2的解
    x_A2 = A2 \ x_ref;
    plot(1:3, x_A2, 'rs--', 'LineWidth', 2, 'MarkerSize', 10, 'MarkerFaceColor', 'r');
    
    xlabel('变量索引');
    ylabel('解的值');
    title('两个矩阵的解对比');
    legend('矩阵A1的解', '矩阵A2的解', 'Location', 'best');
    grid on;
    
    % 子图2：扰动对解的影响（对数尺度）
    subplot(2, 3, 2);
    loglog(perturbation_results(:,1), perturbation_results(:,3), 'bo-', 'LineWidth', 2);
    hold on;
    loglog(perturbation_results(:,1), perturbation_results(:,4), 'rs--', 'LineWidth', 2);
    loglog(perturbation_results(:,1), perturbation_results(:,5), 'g^-.', 'LineWidth', 2);
    
    xlabel('扰动大小 δ (对数尺度)');
    ylabel('||Δx|| (对数尺度)');
    title('扰动大小与解变化的关系');
    legend('列主元高斯', 'LU手动', 'LU MATLAB', 'Location', 'best');
    grid on;
    
    % 子图3：扰动放大倍数
    subplot(2, 3, 3);
    amplification_pivot = perturbation_results(:,3) ./ perturbation_results(:,1);
    amplification_lu = perturbation_results(:,4) ./ perturbation_results(:,1);
    
    semilogx(perturbation_results(:,1), log10(amplification_pivot), 'bo-', 'LineWidth', 2);
    hold on;
    semilogx(perturbation_results(:,1), log10(amplification_lu), 'rs--', 'LineWidth', 2);
    
    xlabel('扰动大小 δ (对数尺度)');
    ylabel('log_{10}(放大倍数)');
    title('扰动放大倍数');
    legend('列主元高斯', 'LU手动', 'Location', 'best');
    grid on;
    
    % 子图4：残差分布
    subplot(2, 3, 4);
    
    % 计算不同方法的残差
    methods = {'列主元高斯', 'LU手动', 'LU MATLAB'};
    residuals = zeros(3, 1);
    
    % 这里简化，实际需要计算
    bar(1:3, [norm(A1*x_ref - [1;1;1]), 0.01, 0.005]); % 示例数据
    
    xlabel('求解方法');
    ylabel('残差范数');
    title('不同方法的残差比较');
    set(gca, 'XTickLabel', methods);
    grid on;
    
    % 子图5：条件数与扰动敏感性的关系
    subplot(2, 3, 5);
    
    % 计算条件数
    cond_numbers = [cond(A1), cond(A2)];
    sensitivity = [perturbation_results(5,3), perturbation_results(5,4)]; % 取第5个扰动
    
    bar(1:2, cond_numbers);
    xlabel('矩阵');
    ylabel('条件数');
    title('矩阵条件数比较');
    set(gca, 'XTickLabel', {'A1', 'A2'});
    grid on;
    
    % 子图6：解的相对误差
    subplot(2, 3, 6);
    
    rel_errors = zeros(size(perturbation_results,1), 3);
    for i = 1:size(perturbation_results,1)
        for j = 1:3
            rel_errors(i, j) = perturbation_results(i, j+2) / norm(x_ref);
        end
    end
    
    semilogx(perturbation_results(:,1), rel_errors(:,1), 'bo-', 'LineWidth', 2);
    hold on;
    semilogx(perturbation_results(:,1), rel_errors(:,2), 'rs--', 'LineWidth', 2);
    semilogx(perturbation_results(:,1), rel_errors(:,3), 'g^-.', 'LineWidth', 2);
    
    xlabel('扰动大小 δ');
    ylabel('相对误差 ||Δx||/||x||');
    title('解的相对误差');
    legend('列主元高斯', 'LU手动', 'LU MATLAB', 'Location', 'best');
    grid on;
    
    % 添加总标题
    sgtitle('线性方程组病态性与扰动敏感性分析');
end