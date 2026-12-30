import sys,re
from pathlib import Path
log=Path(sys.argv[1]).read_text(errors='replace')
checks=re.findall(r'TRAIL want=(\d+) got=(-?\d+)',log)
assert len(checks)==21 and all(x==y for x,y in checks), checks
assert 'TRAIL end mask=32767 load=10 food=96' in log, 'Check capacity or nutrition'
assert 'PICK 15 +1    /    Amber' in log
assert log.count('+30 SECONDS    /    DAYLIGHT')==2
print('All 18 world items targeted, both drawers opened, two daylight extensions, capacity and retry OK')
