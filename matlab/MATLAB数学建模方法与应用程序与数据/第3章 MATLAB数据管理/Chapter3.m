%--------------------------------------------------------------------------
%  第3章  数据的导入与导出
%--------------------------------------------------------------------------
% CopyRight：xiezhh


%% examp3.2-1
data = readmatrix('两段数据与文字.txt')
d1 = data(1:3,:)
d2 = data(6:7,1:3)

%% examp3.2-2
fid = fopen('体测成绩数据.txt');
data1 = textscan(fid,'%d %f %f %d %s','HeaderLines',1,'CollectOutput',1)
data1{2}
fclose(fid);

%% examp3.2-3
fid = fopen('教师信息数据.txt','r');
A = textscan(fid, '%*s %s %*s %d %*s %d %*s %d %*s',...
    'delimiter', ' ', 'CollectOutput',1)
A{1,1}
A{1,2}

%% examp3.2-4
fid = fopen('教师信息数据.txt','r');
k = 1;
while ~feof(fid)
    str = fgetl(fid);
    data(k,:) = sscanf(str,'Name: %*s Age: %d Height: %d Weight: %d kg')';
    k = k + 1;
end
fclose(fid);
data

%% examp3.2-5
num1 = xlsread('概率统计成绩.xls', 'A2:H4')
num2 = xlsread('概率统计成绩.xls', 1, 'A2:H4')
num3 = xlsread('概率统计成绩.xls', 'Sheet1', 'A2:H4')
[num4,text4] = xlsread('概率统计成绩.xls', 'Sheet1', 'A2:H4')

%% examp3.2-6
T = readtable('学生信息数据.txt','Delimiter',',','ReadRowNames',true)

%% examp3.2-7
T = readtable('概率统计成绩.xls','ReadRowNames',true);
T.Properties.VariableNames = {'x1','x2','x3','x4','x5','x6','x7'}

%% examp3.3-1
x = 1:3; 
y = [1 2 3;4 5 6;7 8 9]; 
S = struct('Name',{'谢中华','xzh'},'Age',{20,10});
ds = dataset('XLSFile','概率统计成绩.xls');
save('SaveDataToFile.mat'); 
save SaveDataToFile.mat;
save('SaveDataToFile1.mat','y','S');
save SaveDataToFile1.mat   y   S 

clear;
load SaveDataToFile.mat

%% examp3.3-2
x = rand(10);
[s,t] = xlswrite('10阶随机数矩阵.xls', x, 2, 'D6:M15')

%% examp3.3-3
x = {1,60101,6010101,'陈亮',63,'';2,60101,6010102,'李旭',73,'';3,60101,...
    6010103,'刘鹏飞',0,'缺考'}
xlswrite('测试数据.xls', x, 'xiezhh', 'A3:F5')