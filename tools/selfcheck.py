#!/usr/bin/env python3
#
# SPDX-License-Identifier: Apache-2.0
#
"""Check that the APK parts are the stock APK with only the manifest patched."""

import importlib.util
import io
import sys
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
APK = ROOT / 'proprietary/product/priv-app/MiuiCamera'

spec = importlib.util.spec_from_file_location('patch', ROOT / 'tools/patch-camera.py')
patch = importlib.util.module_from_spec(spec)
spec.loader.exec_module(patch)

parts = [(APK / f'MiuiCamera.apk.part{i}').read_bytes() for i in range(2)]
assert all(len(part) < 100_000_000 for part in parts), 'Part over the GitHub limit'

with zipfile.ZipFile(sys.argv[1]) as stock, \
        zipfile.ZipFile(io.BytesIO(b''.join(parts))) as ours:
    assert ours.namelist() == stock.namelist()
    for old, new in zip(stock.infolist(), ours.infolist()):
        assert old.compress_type == new.compress_type, old.filename
        content = stock.read(old)
        if old.filename == 'AndroidManifest.xml':
            content, _ = patch.patch_manifest(content)
            try:
                patch.patch_manifest(content)
            except SystemExit:
                pass
            else:
                raise AssertionError('Accepted an already patched manifest')
        assert ours.read(new) == content, old.filename

print('Camera package checks passed')
