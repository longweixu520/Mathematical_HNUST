%--------------------------------------------------------------------------
%  第4章  MATLAB绘图
%--------------------------------------------------------------------------
% CopyRight：xiezhh

%% examp4.1-1
x = linspace(0,2*pi,30);
y = sin(x);

%% examp4.2-1
h = line([0 1],[0 1]) 
get(h)

%% examp4.2-2
subplot(1, 2, 1); 
h1 = line([0 1],[0 1]) ;
text(0, 0.5, '未改变线宽') ;
subplot(1, 2, 2);
h2 = line([0 1],[0 1]) ;
set(h2, 'LineWidth', 3)  % 或者 h2.LineWidth = 3;
text(0, 0.5, '已改变线宽') ;

%% examp4.3-1
x = 1:9;
y = [0 2.5 3 2.5 1 2.5 3 2.5 0];
subplot(1,2,1)
plot(x,y)
subplot(1,2,2)
plot(x,y,'*')

%% examp4.3-2
x = 0 : 0.25 : 2*pi;
y = sin(x);
subplot(1,2,1)
plot(x,y,'--o');
xlabel('X');
ylabel('Y');

subplot(1,2,2)
plot(x, y, '-ro',...
              'LineWidth',2,...
              'MarkerEdgeColor','k',...
              'MarkerFaceColor',[0.49,  1,  0.63],...
              'MarkerSize',8)
xlabel('X');
ylabel('Y'); 

%% examp4.3-3
x = logspace(-1,2);
y = exp(x);
loglog(x, y, '-s')
grid on
xlabel('X');  ylabel('Y');

%% examp4.3-4
x = 0 : 0.1 : 10;
y = 10.^x;
semilogy(x,y)
xlabel('X');   ylabel('Y');

%% examp4.3-5
t = 0 : 0.01 : 2*pi;
r = sin(2*t).*cos(2*t);
polarplot(t, r, '--r')

%% examp4.3-6
theta = linspace(0,1,500);
x = exp(theta).*sin(100*theta);
y = exp(theta).*cos(100*theta);
sz = linspace(1,100,500);
scatter(x,y,sz,theta);
xlabel('X');  ylabel('Y');

%% examp4.3-7
x = 0:0.01:20;    
y1 = 200*exp(-0.05*x).*sin(x);  
y2 = 0.8*exp(-0.5*x).*sin(10*x);  
yyaxis left
plot(x,y1,'--');  
xlabel('X');
ylabel('Left  Y');
yyaxis right
plot(x,y2);
ylabel('Right  Y');   
legend('Left Y','Right Y')

%% examp4.3-8
T = readtable('中国石化历史股票价格.xlsx','PreserveVariableNames',1)
T = table2timetable(T);
stackedplot(T)

%% examp4.3-9
t = linspace(0, 10*pi, 300);    
x = 20*sin(t);
y = 20*cos(t);
z = t;
plot3(x, y, z, 'r', 'linewidth', 2);    
grid on
xlabel('X');
ylabel('Y');
zlabel('Z'); 

%% examp4.3-10
[x,y] = meshgrid(1:4, 2:5)
plot(x, y, 'r',x', y', 'r', x, y, 'k.','markersize',18);
axis([0, 5, 1, 6]);
xlabel('X');  ylabel('Y');

%% examp4.3-11
[t,x,y] = trigrid([0,10],10);
triplot(t,x,y);
xlabel('X');  ylabel('Y');

%% examp4.3-12
t = linspace(-pi,pi,20);
[X, Y] = meshgrid(t);
Z = cos(X).*sin(Y);

subplot(1, 2, 1);
mesh(X, Y, Z); 
title('mesh');

subplot(1, 2, 2);
surf(X, Y, Z);
alpha(0.5);
title('surf'); 

%% examp4.3-13
[t,x,y] = trigrid([0,4*pi]);
z = sin(x+sin(y))-x/10;

subplot(1, 2, 1);
trimesh(t,x,y,z);
xlabel('X');  ylabel('Y');  zlabel('Z');
title('trimesh');
view(35,55);

subplot(1, 2, 2);
trisurf(t,x,y,z);
xlabel('X');  ylabel('Y');  zlabel('Z');
title('trisurf');
view(35,55);

%% examp4.3-14
fid = fopen('RingProduct.txt','r');
data = [];
while ~feof(fid)
    str = fgetl(fid);
    if contains(str,'vertex')
        data = [data; sscanf(str, '%*s %f %f %f')'];
    end
end
fclose(fid);

x = data(:,1);
y = data(:,2);
z = data(:,3);
n = numel(x);
t = reshape(1:n,[3,n/3])';
trisurf(t,x,y,z);
xlabel('X');  ylabel('Y');  zlabel('Z');
axis equal

%% examp4.3-15
[X,Y] = meshgrid(-2:0.2:2);
Z = X.*exp(-X.^2 - Y.^2);
[DX,DY] = gradient(Z,0.2,0.2);

subplot(2,2,1)
contour(X,Y,Z,'ShowText','on');
hold on ;
quiver(X,Y,DX,DY);
title('contour')

subplot(2,2,2)
contourf(X,Y,Z,'ShowText','on');
title('contourf')

subplot(2,2,3)
contour3(X,Y,Z,'ShowText','on');
title('contour3')

subplot(2,2,4)
surfnorm(X,Y,Z);
title('surfnorm')

%% examp4.3-16
[X,Y,Z] = meshgrid(linspace(-pi,pi,30));
V = cos(X)+cos(Y)+cos(Z);
subplot(1,2,1)
slice(X,Y,Z,V,[-1,1],0,0); 
shading interp
alpha(0.5);
xlabel('X'); ylabel('Y'); zlabel('Z');
title('立体切片图')

subplot(1,2,2)
fv = isosurface(X,Y,Z,V,0);
p = patch(fv);
isonormals(X,Y,Z,V,p);
set(p,'FaceColor','r','EdgeColor','none');
view(3);
xlabel('X'); ylabel('Y'); zlabel('Z');
title('等值面图')
camlight
lighting gouraud

%% examp4.3-17
% 绘制球面，半径为10，球心 (1,1,1)
subplot(1,2,1);
[x,y,z] = sphere;
surf(10*x+1,10*y+1,10*z+1);
axis equal;
title('球面')

% 绘制y = 2+cos(z) 绕z轴旋转形成的旋转面
subplot(1,2,2);
z = linspace(0,2*pi,30);
[X,Y,Z] = cylinder(2+cos(z));
surf(X,Y,Z);
title('哑铃面')

%% examp4.3-18
T = readtable('四个班高等数学成绩.xlsx','PreserveVariableNames',1);
x = T.('期中成绩');
y = T.('期末成绩');

figure;
histogram2(x,y,[15,15])
xlabel('期中成绩'); ylabel('期末成绩'); zlabel('频数');
title('二元数据直方图');
view(52,35);

figure;
s = scatterhistogram(T,'期中成绩','期末成绩','GroupVariable','班级');
s.LegendVisible = 'on';
s.MarkerStyle = {'o','+','*','>'};
title('带直方图的散点图');

figure;
ts = T.('总成绩');
N = histcounts(ts,[0,60,70,80,90,101]);
prc = 100*N/sum(N);
prc = num2str(prc(:),'%2.2f%%');
str = {'0~59';'60~69';'70~79';'80~89';'90~100'};
str = strcat(str,'占',prc);
pie3(N,str)
title('三维饼图');

figure;
NameStr = T.('姓名');
wordcloud(NameStr);
title('云文字图');

%% examp4.4-1
t = linspace(0,2*pi,60);
x = cos(t);
y = sin(t);
plot(t,x,':','LineWidth',2);
hold on;
plot(t,y,'r-.','LineWidth',3);
plot(x,y,'k','LineWidth',2.5);
axis equal;
xlabel('X');
ylabel('Y');
legend('x = cos(t)','y = sin(t)','单位圆','Location','NorthEast');

%% examp4.4-2
x = linspace(-2, 2, 200);
y = -x.*cos(5*exp(1-x.^2));
plot(x,y, 'k', 'linewidth', 2);
h = annotation('textarrow', [0.5875, 0.6536], [0.2929, 0.4095]);
set(h, 'string','f(x) = -xcos(5e^{1-x^2})', 'fontsize', 15);
h = title('这是一条很美的曲线', 'fontsize', 18, 'fontweight', 'bold');
h.Position = [0, 1.4];
axis([-2, 2, -2, 2]);
xlabel('X');
ylabel('Y'); 

%% examp4.4-3
x = linspace(-pi,pi,60);
y = sin(x);
h = plot(x,y);
grid on;
set(h,'Color','k','LineWidth',2);

XTickLabel = {'-\pi','-\pi/2','0','\pi/2','\pi'};
set(gca,'XTick', -pi:pi/2:pi,...
           'XTickLabel',XTickLabel,...
           'TickDir','out');
xlabel('-\pi \leq \Theta \leq \pi',...
    'Position',[2.3,-0.4]);
ylabel('sin(\Theta)',...
    'Position',[-1,0.5],...
    'Rotation',90); 
text(2*pi/9,sin(2*pi/9),'\leftarrow sin(2\pi \div 9)',...
        'HorizontalAlignment','left')
axis([-3.5, 3.5, -1.1, 1.1]);
ax = gca;
ax.XAxisLocation = 'origin';
ax.YAxisLocation = 'origin';
box off

%% examp4.4-4
figure;
[X,Y,Z] = sphere;
surf(X,Y,Z); 
colormap(lines);
shading interp
hold on; 
mesh(2*X,2*Y,2*Z)
hidden off 
axis equal 
axis off

figure; 
surf(X,Y,Z,'FaceColor','r'); 
hold on; 
surf(2*X,2*Y,2*Z,'FaceAlpha',0.4);
axis equal
axis off

%% examp4.4-5
zi = 0:pi/20:2*pi;
yi = 2+sin(zi);
[x,y,z] = cylinder(yi,100);
surf(x,y,z);
xlabel('X'); ylabel('Y'); zlabel('Z');
set(gca,'color','none');
set(gca,'XColor',[0.5 0.5 0.5]);
set(gca,'YColor',[0.5 0.5 0.5]);
set(gca,'ZColor',[0.5 0.5 0.5]);
shading interp;
colormap(copper);
light('Position',[-4 -1 0]); 
lighting gouraud;
material metal; 
hold on;
plot3(-4,-1,0,'p','markersize', 18);
text(-4,-1,0,'光源','fontsize',14,'fontweight','bold');

%% examp4.5-1
fun1 = @(x)-x.*cos(5*exp(1-x.^2));
fplot(fun1,[-2,2],'r*-','MarkerEdgeColor','b');
xlabel('x'); ylabel('y = f(x)');

%% examp4.5-2
fun2 = @(x,y)5*x.^2 - 6*abs(x).*y + 5*y.^2 - 128;
fimplicit(fun2,[-8,8,-6,8],'r');
xlabel('x'); ylabel('y = f(x)');

%% examp4.5-3
fun3 = @(x,y,z)(x.^2+9/4*y.^2+z.^2-1).^3-x.^2.*z.^3-9/80*y.^2.*z.^3;
fimplicit3(fun3,[-2,2,-2,2,-2,2],'FaceColor','r','EdgeColor','none');
xlabel('x'); ylabel('y'); zlabel('z = f(x,y)');
camlight;
axis equal;

%% examp4.5-4
r = @(s,t) 2 + sin(7.*s + 5.*t);
x = @(s,t) r(s,t).*cos(s).*sin(t);
y = @(s,t) r(s,t).*sin(s).*sin(t);
z = @(s,t) r(s,t).*cos(t);
h = fsurf(x,y,z,[0, 2*pi, 0, pi]);
h.FaceAlpha = 0.7
colorbar;
xlabel('x'); ylabel('y'); zlabel('z = f(x,y)');
view(-49,76);

%% examp4.5-5
fun5 = @(x,y) x.*sin(y) - y.*cos(x);
fcontour(fun5, [-2*pi 2*pi], 'LineWidth', 2);
grid on;
xlabel('x'); ylabel('y');

%% examp4.5-6
fun5 = @(x,y) x.*sin(y) - y.*cos(x);
fsurf(fun5, [-2*pi 2*pi],'ShowContours','on');
xlabel('x'); ylabel('y'); zlabel('z = f(x,y)');

%% examp4.7-1
filename = 'Ball.gif';
t = linspace(0, 10*pi, 100);
x = [20*sin(t),zeros(1,10)];
y = [20*cos(t),20*ones(1,10)];
z = [t,linspace(10*pi,0,10)];
plot3(x, y, z, 'r', 'linewidth', 2);
hold on

% 绘制初始位置的小球，并返回其句柄值，以方便后面对其进行控制
h = plot3(0,20,0, 'b.' , 'MarkerSize' ,40);
xlabel('X'); ylabel('Y'); zlabel('Z');
axis([-25, 25, -25, 25, 0, 40]);
view(-210,30);

% 通过循环把多幅图片写入GIF文件Ball.gif
for i = 1:length(x)
    % 通过设置对象h的坐标属性来更新小球的位置
    set(h, 'xdata' ,x(i), 'ydata' ,y(i), 'zdata' ,z(i));     
    drawnow;
    pause(0.05);
    f = getframe(gcf);
    IM = frame2im(f);
    [IM,map] = rgb2ind(IM,256);
    
    if i == 1
        % 把第一幅图像写入GIF文件Ball.gif
        imwrite(IM,map,filename,'gif', 'Loopcount',inf,'DelayTime',0.1);
    else
        % 把后续各幅图像以续写模式依次写入GIF文件Ball.gif
        imwrite(IM,map,filename,'gif','WriteMode','append','DelayTime',0.1);
    end
end