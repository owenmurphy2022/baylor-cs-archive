import pymysql
import dbconfig as cfg

import sys
import warnings

params = []
heading = []

con = pymysql.connect(cfg.mysql['host'],cfg.mysql['user'],cfg.mysql['password'],cfg.mysql['db'])
warnings.simplefilter("ignore")

try:
	cur = con.cursor()

	sql = '''UPDATE analysis SET rc = obp * tb'''
	cur.execute(sql)
	print("rowcount",cur.rowcount)

	sql = "SELECT analysis_ID FROM analysis WHERE playerID = 'ruthba01' and yearID = 1921"
	cur.execute(sql)
	results = cur.fetchall()
	ruth=results[0][0]

	sql = "UPDATE analysis SET rc27 = 27*rc/(ab-h+coalesce(sf,0)+coalesce(sh,0)+coalesce(gidp,0)+coalesce(cs,0)) WHERE analysis_ID = '%s'"
	cur.execute(sql,ruth)

except Exception:
	con.rollback()
	print("Database exception.")
	raise
else:
	con.commit()
finally:
	con.close()
