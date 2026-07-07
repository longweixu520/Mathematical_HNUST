use hotelbook;

Create trigger in_newkehu 
before insert on 客户信息表 for each row
set @ss=NEW.客户编号+1;

set @ss=0;
select @ss;

CREATE TRIGGER trigInsert
AFTER INSERT on 客房入住表 FOR EACH ROW
INSERT INTO 结算表
VALUES(New.入住单号+1, New.入住单号, null, NULL, NULL, NULL,NULL, NULL, NULL, NULL);
INSERT INTO 客房入住表 
VALUES ('4', '002', '2', '2019-09-12 07:56:22', '2019-03-02 00:00:00', '100', '20', '0', '10', '2019001', null);

Show triggers;

Drop trigger in_newkehu;

-- 创建触发器：当客户入住时自动将客房状态改为'入住'
DELIMITER //
CREATE TRIGGER update_room_status_after_checkin
AFTER INSERT ON 客房入住表 FOR EACH ROW
BEGIN
    UPDATE 客房信息表
    SET 客房状态 = '入住'
    WHERE 客房编号 = NEW.入住房号;
END //
DELIMITER ;

-- 测试示例
INSERT INTO 客房入住表 
VALUES ('3', '006', '3', NOW(), '2024-01-20 00:00:00', 150, 0, 0, 0, '2019001', null);
SELECT * FROM hotelbook.客房入住表;
SELECT * FROM hotelbook.客房信息表;

-- 创建触发器：插入客户信息前自动去除电话号码中的空格
CREATE TRIGGER format_phone_before_insert
BEFORE INSERT ON 客户信息表 FOR EACH ROW
SET NEW.联系电话 = REPLACE(NEW.联系电话, ' ', '');
Show triggers;

-- 测试示例
INSERT INTO 客户信息表
VALUES ('10', '小小', '男', '身份证', '430121454512181659', '135 5525 6465', null, null);
SELECT * FROM hotelbook.客户信息表;
