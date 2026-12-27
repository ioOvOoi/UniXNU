// SPDX-License-Identifier: BSD-2-Clause
// 主机端直接测试驱动用的边界选择代码。测试数据不含任何厂商文件。
#include <assert.h>
#include <stdint.h>
#include <string.h>

#define STATIC static
#define CONST const
#define IN
#define UINTN size_t
#define UINT8 uint8_t
#define CompareMem memcmp
#include "../../package/UniXNUPkg/Driver/UniXNURamDiskDxe/PackedInitrd.h"

int main(void)
{
    uint8_t data[41] = {0};
    const size_t offset = sizeof(data) - PACKED_HEADER_SIZE;

    assert(PackedInitrdStart(data, sizeof(data), 0) == data);
    assert(PackedInitrdStart(data, sizeof(data), offset) == NULL);
    memcpy(data + 1, "UNXNFAT1", 8);
    assert(PackedInitrdStart(data, sizeof(data), offset) == NULL);
    memcpy(data + offset, "UNXNFAT1", 8);
    assert(PackedInitrdStart(data, sizeof(data), offset) == data + offset);
    assert(PackedInitrdStart(data, sizeof(data) - 1, offset) == NULL);
    assert(PackedInitrdStart(data, sizeof(data), SIZE_MAX) == NULL);
    assert(PackedInitrdStart(data, 0, 1) == NULL);
    memcpy(data, "UNXNFAT1", 8);
    assert(PackedInitrdStart(data, sizeof(data), offset) == data);
    assert(PackedInitrdStart(data, PACKED_HEADER_SIZE - 1, offset) == NULL);
    return 0;
}
