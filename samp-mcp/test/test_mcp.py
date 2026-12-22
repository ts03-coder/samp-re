"""Tests samp-mcp.asi on the mcp-host.exe stand, without the game: python samp-mcp/test/test_mcp.py"""
import base64, http.client, json, os, pathlib, struct, subprocess, sys, tempfile, threading, time
ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
import client

BUILD = ROOT / 'build' / 'RelWithDebInfo'
PLUGIN = BUILD / 'samp-mcp.asi'
SAMP_RE = ROOT.parent / 'samp-re' / 'build' / 'RelWithDebInfo' / 'samp-re.asi'
SAMP = ROOT.parent / 'bin' / 'samp.dll'
failed = 0


def check(name, ok, detail=''):
    global failed
    failed += not ok
    print(('ok   ' if ok else 'FAIL ') + name + ('' if ok else f': {detail}'))


def error(name, **a):
    try:
        return 'no error: ' + repr(client.call(name, **a))
    except RuntimeError as e:
        return str(e)


def raw(method='POST', path='/mcp', body=b'{}', **headers):
    c = http.client.HTTPConnection('127.0.0.1', client.PORT, timeout=10)
    c.request(method, path, body, {'Content-Type': 'application/json', **headers})
    r = c.getresponse()
    return r.status, r.read()


log = BUILD / 'samp-mcp.log'
log.unlink(missing_ok=True)
host = subprocess.Popen([BUILD / 'mcp-host.exe', PLUGIN, SAMP, SAMP_RE], cwd=BUILD, stdout=subprocess.PIPE, text=True, encoding='cp1251', errors='replace')
lines = []
threading.Thread(target=lambda: lines.extend(iter(host.stdout.readline, '')), daemon=True).start()
for _ in range(100):
    time.sleep(0.1)
    if host.poll() is not None or (log.exists() and 'listening' in log.read_text()):
        break
if host.poll() is not None or not log.exists():
    host.kill()
    sys.exit('the test host did not start: ' + ''.join(lines))

try:
    client.PORT = int(log.read_text().split('127.0.0.1:')[1].split('/')[0])
    printed = lambda: (time.sleep(0.3), ''.join(lines))[1]

    info = client.rpc('initialize', {'protocolVersion': '2025-06-18', 'capabilities': {}, 'clientInfo': {'name': 't', 'version': '1'}})
    check('initialize', info['protocolVersion'] == '2025-06-18' and 'tools' in info['capabilities'], info)
    check('unknown protocol version', client.rpc('initialize', {'protocolVersion': '1999-01-01'})['protocolVersion'] == '2025-06-18')
    check('notification', raw(body=b'{"jsonrpc":"2.0","method":"notifications/initialized"}') == (202, b''))
    tools = client.rpc('tools/list')['tools']
    check('tools/list', len(tools) == 14 and all(t['inputSchema']['type'] == 'object' for t in tools), len(tools))
    check('GET is refused', raw('GET')[0] == 405)
    check('Origin is refused', raw(Origin='http://evil.example')[0] == 403)
    check('foreign Host is refused', raw(Host='evil.example')[0] == 403)
    check('text/plain is refused', raw(**{'Content-Type': 'text/plain'})[0] == 415)
    check('broken JSON', json.loads(raw(body=b'{"a":')[1])['error']['code'] == -32700)
    check('deep JSON', json.loads(raw(body=b'[' * 5000)[1])['error']['code'] == -32700)
    check('unknown method', json.loads(raw(body=b'{"jsonrpc":"2.0","id":"x","method":"nope"}')[1]) ['error']['code'] == -32601)
    check('unknown tool', 'unknown tool' in error('nope'))

    s = client.call('game_status')
    check('game_status', s['samp_r3'] and s['main_thread'] == 'ok' and s['network']['state'] == 'connected' and s['network']['address'] == '127.0.0.1:7777' and s['name'] == 'Tester'
          and s['local_id'] == 3 and s['players'] == 2 and s['spawned'] and s['vehicle'] is None and s['dialog']['id'] == 77 and s['fps'] > 5, s)
    chat = client.call('chat_read')
    check('chat_read', [c['text'] for c in chat] == ['Привіт "quoted"', 'hello'] and chat[1]['from'] == 'Bot:', chat)
    check('chat_read filter', len(client.call('chat_read', filter='hel')) == 1)
    d = client.call('dialog_read')
    check('dialog_read', d['style'] == 'list' and d['text'] == 'one\ntwo' and d['caption'] == 'Caption', d)
    check('dialog_respond checks the style', 'no input field' in error('dialog_respond', input='x'))
    check('players', client.call('players')[1] == {'id': 5, 'name': 'Other', 'score': 0, 'ping': 42, 'npc': False})
    check('spawn outside of selection', 'not open' in error('spawn'))

    client.call('chat_send', text='привіт')
    client.call('chat_send', text='/ECHO a b')
    client.call('chat_send', text='/echo')
    out = printed()
    check('chat_send', 'chat: привіт' in out and 'echo: [a b]' in out and 'echo: []' in out, out)
    check('chat_send limits', '1..128' in error('chat_send', text='x' * 129) and 'single line' in error('chat_send', text='a\nb'))
    check('crash in the action', 'exception' in error('chat_send', text='/crash') and client.call('game_status')['main_thread'] == 'ok')

    lines.clear()
    client.call('press_key', key='f5')
    client.call('type_text', text='aж')
    client.call('mouse_click', x=10, y=20)
    out = printed()
    check('press_key', 'msg 0100 74' in out and 'msg 0101 74' in out, out)
    check('type_text', 'msg 0102 61' in out and 'msg 0102 E6' in out, out)
    check('mouse_click', 'msg 0201 01 0014000A' in out, out)
    check('bad input', 'unknown key' in error('press_key', key='F13') and 'outside' in error('mouse_click', x=5000, y=1))

    check('wait_for reached', client.call('wait_for', condition='spawned')['reached'])
    check('wait_for old chat line', not client.call('wait_for', condition='chat', text='hello', timeout_ms=300)['reached'])
    check('wait_for include_old', client.call('wait_for', condition='chat', text='hello', include_old=True)['reached'])
    check('wait_for timeout', not client.call('wait_for', condition='class_selection', timeout_ms=300)['reached'])

    shot = client.call('screenshot', format='png', max_width=400)
    png = base64.b64decode(shot['data'])
    width, height = struct.unpack('>II', png[16:24])
    check('screenshot', shot['mimeType'] == 'image/png' and png[:4] == b'\x89PNG' and width == 400 and height == 300, (width, height))
    with tempfile.TemporaryDirectory() as folder:
        path = os.path.join(folder, 'кадр.jpg')
        client.call('screenshot', path=path)
        check('screenshot to a file', open(path, 'rb').read(2) == b'\xff\xd8')
        check('screenshot does not overwrite', 'already exists' in error('screenshot', path=path))
    try:
        from PIL import Image
        import io
        image = Image.open(io.BytesIO(png)).convert('RGB')
        check('screenshot colors', image.getpixel((5, 5)) == (0x20, 0x40, 0x80) and image.getpixel((100, 75)) == (0xFF, 0x80, 0), (image.getpixel((5, 5)), image.getpixel((100, 75))))
    except ImportError:
        print('skip screenshot colors: no Pillow')

    data = open(SAMP, 'rb').read()
    m = client.call('read_memory', address='0x100E98BC', size=16)
    check('read_memory in samp.dll', m['text'].startswith('ShowCursor'), m)
    m = client.call('read_memory', address='0x1026E8DC', offsets=['235'], size=4)
    check('read_memory by pointer', m['dwords'] == ['0x00001E61'], m)
    check('read_memory of a bad address', 'cannot read' in error('read_memory', address='10'))

    log = client.call('log_tail', lines=60)['text']
    check('log_tail', '3026/3026 installed' in log, log)

    results = []
    threads = [threading.Thread(target=lambda: results.append(client.call('chat_read', limit=1)[0]['text'])) for _ in range(20)]
    [t.start() for t in threads], [t.join() for t in threads]
    check('20 parallel calls', results == ['hello'] * 20, results)
    freeze = threading.Thread(target=lambda: error('chat_send', text='/freeze'))
    freeze.start()
    time.sleep(0.5)
    check('frozen game', 'frozen' in client.call('game_status')['main_thread'])
    freeze.join()
    check('recovers after the freeze', client.call('wait_for', condition='spawned', timeout_ms=10000)['reached'])
    try:
        client.call('chat_send', text='/q')
    except OSError:
        pass
    host.wait(5)
    check('quit', 'quit' in printed())
finally:
    if host.poll() is None:
        host.kill()
print('failed:', failed)
sys.exit(failed != 0)
