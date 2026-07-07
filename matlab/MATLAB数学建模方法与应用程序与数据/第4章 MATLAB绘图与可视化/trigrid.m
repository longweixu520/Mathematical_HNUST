function [t,x,y] = trigrid(xv,yv,n)
% [t,x,y] = trigrid(xv,yv) 生成矩形区域内的三角形网格
%    xv --- x坐标范围，形如[xmin,xmax] 
%    yv --- y坐标范围，形如[ymin,ymax]
%    n  --- 网格密度参数，大于等于1的数，n越大网格越密
%    x  --- 三角形网格点的x坐标
%    y  --- 三角形网格点的y坐标
%    t  --- 多行3列的矩阵，每行对应一个三角形的三个顶点索引编号
%           第i个三角形的三个顶点坐标：[x(t(i,1)),y(t(i,1))]
%                                    [x(t(i,2)),y(t(i,2))]
%                                    [x(t(i,3)),y(t(i,3))]
% Example:
%    [t,x,y] = trigrid([0,4*pi],40);

if nargin == 1
    yv = xv;
    n = 30;
elseif nargin == 2
    if numel(yv) == 1
        n = yv;
        yv = xv;
    else
        n = 30;
    end
end
if numel(xv) ~= 2 || numel(yv) ~= 2 || n < 1
    warning('请输入正确的参数！')
    x = []; y = []; t = [];
    return;
end

xmin = min(xv); xmax = max(xv);
ymin = min(yv); ymax = max(yv);
R = [3,4,xmin,xmax,xmax,xmin,ymin,ymin,ymax,ymax]';
g = decsg(R);
model = createpde;
geometryFromEdges(model,g);
Hmax = min(xmax-xmin,ymax-ymin)/n;
gMesh = generateMesh(model,'GeometricOrder','linear','Hmax',Hmax);
p = gMesh.Nodes;
x = p(1,:);
y = p(2,:);
t = gMesh.Elements';