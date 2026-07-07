function createfigure(X1, Y1)
%CREATEFIGURE(X1, Y1)
%  X1:  x 数据的向量
%  Y1:  y 数据的向量

%  由 MATLAB 于 11-Mar-2021 13:14:23 自动生成

% 创建 figure
figure1 = figure;

% 创建 axes
axes1 = axes('Parent',figure1);
hold(axes1,'on');

% 创建 plot
plot(X1,Y1,'MarkerFaceColor',[1 1 0.066666666666667],...
    'MarkerEdgeColor',[1 0 0],...
    'MarkerSize',8,...
    'Marker','o',...
    'LineWidth',2,...
    'LineStyle','--',...
    'Color',[0 0.450980392156863 0.741176470588235]);

% 创建 ylabel
ylabel({'Y = sin(x)'});

% 创建 xlabel
xlabel({'x'});

% 创建 title
title({'这是一条正弦曲线'},'FontSize',18,'FontName','隶书');

box(axes1,'on');
% 设置其余坐标区属性
set(axes1,'XGrid','on','XMinorGrid','on','YGrid','on','YMinorGrid','on');
% 创建 legend
legend(axes1,'show');

% 创建 textarrow
annotation(figure1,'textarrow',[0.564285714285714 0.512499999999999],...
    [0.545238095238098 0.478571428571432],'String',{'Y = sin(x)'});

