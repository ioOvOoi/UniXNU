/** @file
  选择已经由平台确认过边界的压缩内存盘。
  SPDX-License-Identifier: BSD-2-Clause
**/

#pragma once

#define PACKED_HEADER_SIZE  24

// 前缀为零时保留原始 FAT 与压缩卷的自动识别。
// 启用前缀时只认起点或一个明确的字节位置，绝不在厂商内容中搜索魔数。
STATIC
CONST UINT8 *
PackedInitrdStart (
  IN CONST UINT8  *Data,
  IN UINTN        Size,
  IN UINTN        Prefix
  )
{
  if (Prefix == 0) {
    return Data;
  }

  if (Size < PACKED_HEADER_SIZE) {
    return NULL;
  }

  if (CompareMem (Data, "UNXNFAT1", 8) == 0) {
    return Data;
  }

  if ((Prefix > Size - PACKED_HEADER_SIZE) ||
      (CompareMem (Data + Prefix, "UNXNFAT1", 8) != 0))
  {
    return NULL;
  }

  return Data + Prefix;
}
