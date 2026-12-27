-- Fictional data for an empty, disposable database only.
CREATE TABLE basics (tconst VARCHAR(12) PRIMARY KEY, primaryTitle VARCHAR(80), startYear INT, titleType VARCHAR(20));
CREATE TABLE ratings (tconst VARCHAR(12) PRIMARY KEY, averageRating DECIMAL(4,1), numVotes INT);
CREATE TABLE akas (titleId VARCHAR(12), language VARCHAR(8));
CREATE TABLE episode (tconst VARCHAR(12) PRIMARY KEY, parentTconst VARCHAR(12), seasonNumber INT);
CREATE TABLE crew (tconst VARCHAR(12) PRIMARY KEY, directors VARCHAR(50));
CREATE TABLE namebasics (nconst VARCHAR(12) PRIMARY KEY, primaryName VARCHAR(64));
CREATE TABLE principals (tconst VARCHAR(12), nconst VARCHAR(12), category VARCHAR(20));

INSERT INTO basics VALUES
('g1','Sky Maze',2024,'videoGame'),('g2','Low Sample',2024,'videoGame'),
('m','Tide',2025,'movie'),('tt0364845','Demo Series',2000,'tvSeries');
INSERT INTO ratings VALUES
('g1',8.2,10000),('g2',9.9,9999),('m',8.1,50001),('a',7,100),('b',9,300);
INSERT INTO akas VALUES ('m','en'),('m','en'),('m','fr'),('m',NULL);
INSERT INTO episode VALUES ('a','tt0364845',1),('b','tt0364845',1),('c','tt0364845',1);
INSERT INTO crew VALUES ('m','d1,d2');
INSERT INTO namebasics VALUES ('d1','Sam Example'),('d2','Lee Example'),('p1','Jo Example');
INSERT INTO principals VALUES ('m','p1','actor'),('m','d1','director');
