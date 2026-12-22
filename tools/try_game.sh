#!/bin/sh
# Starts the game on the local test server with a given disable= and reports on samp-re.log.
# usage: sh tools/try_game.sh "<disable prefixes>" [seconds]
GD=/d/Games/GTA_San_Andreas
python -P - "$1" <<'EOF'
import sys, re, io
p = 'D:/Games/GTA_San_Andreas/samp-re.ini'
s = io.open(p, encoding='utf-8', newline='').read()
s = re.sub(r'(?m)^disable=.*$', 'disable=' + sys.argv[1], s, count=1)
io.open(p, 'w', encoding='utf-8', newline='').write(s)
EOF
taskkill //F //IM gta_sa.exe >/dev/null 2>&1
sleep 1
rm -f $GD/samp-re.log
n0=$(grep -c "joined" /d/samp.dll/testserver/Server/log.txt)
# Since 2026-12-10 GTA closes while still loading if the process that started it exits first (background jobs of git-bash,
# Start-Process without waiting). So PowerShell starts samp.exe and stays alive for the whole test (Start-Sleep).
powershell -NoProfile -Command "Start-Process -FilePath 'D:\Games\GTA_San_Andreas\samp.exe' -ArgumentList '${HOSTARG:-127.0.0.1:7777}' -WorkingDirectory 'D:\Games\GTA_San_Andreas'; Start-Sleep ${2:-30}" >/dev/null 2>&1
echo "== disable=$1"
tasklist | grep -i gta_sa >/dev/null && echo "GTA ALIVE" || echo "GTA DEAD"
n1=$(grep -c "joined" /d/samp.dll/testserver/Server/log.txt)
[ "$n1" -gt "$n0" ] && echo "JOINED SERVER" || echo "no join"
taskkill //F //IM gta_sa.exe >/dev/null 2>&1
sleep 1
cat $GD/samp-re.log 2>/dev/null
exit 0
