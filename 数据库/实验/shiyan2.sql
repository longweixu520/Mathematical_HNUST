use world;

CREATE VIEW cc_language AS
SELECT 
    country.Code AS CountryCode,
    city.Name AS CityName,
    countrylanguage.Language AS LanguageName
FROM country
INNER JOIN city ON country.Code = city.CountryCode
INNER JOIN countrylanguage ON country.Code = countrylanguage.CountryCode;

SELECT *
FROM cc_language;

CREATE VIEW c_indepyear AS
SELECT 
    Code AS CountryCode,
    Name AS CountryName,
    IndepYear AS IndependenceYear
FROM country
WHERE IndepYear IS NOT NULL;

USE world;
SELECT *
FROM c_indepyear;

drop view c_indepyear;

SELECT Name, GNP
FROM asia_country
WHERE GNP > 50000;

SELECT Name, GovernmentForm 
FROM asia_country 
WHERE Population > 10000000; 

UPDATE asia_country 
SET GovernmentForm = 'Republic' 
WHERE Code = 'AFG';

SELECT *
FROM asia_country;

INSERT INTO asia_country 
VALUES ('DMC', 'Demacia', 'Asia', 10000000, 50000, 'Monarchy');

use world;

CREATE VIEW republic_country AS
SELECT 
    Code AS CountryCode,
    Name AS CountryName,
    Continent,
    Region,
    Population,
    GNP,
    GovernmentForm
FROM country
WHERE GovernmentForm = 'Republic';

-- 查看视图结构
DESCRIBE republic_country;

-- 查询视图数据
SELECT * FROM republic_country LIMIT 10;

CREATE VIEW constitutional_monarchy_country AS
SELECT 
    Code AS CountryCode,
    Name AS CountryName,
    Continent,
    Region,
    Population,
    GNP,
    GovernmentForm
FROM country
WHERE GovernmentForm = 'Constitutional Monarchy'
WITH CHECK OPTION;





