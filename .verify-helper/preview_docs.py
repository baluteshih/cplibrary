#!/usr/bin/env python3
"""Build and serve the verification-helper theme without changing CI or publishing."""
import argparse
import functools
import http.server
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

from math_pipes import prepare_math
from prepare_docs import prepare_docs



def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--refresh', action='store_true', help='Regenerate metadata with oj-verify docs (no tests run)')
    parser.add_argument('--build-only', action='store_true')
    parser.add_argument('--port', type=int, default=4173)
    parser.add_argument('--compiler', help='C++ compiler for metadata collection, e.g. /opt/homebrew/bin/g++-16')
    parser.add_argument('--output', type=Path, default=Path('/tmp/cplibrary-docs-preview'))
    args = parser.parse_args()
    root = Path(__file__).resolve().parent.parent
    os.chdir(root)
    prepare_docs(root)
    source = root / '.verify-helper/markdown'
    env = dict(os.environ, JEKYLL_NO_BUNDLER_REQUIRE='true')
    if args.refresh or not (source / 'index.md').exists():
        with tempfile.TemporaryDirectory(prefix='cplibrary-docs-compiler-') as temporary:
            if args.compiler:
                compiler = shutil.which(args.compiler)
                if not compiler:
                    parser.error('Compiler not found: ' + args.compiler)
                # The existing helper config names g++; override only this process PATH.
                (Path(temporary) / 'g++').symlink_to(Path(compiler).resolve())
                env['PATH'] = temporary + os.pathsep + env['PATH']
            subprocess.run(['oj-verify', 'docs', '-j', '2'], env=env, check=True)
    shutil.copytree(root / '.verify-helper/docs/static', source, dirs_exist_ok=True)
    # Keep the helper's generated config: it includes the merged docs/_config.yml.
    prepare_math(source.rglob('*.md'))
    destination = args.output.resolve() / 'cplibrary'
    subprocess.run(['jekyll', 'build', '--source', str(source), '--destination', str(destination)], env=env, check=True)
    print('Built:', destination, flush=True)
    if args.build_only:
        return
    handler = functools.partial(http.server.SimpleHTTPRequestHandler, directory=str(destination.parent))
    with http.server.ThreadingHTTPServer(('127.0.0.1', args.port), handler) as server:
        print(f'Preview: http://127.0.0.1:{args.port}/cplibrary/ (Ctrl+C to stop)', flush=True)
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass


if __name__ == '__main__':
    main()
