# 湖南科技大学《JSP程序设计》考试答题册（完成版）

学院：数学与统计学院  
专业：23级信息与计算科学  
班级：三班  
姓名：罗风  
学号：2307020430  
课程：JSP程序设计  
考试方式：小论文（WEB系统开发）

## 一、语言和环境
- 语言：Java
- 实现技术：JSP、Servlet、JavaBean、EL、JSTL、Ajax、JDBC
- 环境要求：IntelliJ IDEA、Tomcat 9.0.116、MySQL 8.x、JDK 8

## 二、系统功能说明
系统名称：会员管理系统（Member Management System）

用户角色：
- 非会员：仅可访问注册页面，注册后才能登录系统。
- 普通会员：登录后可查看和修改个人基本信息。
- 管理员：管理员也是会员，登录后台后可进行会员信息的增删改查，并支持多条件查询。

### （1）会员注册功能
- 页面：register.jsp
- 功能：填写用户名、密码、邮箱、电话进行注册。
- Ajax 校验：输入用户名后，异步调用 /api/check-username 检查唯一性。
- 当用户名已存在时提示：该会员已存在，请重新注册。

### （2）会员登录功能
- 页面：login.jsp
- 功能：输入用户名和密码，并选择登录身份（普通会员/管理员）。
- 登录验证：账号密码错误提示；身份与账号类型不匹配时提示。
- 管理员账号说明已在登录页展示。

### （3）会员信息修改功能
- 页面：member/profile.jsp
- 普通会员可查看并修改本人信息（用户名、密码、邮箱、电话）。

### （4）管理员查询所有会员功能
- 页面：admin/list.jsp
- 功能：管理员可查看全部会员信息（包括管理员自身）。

### （5）统一版权信息
- 所有页面底部均已添加版权信息：班级 + 学号 + 姓名。

## 三、数据库设计与SQL语句
数据库名称：MemberDB  
数据表：members

### 1. members表结构
- id：int(10)，主键，自增，会员号
- username：varchar(30)，非空，唯一，会员名
- password：varchar(10)，非空，密码
- email：varchar(30)，非空，邮箱
- telephone：varchar(11)，非空，电话

### 2. 建库、建表、插入数据SQL
```sql
DROP DATABASE IF EXISTS MemberDB;
CREATE DATABASE MemberDB DEFAULT CHARACTER SET utf8mb4;
USE MemberDB;

DROP TABLE IF EXISTS members;
CREATE TABLE members (
    id INT(10) PRIMARY KEY AUTO_INCREMENT,
    username VARCHAR(30) NOT NULL UNIQUE,
    password VARCHAR(10) NOT NULL,
    email VARCHAR(30) NOT NULL,
    telephone VARCHAR(11) NOT NULL
);

INSERT INTO members(username, password, email, telephone) VALUES
('admin', '123456', 'admin@hnust.edu.cn', '13800000000'),
('zhangsan', '123456', 'zhangsan@qq.com', '13911112222'),
('lisi', '123456', 'lisi@qq.com', '13733334444');
```

## 四、项目工程结构与代码说明
项目名称：member-management-jsp

### 1. 分层结构
- model：实体层（Member.java）
- dao + dao.impl：数据访问接口及实现（JDBC）
- service + service.impl：业务层接口及实现
- web：控制层 Servlet
- WEB-INF/views：JSP 视图层
- assets/style.css：统一蓝白主题样式
- sql/memberdb.sql：数据库脚本

### 2. 关键代码文件
- 数据库连接：DBUtil.java
- 实体类：Member.java
- DAO接口及实现：MemberDao.java、MemberDaoImpl.java
- 业务接口及实现：MemberService.java、MemberServiceImpl.java
- 控制层：AuthServlet.java、RegisterCheckServlet.java、MemberServlet.java、AdminMemberServlet.java、LogoutServlet.java
- 页面层：login.jsp、register.jsp、member/profile.jsp、admin/list.jsp、admin/add.jsp、admin/edit.jsp

## 五、功能实现结果（按评分点）
1. 注册功能：已实现（Ajax用户名唯一性校验）
2. 登录功能：已实现（角色选择登录）
3. 查询功能：已实现（查全部、按会员号、按会员名和密码）
4. 删除功能：已实现
5. 添加功能：已实现
6. 修改功能：已实现（普通会员改本人、管理员改任意会员）
7. 代码规范性：已满足（命名清晰、分层明确、PreparedStatement防注入）

## 六、运行与测试说明
1. 在MySQL执行 sql/memberdb.sql 初始化数据库。
2. 修改 DBUtil.java 中数据库账号和密码。
3. IDEA配置Tomcat并部署 member-management-jsp:war exploded。
4. 访问：http://localhost:8080/member-management-jsp/auth

测试账号：
- 管理员：admin / 123456
- 普通会员：zhangsan / 123456

## 七、总结
本项目使用 JSP + Servlet + JDBC 技术，按照 MVC+三层架构完成会员管理系统开发，功能完整，满足课程设计要求。
