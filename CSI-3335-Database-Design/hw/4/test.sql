/* (6) Using any technique, find the name of the player and the teamid such that the player played on the team and has more career home runs than any other player who played for that team. Include the number of home runs in the output. use teamid */


select teamid, playerid, sum(HR) from batting b0 group by teamid, playerid having sum(HR) >= all (
select sum(HR) from batting b1 where b0.teamid = b1.teamid group by teamid, playerid);

