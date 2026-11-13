/* (7) Find the teamid and yearid of all teams who had more than 60 different batters in one season. */
select teamid, yearid from batting group by teamid having count(distinct playerid) > 60;

select teamid, yearid from batting group by teamid, yearid having count(playerid) > 60;
