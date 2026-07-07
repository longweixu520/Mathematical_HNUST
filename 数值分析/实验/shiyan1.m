%问题一
% f=@(x)[3*x(1)-cos(x(2)*x(3))-1/2;x(1)^2-81*(x(2)+0.1)^2+sin(x(3))+1.06;exp(-x(1)*x(2))+20*x(3)+(10*pi)/3-1];
% x0=[0;0;0];
% fprintf('初始值:x1=%.6f,x2=%.6f,x3=%.6f\n',x0(1),x0(2),x0(3));
% 
% options=optimset('Display','iter','MaxIter',10);
% [x,fval,exitflag,output]=fsolve(f,x0,options);
% 
% fprintf('迭代次数：%d\n',output.iterations);
% fprintf('求解/结果:x1=%.6f,x2=%.6f,x3=%.6f\n',x(1),x(2),x(3));


% %% 问题一：非线性方程组求解
% 
% % 定义方程组函数
% f = @(x) [
%     3*x(1) - cos(x(2)*x(3)) - 0.5;                    % 方程(1)
%     x(1)^2 - 81*(x(2) + 0.1)^2 + sin(x(3)) + 1.06;    % 方程(2)
%     exp(-x(1)*x(2)) + 20*x(3) + (10*pi)/3 - 1         % 方程(3)
% ];
% 
% % 设置初始猜测值
% fprintf('========== 三个不同初值的求解 ==========\n\n');
% 
% % 初值1: (0, 0, 0) - 题目给定
% x0_1 = [0; 0; 0];
% 
% fprintf('========= ');
% fprintf('初始值1: x1 = %.6f, x2 = %.6f, x3 = %.6f', x0_1(1), x0_1(2), x0_1(3));
% fprintf(' =========\n');
% 
% fprintf('初始函数值: f1 = %.6f, f2 = %.6f, f3 = %.6f\n', f(x0_1));
% 
% % 设置求解选项
% %    - Display='iter': 显示每次迭代信息
% %    - MaxIter=10: 最大迭代次数为10
% options = optimset('Display', 'iter', 'MaxIter', 10);
% 
% % 调用fsolve求解
% [x, fval, exitflag, output] = fsolve(f, x0_1, options);
% 
% % 输出详细结果
% fprintf('\n========== 求解结果1 ==========\n');
% fprintf('迭代次数：%d\n', output.iterations);
% fprintf('函数调用次数：%d\n', output.funcCount);
% fprintf('求解结果:\n');
% fprintf('  x1 = %.8f\n', x(1));
% fprintf('  x2 = %.8f\n', x(2));
% fprintf('  x3 = %.8f\n', x(3));
% fprintf('函数值向量:\n');
% fprintf('  f1 = %.12e\n', fval(1));
% fprintf('  f2 = %.12e\n', fval(2));
% fprintf('  f3 = %.12e\n', fval(3));
% fprintf('函数值范数: %.12e\n', norm(fval));
% 
% % 初值2: (0.5, 0, -0.5) - 靠近方程的数值特点
% x0_2 = [0.5; 0; -0.5];
% 
% fprintf('========= ');
% fprintf('初始值2: x1 = %.6f, x2 = %.6f, x3 = %.6f', x0_2(1), x0_2(2), x0_2(3));
% fprintf(' =========\n');
% 
% fprintf('初始函数值: f1 = %.6f, f2 = %.6f, f3 = %.6f\n', f(x0_2));
% 
% options = optimset('Display', 'iter', 'MaxIter', 10);
% 
% [x, fval, exitflag, output] = fsolve(f, x0_2, options);
% 
% fprintf('\n========== 求解结果2 ==========\n');
% fprintf('迭代次数：%d\n', output.iterations);
% fprintf('函数调用次数：%d\n', output.funcCount);
% fprintf('求解结果:\n');
% fprintf('  x1 = %.8f\n', x(1));
% fprintf('  x2 = %.8f\n', x(2));
% fprintf('  x3 = %.8f\n', x(3));
% fprintf('函数值向量:\n');
% fprintf('  f1 = %.12e\n', fval(1));
% fprintf('  f2 = %.12e\n', fval(2));
% fprintf('  f3 = %.12e\n', fval(3));
% fprintf('函数值范数: %.12e\n', norm(fval));
% 
% % 初值3: (-0.5, 0.1, 0.5) - 对称位置的试探
% x0_3 = [-0.5; 0.1; 0.5];
% 
% fprintf('========= ');
% fprintf('初始值3: x1 = %.6f, x2 = %.6f, x3 = %.6f', x0_3(1), x0_3(2), x0_3(3));
% fprintf(' =========\n');
% 
% fprintf('初始函数值: f1 = %.6f, f2 = %.6f, f3 = %.6f\n', f(x0_3));
% 
% options = optimset('Display', 'iter', 'MaxIter', 10);
% 
% [x, fval, exitflag, output] = fsolve(f, x0_3, options);
% 
% fprintf('\n========== 求解结果3 ==========\n');
% fprintf('迭代次数：%d\n', output.iterations);
% fprintf('函数调用次数：%d\n', output.funcCount);
% fprintf('求解结果:\n');
% fprintf('  x1 = %.8f\n', x(1));
% fprintf('  x2 = %.8f\n', x(2));
% fprintf('  x3 = %.8f\n', x(3));
% fprintf('函数值向量:\n');
% fprintf('  f1 = %.12e\n', fval(1));
% fprintf('  f2 = %.12e\n', fval(2));
% fprintf('  f3 = %.12e\n', fval(3));
% fprintf('函数值范数: %.12e\n', norm(fval));

% %问题二
%% 1. 输入数据
% x = [0.0, 0.1, 0.2, 0.3, 0.5, 0.8, 1.0];
% y = [1.0, 0.41, 0.50, 0.61, 0.91, 2.02, 2.46];
% 
% % 2. 三次多项式拟合
% p3 = polyfit(x, y, 3);  % 三次多项式系数，p3 = [a3, a2, a1, a0]
% y3_fit = polyval(p3, x);  % 三次拟合的预测值
% 
% % 3. 四次多项式拟合
% p4 = polyfit(x, y, 4);  % 四次多项式系数，p4 = [a4, a3, a2, a1, a0]
% y4_fit = polyval(p4, x);  % 四次拟合的预测值
% 
% % 4. 指数函数拟合（f(x) = a*exp(b*x) + c）
% exp_fun = @(params, x) params(1)*exp(params(2)*x) + params(3);  % 定义指数函数
% params0 = [1, 0, 0];  % 初始猜测参数 [a, b, c]
% params_fit = lsqcurvefit(exp_fun, params0, x, y);  % 拟合指数函数参数
% y_exp_fit = exp_fun(params_fit, x);  % 指数拟合的预测值
% 
% % 5. 计算残差平方和
% residue3 = sum((y - y3_fit).^2);  % 三次多项式残差平方和
% residue4 = sum((y - y4_fit).^2);  % 四次多项式残差平方和
% residue_exp = sum((y - y_exp_fit).^2);  % 指数函数残差平方和
% 
% % 6. 输出结果
% fprintf('三次多项式：f3(x) = %.4f x^3 + %.4f x^2 + %.4f x + %.4f\n', p3(1), p3(2), p3(3), p3(4));
% fprintf('四次多项式：f4(x) = %.4f x^4 + %.4f x^3 + %.4f x^2 + %.4f x + %.4f\n', p4(1), p4(2), p4(3), p4(4), p4(5));
% fprintf('指数函数：f_exp(x) = %.4f * exp(%.4f x) + %.4f\n', params_fit(1), params_fit(2), params_fit(3));
% fprintf('三次多项式残差平方和：%.6f\n', residue3);
% fprintf('四次多项式残差平方和：%.6f\n', residue4);
% fprintf('指数函数残差平方和：%.6f\n', residue_exp);
% 
% % （可选）绘图比较拟合效果
% figure;
% plot(x, y, 'o', 'DisplayName', '原始数据');
% hold on;
% x_plot = linspace(min(x), max(x), 100);
% plot(x_plot, polyval(p3, x_plot), '-', 'DisplayName', '三次多项式');
% plot(x_plot, polyval(p4, x_plot), '--', 'DisplayName', '四次多项式');
% plot(x_plot, exp_fun(params_fit, x_plot), ':', 'DisplayName', '指数函数');
% xlabel('x');
% ylabel('y');
% legend;
% title('不同拟合函数对比');
% hold off;



%% 数据初始化与可视化
clear; clc; close all;

% 1. 输入原始数据
x = [0.0, 0.1, 0.2, 0.3, 0.5, 0.8, 1.0];
y = [1.0, 0.41, 0.50, 0.61, 0.91, 2.02, 2.46];
n = length(x);

% % 2. 绘制原始数据散点图
% figure('Position', [100, 100, 800, 400]);
% subplot(1,2,1);
% plot(x, y, 'bo', 'MarkerSize', 10, 'LineWidth', 2);
% xlabel('x'); ylabel('y'); 
% title('原始数据散点图');
% grid on;
% 
% % 3. 数据特征分析
% fprintf('========== 数据特征分析 ==========\n');
% fprintf('数据点数: n = %d\n', n);
% fprintf('x 范围: [%.1f, %.1f]\n', min(x), max(x));
% fprintf('y 范围: [%.2f, %.2f]\n', min(y), max(y));
% fprintf('y 均值: %.4f\n', mean(y));
% fprintf('y 标准差: %.4f\n', std(y));
% 
% % 4. 观察数据趋势
% subplot(1,2,2);
% plot(x, y, 'b-o', 'LineWidth', 1.5, 'MarkerSize', 8);
% xlabel('x'); ylabel('y'); 
% title('数据趋势线');
% grid on;
% 
% % 添加趋势分析
% hold on;
% % 尝试二次多项式趋势
% p_trend = polyfit(x, y, 2);
% x_plot = linspace(min(x), max(x), 100);
% y_trend = polyval(p_trend, x_plot);
% plot(x_plot, y_trend, 'r--', 'LineWidth', 1.5, 'DisplayName', '二次趋势线');
% legend('原始数据', '二次趋势线');

%% 三次多项式拟合
fprintf('\n========== 三次多项式拟合 ==========\n');

% 1.三次多项式拟合
p3 = polyfit(x, y, 3);  % p3 = [a3, a2, a1, a0]

% 2. 计算拟合值
y3_fit = polyval(p3, x);   % 三次拟合的预测值

% 3. 输出结果
fprintf('三次多项式系数:\n');
fprintf('  a3 = %.6f\n', p3(1));
fprintf('  a2 = %.6f\n', p3(2));
fprintf('  a1 = %.6f\n', p3(3));
fprintf('  a0 = %.6f\n', p3(4));
fprintf('拟合函数: f3(x) = %.4f x^3 + %.4f x^2 + %.4f x + %.4f\n', ...
    p3(1), p3(2), p3(3), p3(4));

% 4. 计算残差和拟合优度
residuals3 = y - y3_fit;
SSE3 = sum(residuals3.^2);  % 残差平方和
SST = sum((y - mean(y)).^2);  % 总平方和
R2_3 = 1 - SSE3/SST;  % 决定系数

fprintf('残差平方和 (SSE): %.6f\n', SSE3);
fprintf('决定系数 (R²): %.6f\n', R2_3);

%% 四次多项式拟合
fprintf('\n========== 四次多项式拟合 ==========\n');

% 1. 拟合四次多项式
p4 = polyfit(x, y, 4);  % p4 = [a4, a3, a2, a1, a0]

% 2. 计算拟合值
y4_fit = polyval(p4, x);

% 3. 输出结果
fprintf('四次多项式系数:\n');
fprintf('  a4 = %.6f\n', p4(1));
fprintf('  a3 = %.6f\n', p4(2));
fprintf('  a2 = %.6f\n', p4(3));
fprintf('  a1 = %.6f\n', p4(4));
fprintf('  a0 = %.6f\n', p4(5));
fprintf('拟合函数: f4(x) = %.4f x^4 + %.4f x^3 + %.4f x^2 + %.4f x + %.4f\n', ...
    p4(1), p4(2), p4(3), p4(4), p4(5));

% 4. 计算残差和拟合优度
residuals4 = y - y4_fit;
SSE4 = sum(residuals4.^2);
R2_4 = 1 - SSE4/SST;

fprintf('残差平方和 (SSE): %.6f\n', SSE4);
fprintf('决定系数 (R²): %.6f\n', R2_4);

%% 指数-线性组合函数拟合
fprintf('\n========== 指数-线性组合函数拟合 ==========\n');

% 1. 定义拟合函数形式
exp_linear_fun = @(params, x) params(1)*exp(-params(2)*x) + params(3)*x + params(4);

% 2. 设置初始参数猜测
% 根据数据特征：a≈1(初始值), b≈10(衰减快), c≈2(增长斜率), d≈0.5(截距)
params0 = [1, 10, 2, 0.5];

% 3. 非线性最小二乘拟合
options = optimset('Display', 'off', 'MaxIter', 1000, 'TolFun', 1e-10);
params_fit = lsqcurvefit(exp_linear_fun, params0, x, y, [], [], options);

% 4. 计算拟合值
y_exp_fit = exp_linear_fun(params_fit, x);

% 5. 输出结果
fprintf('拟合参数:\n');
fprintf('  a = %.6f\n', params_fit(1));
fprintf('  b = %.6f\n', params_fit(2));
fprintf('  c = %.6f\n', params_fit(3));
fprintf('  d = %.6f\n', params_fit(4));
fprintf('拟合函数: f_e(x) = %.4f * exp(-%.4f*x) + %.4f*x + %.4f\n', ...
    params_fit(1), params_fit(2), params_fit(3), params_fit(4));

% 6. 计算残差和拟合优度
residuals_exp = y - y_exp_fit;
SSE_exp = sum(residuals_exp.^2);
R2_exp = 1 - SSE_exp/SST;

fprintf('残差平方和 (SSE): %.6f\n', SSE_exp);
fprintf('决定系数 (R²): %.6f\n', R2_exp);

%% 误差分析与比较
fprintf('\n========== 误差分析与比较 ==========\n');

% 1. 计算三种拟合的残差向量
err3 = y3_fit - y;
err4 = y4_fit - y;
err_exp = y_exp_fit - y;

% 2. 计算各种范数
% 1-范数: ||err||_1 = sum(|err_i|)
norm1_3 = norm(err3, 1);
norm1_4 = norm(err4, 1);
norm1_exp = norm(err_exp, 1);

% 2-范数: ||err||_2 = sqrt(sum(err_i^2))
norm2_3 = norm(err3, 2);
norm2_4 = norm(err4, 2);
norm2_exp = norm(err_exp, 2);

% 无穷范数: ||err||_∞ = max(|err_i|)
normInf_3 = norm(err3, Inf);
normInf_4 = norm(err4, Inf);
normInf_exp = norm(err_exp, Inf);

% 3. 输出误差比较表
fprintf('%-25s %-12s %-12s %-12s\n', '拟合方法', '1-范数', '2-范数', '无穷范数');
fprintf('%s\n', repmat('-', 60, 1));
fprintf('%-25s %-12.6f %-12.6f %-12.6f\n', '三次多项式', norm1_3, norm2_3, normInf_3);
fprintf('%-25s %-12.6f %-12.6f %-12.6f\n', '四次多项式', norm1_4, norm2_4, normInf_4);
fprintf('%-25s %-12.6f %-12.6f %-12.6f\n', '指数-线性组合', norm1_exp, norm2_exp, normInf_exp);

% 4. 计算相对误差
rel_err3 = norm(err3, 2) / norm(y, 2);
rel_err4 = norm(err4, 2) / norm(y, 2);
rel_err_exp = norm(err_exp, 2) / norm(y, 2);

fprintf('\n相对误差 (2-范数):\n');
fprintf('  三次多项式: %.4f%%\n', rel_err3*100);
fprintf('  四次多项式: %.4f%%\n', rel_err4*100);
fprintf('  指数-线性组合: %.4f%%\n', rel_err_exp*100);

% 5. 各数据点处的误差分析
fprintf('\n========== 各数据点误差分析 ==========\n');
fprintf('%-8s %-12s %-15s %-15s %-15s %-15s\n', 'x', 'y', '三次拟合误差', '四次拟合误差', '指数拟合误差', '最佳拟合');
fprintf('%s\n', repmat('-', 85, 1));

for i = 1:n
    abs_err3 = abs(err3(i));
    abs_err4 = abs(err4(i));
    abs_err_exp = abs(err_exp(i));
    
    % 找出当前点最优拟合
    [min_err, best_fit] = min([abs_err3, abs_err4, abs_err_exp]);
    best_methods = {'三次', '四次', '指数'};
    
    fprintf('%-8.1f %-12.4f %-15.6f %-15.6f %-15.6f %-15s\n', ...
        x(i), y(i), err3(i), err4(i), err_exp(i), best_methods{best_fit});
end
%% 可视化展示
fprintf('\n========== 拟合曲线可视化 ==========\n');

% 1. 创建密集的x坐标用于绘制平滑曲线
x_dense = linspace(min(x), max(x), 200);

% 2. 计算各拟合曲线在密集点上的值
y3_dense = polyval(p3, x_dense);
y4_dense = polyval(p4, x_dense);
y_exp_dense = exp_linear_fun(params_fit, x_dense);

% 3. 绘制综合对比图
figure('Position', [100, 100, 1200, 900]);

% 子图1：三种拟合曲线对比
subplot(2,2,1);
plot(x, y, 'ko', 'MarkerSize', 10, 'MarkerFaceColor', 'k', 'DisplayName', '原始数据');
hold on;
plot(x_dense, y3_dense, 'b-', 'LineWidth', 2, 'DisplayName', '三次多项式');
plot(x_dense, y4_dense, 'r--', 'LineWidth', 2, 'DisplayName', '四次多项式');
plot(x_dense, y_exp_dense, 'g-.', 'LineWidth', 2, 'DisplayName', '指数-线性组合');
xlabel('x'); ylabel('y');
title('三种拟合方法对比');
legend('Location', 'best');
grid on;

% 添加数据点标注
for i = 1:n
    text(x(i), y(i), sprintf('(%.1f,%.2f)', x(i), y(i)), ...
        'VerticalAlignment', 'bottom', 'HorizontalAlignment', 'right');
end

% 子图2：残差分析
subplot(2,2,2);
bar([1:n], [abs(err3); abs(err4); abs(err_exp)]', 'grouped');
xlabel('数据点索引');
ylabel('绝对误差');
title('各数据点绝对误差对比');
legend('三次多项式', '四次多项式', '指数-线性组合', 'Location', 'best');
grid on;

% 子图3：拟合值与实际值对比
subplot(2,2,3);
plot(y, y3_fit, 'bo', 'MarkerSize', 8, 'DisplayName', '三次多项式');
hold on;
plot(y, y4_fit, 'r^', 'MarkerSize', 8, 'DisplayName', '四次多项式');
plot(y, y_exp_fit, 'gs', 'MarkerSize', 8, 'DisplayName', '指数-线性组合');
plot([min(y), max(y)], [min(y), max(y)], 'k--', 'LineWidth', 1, 'DisplayName', '理想线 y=y');
xlabel('实际值 y');
ylabel('拟合值 ŷ');
title('拟合值与实际值对比');
legend('Location', 'best');
grid on;
axis equal;
