"""Command-line client for samp-mcp (no need to set up MCP in Claude Code).

  python samp-mcp/client.py list
  python samp-mcp/client.py game_status
  python samp-mcp/client.py wait_for condition=spawned timeout_ms=60000
  python samp-mcp/client.py chat_send text="/help"
  (Git Bash mangles arguments like text=/help: run export MSYS_NO_PATHCONV=1 first)
  python samp-mcp/client.py start [host:port]     start the game and wait for samp.dll (the process lives as long as the game)
  python samp-mcp/client.py start-own [host:port] same, but with our own samp.dll from samp-re/build

Argument values are read as JSON, or as text if that fails. Use --port N when several games are running.
"""
import json, pathlib, subprocess, sys, time, urllib.request

GAME = r'D:\Games\GTA_San_Andreas'
PORT = 37777


def rpc(method, params=None, port=None, timeout=150, headers=None):
    body = json.dumps({'jsonrpc': '2.0', 'id': 1, 'method': method, 'params': params or {}}).encode()
    request = urllib.request.Request(f'http://127.0.0.1:{port or PORT}/mcp', body,
                                     {'Content-Type': 'application/json', 'Accept': 'application/json, text/event-stream', **(headers or {})})
    with urllib.request.urlopen(request, timeout=timeout) as r:
        reply = json.load(r)
    if 'error' in reply:
        raise RuntimeError(reply['error']['message'])
    return reply['result']


def call(name, port=None, **arguments):
    """Returns the parsed result, or raises RuntimeError with the tool's error text."""
    result = rpc('tools/call', {'name': name, 'arguments': arguments}, port)
    content = result['content'][0]
    if result['isError']:
        raise RuntimeError(content['text'])
    if content['type'] != 'text':
        return content
    try:
        return json.loads(content['text'])
    except ValueError:
        return content['text']


def start(host, own=False):
    # GTA closes while loading if the process that started it has already exited, so wait here.
    if own:
        build = pathlib.Path(__file__).resolve().parents[1] / 'samp-re' / 'build' / 'RelWithDebInfo'
        name, port = host.split(':')
        game = subprocess.Popen([build / 'samp-launch.exe', build / 'samp.dll', GAME, 'samp_re_test', name, port])
    else:
        game = subprocess.Popen([GAME + r'\samp.exe', host], cwd=GAME)
    for _ in range(120):
        time.sleep(1)
        if own and game.poll() is not None:
            sys.exit(f'the game exited with code {game.returncode:#x}')
        try:
            state = call('game_status')
        except OSError:
            continue
        if state['folder'].rstrip('\\').lower() == GAME.lower() and state['samp_r3']:
            print(json.dumps(state, ensure_ascii=False, indent=1), flush=True)
            break
    else:
        sys.exit('the game did not start in 2 minutes')
    while True:
        time.sleep(2)
        try:
            rpc('ping')
        except OSError:
            print('the game has closed')
            return


def main():
    global PORT
    sys.stdout.reconfigure(encoding='utf-8')
    args = sys.argv[1:]
    if '--port' in args:
        i = args.index('--port')
        PORT = int(args[i + 1])
        del args[i:i + 2]
    if not args or args[0] in ('-h', '--help'):
        sys.exit(__doc__)
    if args[0] in ('start', 'start-own'):
        return start(args[1] if len(args) > 1 else '127.0.0.1:7777', args[0] == 'start-own')
    try:
        if args[0] == 'list':
            for t in rpc('tools/list')['tools']:
                print(f"{t['name']}({', '.join(t['inputSchema']['properties'])}) — {t['description']}")
            return
        values = {}
        for a in args[1:]:
            key, value = a.split('=', 1)
            try:
                values[key] = json.loads(value)
            except ValueError:
                values[key] = value
        print(json.dumps(call(args[0], **values), ensure_ascii=False, indent=1))
    except OSError as e:
        sys.exit(f'samp-mcp does not answer on port {PORT}: {e}. Is the game running with samp-mcp.asi?')
    except RuntimeError as e:
        sys.exit(f'error: {e}')


if __name__ == '__main__':
    main()
