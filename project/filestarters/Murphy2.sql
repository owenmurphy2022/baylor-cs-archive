
LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/People.csv'
INTO TABLE people FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/Schools.csv'
INTO TABLE schools FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/CollegePlaying.csv'
INTO TABLE collegeplaying FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/Parks.csv'
INTO TABLE parks FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/TeamsFranchises.csv'
INTO TABLE teamsFranchises FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/Teams.csv'
INTO TABLE teams FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/TeamsHalf.csv'
INTO TABLE teamshalf FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/HomeGames.csv'
INTO TABLE homegames FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/Batting.csv'
INTO TABLE batting FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/BattingPost.csv'
INTO TABLE battingpost FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/Appearances.csv'
INTO TABLE appearances FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/Managers.csv'
INTO TABLE managers FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/ManagersHalf.csv'
INTO TABLE managershalf FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/HallOfFame.csv'
INTO TABLE halloffame FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/AllstarFull.csv'
INTO TABLE allstarfull FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/Salaries.csv'
INTO TABLE salaries FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/SeriesPost.csv'
INTO TABLE seriespost FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/Pitching.csv'
INTO TABLE pitching FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/PitchingPost.csv'
INTO TABLE pitchingpost FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/Fielding.csv'
INTO TABLE fielding FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/FieldingPost.csv'
INTO TABLE fieldingpost FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/FieldingOF.csv'
INTO TABLE fieldingof FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/FieldingOFsplit.csv'
INTO TABLE fieldingofsplit FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/AwardsPlayers.csv'
INTO TABLE awards FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/AwardsManagers.csv'
INTO TABLE awards FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/AwardsSharePlayers.csv'
INTO TABLE awardsshare FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;

LOAD DATA LOCAL INFILE '/Users/owenmurphy/Desktop/7_Jun_Spring/CSI_3335/project/b-files/core/done/AwardsShareManagers.csv'
INTO TABLE awardsshare FIELDS TERMINATED BY ',' LINES TERMINATED BY '\n'
IGNORE 1 ROWS;
