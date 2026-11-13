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

	sql = '''UPDATE analysis SET rc = obp * tb WHERE playerID = %s'''
	params = ['ruthba01']
	cur.execute(sql,params)
	print("rowcount",cur.rowcount)

except Exception:
	con.rollback()
	print("Database exception.")
	raise
else:
	con.commit()
finally:
	con.close()
