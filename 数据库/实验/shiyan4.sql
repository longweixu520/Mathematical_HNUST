USE world;
INSERT INTO  newlanguage
VALUES ('CHN','Kejia','F',0.3);
SELECT * FROM world.newlanguage;

INSERT INTO  newlanguage
VALUES ('CHN','Hunan','F',0.5),
 ('CHN','Henan','F',0.4),
('CHN','Beijing','T',0.8);

USE world;
INSERT INTO newlanguage
SELECT *
FROM countrylanguage;

USE world;
UPDATE  newlanguage
SET Percentage = 0.4
WHERE Language = 'Kejia';

select * from world.newlanguage where Language = 'Kejia';

USE world;
UPDATE  newlanguage
SET Percentage = Percentage - 0.1;

USE world;
DELETE FROM newlanguage
WHERE CountryCode='AUS'
AND Language='English';

select * from world.newlanguage where CountryCode = 'AUS';


USE world;
TRUNCATE TABLE newlanguage;
SELECT * FROM world.newlanguage;
