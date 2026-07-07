use xsgl;
create table xs
(
  xh int not null,
  xm char(8) null,
  xb char(2) null,
  nl tinyint null,
  zy char(16) null default '数学',
  jtzz char(50) null,
  primary key(xh)          
);

create table kc
(
  xh int not null,
  kch int not null,
  kcm char(20) null unique,
  xss int null,
  xf int null,
  fs int null,
  primary key(xh,kch),
  foreign key(xh) references xs(xh) on delete cascade on update cascade
);

	
create table kc1
(
  xh int not null auto_increment,
  kch int not null,
  kcm char(20) null unique,
  xss int null,
xf int null,
fs int null,
  primary key(xh,kch),
  Constraint FK_xh foreign key (xh) references xs(xh) on delete cascade on update cascade
);

Alter table kc1 drop foreign key FK_xh;
Show create table kc1;

-- 情况1:定义表时给定完整性约束
CREATE TABLE Student (
    学号 INT PRIMARY KEY AUTO_INCREMENT,
    姓名 VARCHAR(20) NOT NULL,
    性别 ENUM('男', '女') DEFAULT '男',
    年龄 TINYINT,
    入学日期 DATE,
    班级 VARCHAR(20),
    E_mail VARCHAR(50) UNIQUE
) AUTO_INCREMENT = 1;
Show create table Student;

drop table student;

-- 情况2：使用完整性约束命名子句
CREATE TABLE Student (
    xh INT AUTO_INCREMENT,
    xm VARCHAR(20),
    xb CHAR(2) DEFAULT '男',
    nl TINYINT,
    rxrq DATE,
    bj VARCHAR(20),
    E_mail VARCHAR(50),
    
    CONSTRAINT PK_Student PRIMARY KEY (xh),
    CONSTRAINT CK_xm CHECK(xm is NOT NULL),
    CONSTRAINT CK_xb CHECK (xb IN ('男', '女')),
    CONSTRAINT UQ_E_mail UNIQUE (E_mail)
) AUTO_INCREMENT = 1;
Show create table Student;
ALTER TABLE Student ADD CONSTRAINT CK_xb CHECK (xb IN ('男', '女'));


-- 添加年龄范围约束
ALTER TABLE Student ADD CONSTRAINT CK_nl CHECK (nl BETWEEN 15 AND 35);
-- 查看约束信息
SELECT CONSTRAINT_NAME, CONSTRAINT_TYPE 
FROM INFORMATION_SCHEMA.TABLE_CONSTRAINTS 
WHERE TABLE_NAME = 'Student';

-- 删除年龄的CHECK约束
ALTER TABLE Student DROP CONSTRAINT CK_nl;
-- 查看约束信息
SELECT CONSTRAINT_NAME, CONSTRAINT_TYPE 
FROM INFORMATION_SCHEMA.TABLE_CONSTRAINTS 
WHERE TABLE_NAME = 'Student';

-- 修改性别约束，增加"未知"选项
ALTER TABLE Student DROP CONSTRAINT CK_xb;
ALTER TABLE Student ADD CONSTRAINT CK_xb CHECK (xb IN ('男', '女', '未知'));
-- 查看约束信息
SELECT CONSTRAINT_NAME, CONSTRAINT_TYPE 
FROM INFORMATION_SCHEMA.TABLE_CONSTRAINTS 
WHERE TABLE_NAME = 'Student';

-- 查看表结构
DESC Student;




-- 修改字段数据类型和位置
ALTER TABLE Student 
MODIFY xm VARCHAR(30) NOT NULL AFTER xh,
MODIFY nl SMALLINT AFTER xb,
MODIFY bj CHAR(10) AFTER nl;
SELECT * FROM xsgl.student;

-- 删除入学日期字段
ALTER TABLE Student DROP COLUMN rxrq;
SELECT * FROM xsgl.student;



-- 建立class表
CREATE TABLE class (
    编号 INT PRIMARY KEY CHECK (编号 BETWEEN 1000 AND 9999),
    名称 VARCHAR(30) UNIQUE,
    地址 VARCHAR(100) NOT NULL
);

-- 建立外键关系
ALTER TABLE Student 
ADD CONSTRAINT FK_Student_class 
FOREIGN KEY (bj) REFERENCES class(编号);
SELECT * FROM xsgl.class;