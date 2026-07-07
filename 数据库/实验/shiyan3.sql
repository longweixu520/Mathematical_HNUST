use world;
-- 插入country表记录
INSERT INTO country (Code, Name, Continent, Region, Population) VALUES
('AFG','Afghanistan','Asia','Southern and Central Asia',652090.00,1919,22720000,45.9,5976.00,NULL,'Afganistan/Afqanestan','Islamic Emirate','Mohammad Omar',1,'AF');
SELECT * FROM world.country where name in('Taiwan','India','United States','Japan','Brazil','Indonesia','Pakistan','Nigeria','Bangladesh','Russia');

-- 插入city表记录
INSERT INTO city (Name, CountryCode, District, Population)
VALUES 
('Shanghai', 'CHN', 'Shanghai', 24256800),
('Mumbai', 'IND', 'Maharashtra', 12478447),
('New York', 'USA', 'New York', 8336817),
('Jakarta', 'IDN', 'Jakarta', 10562088),
('Karachi', 'PAK', 'Sindh', 14910352),
('São Paulo', 'BRA', 'São Paulo', 12325232),
('Lagos', 'NGA', 'Lagos', 13900000),
('Dhaka', 'BGD', 'Dhaka', 8906039),
('Moscow', 'RUS', 'Moscow', 12655050),
('Mexico City', 'MEX', 'Federal District', 9209944);
SELECT * FROM world.city where Name in ('shanghai','Mumbai','New York','Jakarta','Karachi','São Paulo','Lagos','Dhaka','Moscow','Mexico City');

-- 插入countrylanguage表记录
INSERT INTO countrylanguage (CountryCode, Language, IsOfficial, Percentage)
VALUES 
('CHN', 'Mandarin', 'T', 70.0),
('IND', 'Hindi', 'T', 40.0),
('USA', 'English', 'T', 82.0),
('IDN', 'Indonesian', 'T', 60.0),
('PAK', 'Urdu', 'T', 8.0),
('BRA', 'Portuguese', 'T', 97.0),
('NGA', 'English', 'T', 60.0),
('BGD', 'Bengali', 'T', 98.0),
('RUS', 'Russian', 'T', 99.0),
('MEX', 'Spanish', 'T', 92.0);
SELECT * FROM world.countrylanguage where Name in ('shanghai','Mumbai','New York','Jakarta','Karachi','São Paulo','Lagos','Dhaka','Moscow','Mexico City');

INSERT INTO city (Name, CountryCode, District, Population)
VALUES 
('Beijing','AFG','Beijing',21148000);
select * from world.city where name = 'beijing'; 

INSERT INTO countrylanguage (CountryCode, Language, IsOfficial, Percentage)
VALUES 
('CHN','Minnan','F',0.5);
select * from world.countrylanguage where Language = 'Minnan';

delete from countrylanguage
where CountryCode = 'ABW';
select * from world.countrylanguage where CountryCode = 'ABW';

update country
set LifeExpectancy = LifeExpectancy+5
where continent = 'asia';
select * from country where continent = 'asia';

USE world;
INSERT INTO newcity
SELECT *
FROM city;
SELECT * FROM newcity;

select * from world.newcity where CountryCode = 'BGD';
delete from newcity
where CountryCode = 'BGD';
select * from world.newcity where CountryCode = 'BGD';