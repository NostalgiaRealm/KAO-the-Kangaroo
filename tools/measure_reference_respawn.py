#!/usr/bin/env python3
"""Record pause → map → level re-entry without memory writes; requires focused native window."""
from pathlib import Path
import argparse, json, os, struct, time
import pyautogui
from measure_reference_input import FIELDS

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--pid',type=int,required=True)
    a=ap.parse_args(); root=Path(__file__).resolve().parents[1]
    expected=str(root/'.local/reference/prefix/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe')
    cmdline=Path(f'/proc/{a.pid}/cmdline').read_bytes().split(b'\0')[0].decode()
    if cmdline!=expected:ap.error('PID is not the owned working-copy game')
    status=Path(f'/proc/{a.pid}/status').read_text()
    tracer=int(next(line.split(':',1)[1] for line in status.splitlines() if line.startswith('TracerPid:')))
    if tracer:ap.error('Game is traced; use an untraced process for timing measurements')
    pyautogui.PAUSE=0
    schedule=[(.1,'esc',True),(.2,'esc',False),(.9,'down',True),(1.,'down',False),(1.7,'enter',True),(1.8,'enter',False),(2.5,'enter',True),(2.6,'enter',False)]
    events=[]; rows=[]; start=time.perf_counter(); last=None
    fd=os.open(f'/proc/{a.pid}/mem',os.O_RDONLY)
    try:
        while time.perf_counter()-start<6:
            now=time.perf_counter()-start
            while schedule and now>=schedule[0][0]:
                _,key,pressed=schedule.pop(0)
                (pyautogui.keyDown if pressed else pyautogui.keyUp)(key)
                events.append(dict(wall_seconds=now,key=key,action='keydown' if pressed else 'keyup'))
            row={'wall_seconds':now}
            for name,addr,fmt in FIELDS:
                values=struct.unpack('<'+fmt,os.pread(fd,struct.calcsize('<'+fmt),addr))
                row[name]=list(values) if len(values)>1 else values[0]
            signature=tuple(str(row[k]) for k,_,_ in FIELDS)
            if signature!=last:
                rows.append(row);last=signature
            time.sleep(.0006)
    finally:
        os.close(fd)
        for key in ('esc','down','enter'):pyautogui.keyUp(key)
    out=root/'evidence/reference/spawn-first-ticks.json'
    out.write_text(json.dumps(dict(pid=a.pid,cmdline=cmdline,method='Read-only native memory polling; retain changed fields including intra-tick changes; original UI pause/map/level input only.',limits='Field reads are not atomic as a group. Load and input transitions are asynchronous. Use stable final row per tick after the new player position appears.',events=events,samples=rows),indent=2)+'\n')
    print(json.dumps(dict(path=str(out),rows=len(rows),events=events),indent=2))

if __name__=='__main__':main()
