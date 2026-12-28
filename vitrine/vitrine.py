"""VITRINE command line.

    python vitrine.py build     compile the product, render every view, write the manifest
    python vitrine.py audit     prove the files on disk came from that build
    python vitrine.py verify    drive a real browser through the storefront
    python vitrine.py serve     preview the project at http://localhost:8000

Each command runs the script of the same name next to this file, so the behaviour
is identical whether you call the CLI or the script directly.
"""
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
COMMANDS = {'build': 'build.py', 'audit': 'audit.py', 'verify': 'verify.py'}


def usage(code=0):
    print(__doc__.strip())
    raise SystemExit(code)


def serve(port=8000):
    import functools
    import http.server
    import socketserver
    handler = functools.partial(http.server.SimpleHTTPRequestHandler, directory=str(ROOT))
    with socketserver.TCPServer(('', port), handler) as httpd:
        print('VITRINE preview: http://localhost:%d' % port)
        httpd.serve_forever()


def main(argv):
    if not argv or argv[0] in ('-h', '--help', 'help'):
        usage()
    command = argv[0]
    if command == 'serve':
        serve(int(argv[1]) if len(argv) > 1 else 8000)
        return
    if command not in COMMANDS:
        print('unknown command: ' + command)
        usage(2)
    subprocess.run([sys.executable, str(ROOT / COMMANDS[command])] + argv[1:], check=True)


if __name__ == '__main__':
    main(sys.argv[1:])
