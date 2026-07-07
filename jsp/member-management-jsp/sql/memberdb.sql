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
