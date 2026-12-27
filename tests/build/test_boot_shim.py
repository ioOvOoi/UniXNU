"""验证 ARM64 Image 的装载偏移不更改 BootShim 跳转目标或载荷大小。"""
from pathlib import Path
import struct
import sys
from types import SimpleNamespace
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'scripts'))
from unixnu import bootimg
from unixnu.util import Error


class BootShimTests(unittest.TestCase):
    def test_only_text_offset_changes(self):
        data = bytearray(range(96))
        data[56:60] = b'ARM\x64'
        struct.pack_into('<QQ', data, 8, 0xa7100000, 0x300060)
        old = bytes(data)
        for value in (0, 0x80000):
            result = bootimg.shim_with_offset(old, value)
            self.assertEqual(struct.unpack_from('<QQ', result, 8), (value, 0x300060))
            self.assertEqual(result[:8] + result[16:], old[:8] + old[16:])

    def test_rejects_invalid_offset_or_header(self):
        data = bytes(56) + b'ARM\x64' + bytes(4)
        for value in (-1, 1 << 64, True, '0'):
            with self.assertRaisesRegex(Error, 'unsigned'):
                bootimg.shim_with_offset(data, value)
        for invalid in (data[:60], bytes(64)):
            with self.assertRaisesRegex(Error, 'header'):
                bootimg.shim_with_offset(invalid, 0)

    def test_rejects_template_or_headerless_configuration(self):
        config = {'boot_shim': {'text_offset': 0}}
        for template, header in (({'source': 'existing'}, True), (None, False)):
            ctx = SimpleNamespace(board={'bootimg': {'template': template}})
            with patch.object(bootimg, 'settings', return_value=({}, 0, 0, header, config)):
                with self.assertRaisesRegex(Error, 'text_offset'):
                    bootimg.build(ctx, Path('.'), None, None)


if __name__ == '__main__':
    unittest.main()
