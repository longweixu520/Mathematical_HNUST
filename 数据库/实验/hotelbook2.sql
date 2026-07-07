/*
Navicat MySQL Data Transfer

Source Server         : localhost_3306
Source Server Version : 50520
Source Host           : localhost:3306
Source Database       : hotelbook

Target Server Type    : MYSQL
Target Server Version : 50520
File Encoding         : 65001

Date: 2019-09-12 08:02:01
*/

SET FOREIGN_KEY_CHECKS=0;

-- ----------------------------
-- Table structure for `客户信息表`
-- ----------------------------
DROP TABLE IF EXISTS `客户信息表`;
CREATE TABLE `客户信息表` (
  `客户编号` varchar(16) NOT NULL,
  `客户姓名` varchar(50) DEFAULT NULL,
  `性别` enum('男','女') DEFAULT NULL,
  `证件类型` varchar(50) DEFAULT '身份证',
  `证件号码` varchar(50) DEFAULT NULL,
  `联系电话` varchar(50) DEFAULT NULL,
  `工作单位` varchar(50) DEFAULT NULL,
  `备注` varchar(1000) DEFAULT NULL,
  PRIMARY KEY (`客户编号`),
  UNIQUE KEY `证件号码` (`证件号码`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;

-- ----------------------------
-- Records of 客户信息表
-- ----------------------------
INSERT INTO `客户信息表` VALUES ('1', '李好', '男', '身份证', '421052522514524515', null, null, null);
INSERT INTO `客户信息表` VALUES ('2', '王明', '男', '身份证', '421052522514524516', null, null, null);
INSERT INTO `客户信息表` VALUES ('3', '胡获', '男', '身份证', '421052522514524519', null, null, null);
INSERT INTO `客户信息表` VALUES ('4', '李好', '女', '身份证', '421052522514524520', '142575687', null, null);
INSERT INTO `客户信息表` VALUES ('5', '花花', '女', '身份证', '345655555588877765', '15234566543', '北京', null);
INSERT INTO `客户信息表` VALUES ('6', '琪琪', '女', '身份证', '4544444444444444222', '18900003456', '上海', null);
INSERT INTO `客户信息表` VALUES ('7', '可可', '男', '身份证', '12343333333333333', '13877773434', '北京', null);

-- ----------------------------
-- Table structure for `客房信息表`
-- ----------------------------
DROP TABLE IF EXISTS `客房信息表`;
CREATE TABLE `客房信息表` (
  `客房编号` varchar(16) NOT NULL,
  `类型编号` int(11) DEFAULT NULL,
  `额定人数` int(11) DEFAULT NULL,
  `客房状态` varchar(16) DEFAULT NULL,
  `客房描述` varchar(100) DEFAULT NULL,
  `备注` varchar(1000) DEFAULT NULL,
  PRIMARY KEY (`客房编号`),
  KEY `类型编号` (`类型编号`),
  CONSTRAINT `类型编号` FOREIGN KEY (`类型编号`) REFERENCES `客房类型表` (`类型编号`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;

-- ----------------------------
-- Records of 客房信息表
-- ----------------------------
INSERT INTO `客房信息表` VALUES ('001', '1', '2', '空', '双人间', null);
INSERT INTO `客房信息表` VALUES ('002', '2', '3', '入住', '家庭套房', null);
INSERT INTO `客房信息表` VALUES ('003', '3', '1', '入住', '豪华单间', null);
INSERT INTO `客房信息表` VALUES ('004', '4', '4', '入住', '豪华套间', null);
INSERT INTO `客房信息表` VALUES ('005', '1', '2', '入住', '双人间', null);
INSERT INTO `客房信息表` VALUES ('006', '5', '1', '空', '单人间', null);

-- ----------------------------
-- Table structure for `客房入住表`
-- ----------------------------
DROP TABLE IF EXISTS `客房入住表`;
CREATE TABLE `客房入住表` (
  `入住单号` varchar(40) NOT NULL,
  `入住房号` varchar(16) DEFAULT NULL,
  `客户编号` varchar(16) DEFAULT NULL,
  `入住时间` timestamp NULL DEFAULT NULL ON UPDATE CURRENT_TIMESTAMP,
  `退房时间` datetime DEFAULT NULL,
  `押金` double DEFAULT NULL,
  `餐费` double DEFAULT NULL,
  `话费` double DEFAULT NULL,
  `其它消费` double DEFAULT NULL,
  `操作员` varchar(50) DEFAULT NULL,
  `备注` varchar(1000) DEFAULT NULL,
  PRIMARY KEY (`入住单号`),
  KEY `入住房号` (`入住房号`),
  KEY `客户编号` (`客户编号`),
  CONSTRAINT `@5ba2@623f@5165@4f4f@8868_ibfk_1` FOREIGN KEY (`客户编号`) REFERENCES `客户信息表` (`客户编号`),
  CONSTRAINT `入住房号` FOREIGN KEY (`入住房号`) REFERENCES `客房信息表` (`客房编号`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;

-- ----------------------------
-- Records of 客房入住表
-- ----------------------------
INSERT INTO `客房入住表` VALUES ('1', '001', '1', '2019-09-12 07:56:22', '2019-03-02 00:00:00', '100', '20', '0', '10', '2019001', null);
INSERT INTO `客房入住表` VALUES ('2', '002', '2', '2019-09-12 07:56:28', '2019-04-28 00:00:00', '200', '50', '0', '0', '2019002', null);

-- ----------------------------
-- Table structure for `客房类型表`
-- ----------------------------
DROP TABLE IF EXISTS `客房类型表`;
CREATE TABLE `客房类型表` (
  `类型编号` int(11) NOT NULL,
  `类型名称` varchar(50) DEFAULT NULL,
  `标准价格` double DEFAULT NULL,
  `应交押金` double DEFAULT NULL,
  `备注` varchar(1000) DEFAULT NULL,
  PRIMARY KEY (`类型编号`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;

-- ----------------------------
-- Records of 客房类型表
-- ----------------------------
INSERT INTO `客房类型表` VALUES ('1', '双人间', '150', '100', null);
INSERT INTO `客房类型表` VALUES ('2', '家庭套房', '300', '200', null);
INSERT INTO `客房类型表` VALUES ('3', '豪华单间', '200', '150', null);
INSERT INTO `客房类型表` VALUES ('4', '豪华套间', '480', '300', null);
INSERT INTO `客房类型表` VALUES ('5', '单人间', '150', '100', null);
INSERT INTO `客房类型表` VALUES ('6', '总统套房', '1000', '1000', null);

-- ----------------------------
-- Table structure for `客房预订表`
-- ----------------------------
DROP TABLE IF EXISTS `客房预订表`;
CREATE TABLE `客房预订表` (
  `预定单号` varchar(40) NOT NULL,
  `预定房号` varchar(16) DEFAULT NULL,
  `客户编号` varchar(16) DEFAULT NULL,
  `入住天数` int(11) DEFAULT NULL,
  `押金` double DEFAULT NULL,
  `预计入住时间` datetime DEFAULT NULL,
  `预定时间` timestamp NULL DEFAULT NULL ON UPDATE CURRENT_TIMESTAMP,
  `操作员` varchar(50) DEFAULT NULL,
  `备注` varchar(1000) DEFAULT NULL,
  PRIMARY KEY (`预定单号`),
  KEY `预订房号` (`预定房号`),
  KEY `客户编号` (`客户编号`),
  CONSTRAINT `预订房号` FOREIGN KEY (`预定房号`) REFERENCES `客房信息表` (`客房编号`),
  CONSTRAINT `客户编号` FOREIGN KEY (`客户编号`) REFERENCES `客户信息表` (`客户编号`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;

-- ----------------------------
-- Records of 客房预订表
-- ----------------------------

-- ----------------------------
-- Table structure for `用户表`
-- ----------------------------
DROP TABLE IF EXISTS `用户表`;
CREATE TABLE `用户表` (
  `用户帐号` varchar(16) NOT NULL,
  `用户姓名` varchar(50) DEFAULT NULL,
  `密码` varchar(20) DEFAULT NULL,
  `权限` varchar(50) DEFAULT NULL,
  PRIMARY KEY (`用户帐号`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;

-- ----------------------------
-- Records of 用户表
-- ----------------------------
INSERT INTO `用户表` VALUES ('2019001', '何子涵', '123', '查询');
INSERT INTO `用户表` VALUES ('2019002', '张美玉', '12345', '查询');
INSERT INTO `用户表` VALUES ('2019003', '吴泽', '123456', '修改');
INSERT INTO `用户表` VALUES ('2019004', '楚云飞', '12', '修改');
INSERT INTO `用户表` VALUES ('2019005', '张玉', '123', '修改');
INSERT INTO `用户表` VALUES ('2019006', '张华', '1', '查询');

-- ----------------------------
-- Table structure for `结算表`
-- ----------------------------
DROP TABLE IF EXISTS `结算表`;
CREATE TABLE `结算表` (
  `结算单号` varchar(40) NOT NULL,
  `入住单号` varchar(40) DEFAULT NULL,
  `实住天数` int(11) DEFAULT NULL,
  `押金` double DEFAULT NULL,
  `折扣` double(10,1) DEFAULT NULL,
  `应收金额` double DEFAULT NULL,
  `实收金额` double DEFAULT NULL,
  `结算时间` timestamp NULL DEFAULT NULL ON UPDATE CURRENT_TIMESTAMP,
  `操作员` varchar(50) DEFAULT NULL,
  `备注` varchar(1000) DEFAULT NULL,
  PRIMARY KEY (`结算单号`),
  KEY `入住单号` (`入住单号`),
  CONSTRAINT `入住单号` FOREIGN KEY (`入住单号`) REFERENCES `客房入住表` (`入住单号`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;

-- ----------------------------
-- Records of 结算表
-- ----------------------------
INSERT INTO `结算表` VALUES ('1', '1', '2', '100', '20.0', '300', '280', '2019-03-22 00:00:00', '2019001', null);
INSERT INTO `结算表` VALUES ('2', '2', '3', '200', '50.0', '450', '400', '2019-04-28 00:00:00', '2019002', null);
