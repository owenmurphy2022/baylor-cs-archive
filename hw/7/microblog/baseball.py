from app import app, db
from app orm import Analysis

@app.shell_context_processor
def make_shell_context():
    return{'db': db, 'Analysis': Analysis}
