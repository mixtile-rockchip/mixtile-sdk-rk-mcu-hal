/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#ifdef HAL_RKMESH_BC_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup RKMESH_BC
 *  @{
 */

/** @defgroup RKMESH_BC_How_To_Use How To Use
 *  @{

 The RKMESH_BC driver can be used as follows:
1. (optionally) if the target address isn't a device address, then can
   set each target node a address offset.
   if not set target node address offset, the broadcast will use the last set address offset.
   - HAL_RKMESH_BC_SetNodeOffset() to set address offset at specify node
   - HAL_RKMESH_BC_SetAllNodeOffset() to set address offset at all node
2. enable rkmesh broadcast and select target node.
   - SOC have 8 rkmesh, need to select a rkmesh
   - HAL_RKMESH_BC_Enable() to enable rkmesh broadcast and select target nodes
3. use HAL_RKMESH_BC_TO_BCAST_ADDR() to convert target address to the broadcast address
4. use this broadcast address to write, the data will broadcast write to
   select node at specify offset.
5. disable rkmesh broadcast.
   - HAL_RKMESH_BC_Disable() to disable rkmesh broadcast

eg:
use rkmesh 5 broadcast write to node 0, node 1, node 2's 0x0028000000 and 0x0028000004
```
HAL_RKMESH_BC_SetAllNodeOffset(0);
HAL_RKMESH_BC_Enable(5, HAL_BIT(0) | HAL_BIT(1) | HAL_BIT(2));
bcAddr = HAL_RKMESH_BC_TO_BCAST_ADDR(0x0028000000);
WRITE_REG(bcAddr, 0x55aa55aa);
WRITE_REG(bcAddr + 0x4, 0x55aa55aa);
HAL_RKMESH_BC_Disable(5);
```
 @} */

/** @defgroup RKMESH_BC_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/
#define RKMESH_CNT           8
#define NODE_CNT             8
#define NODE_ID_MASK         ((0x1 << NODE_CNT) - 1)
#define IS_VALID_RKMESHID(n) ((uint32_t)(n) < RKMESH_CNT)
#define IS_VALID_NODEID(n)   ((uint32_t)(n) < NODE_CNT)
#define IS_VALID_NODEMASK(n) ((((uint32_t)(n) & (~NODE_ID_MASK)) == 0) && (((uint32_t)(n) & NODE_ID_MASK) != 0))
#define RKMESH_N_BASE(n)     (RKMESH_BASE | HAL_BIT(34) | (((uint64_t)n << 30)))
/********************* Private Structure Definition **************************/

/********************* Private Variable Definition ***************************/

/********************* Private Function Definition ***************************/

/** @} */
/********************* Public Function Definition ****************************/
/** @defgroup RKMESH_BC_Exported_Functions_Group5 Other Functions
 *  @{
 */

/**
 * @brief  enable rkmesh broadcast function, and select target nodes to broadcast
 * @param  rkmeshId: the rkmesh to enable. 0 for rkmesh at node 0, 1 for rkmesh at node 1, etc.
 * @param  targetNodeMask: target node's mask, HAL_BIT(0) for node 0, HAL_BIT(1) for node 1, etc.
 *                         if need to broadcast several nodes, OR the node mask, eg:
 *                         HAL_BIT(0) | HAL_BIT(1), select broadcast to node 0 and node 1.
 * @attention this API allow direct use in the HAL layer. if not set target node
 *            address offset, the broadcast will use the last set address offset
 * @return HAL_Status
 */
HAL_Status HAL_RKMESH_BC_Enable(uint32_t rkmeshId, uint32_t targetNodeMask)
{
    HAL_ASSERT(IS_VALID_RKMESHID(rkmeshId));
    HAL_ASSERT(IS_VALID_NODEMASK(targetNodeMask));

    WRITE_REG(*(uint32_t *)(RKMESH_N_BASE(rkmeshId) + RKMESH_BC_CON_OFFSET),
              (1 << RKMESH_BC_CON_BC_EN_SHIFT) |
              (targetNodeMask << RKMESH_BC_CON_BC_PATTERN_SHIFT));
    while (!(READ_REG(*(uint32_t *)(RKMESH_N_BASE(rkmeshId) + RKMESH_BC_CON_OFFSET))
             & RKMESH_BC_CON_BC_EN_MASK)) {
        ;
    }

    return HAL_OK;
}

/**
 * @brief  disable rkmesh broadcast function.
 * @param  rkmeshId: the rkmesh to enable. 0 for rkmesh at node 0, 1 for rkmesh at node 1, etc.
 * @return HAL_Status
 * @attention this API allow direct use in the HAL layer.
 */
HAL_Status HAL_RKMESH_BC_Disable(uint32_t rkmeshId)
{
    HAL_ASSERT(IS_VALID_RKMESHID(rkmeshId));

    WRITE_REG(*(uint32_t *)(RKMESH_N_BASE(rkmeshId) + RKMESH_BC_CON_OFFSET),
              (0 << RKMESH_BC_CON_BC_EN_SHIFT) |
              (0 << RKMESH_BC_CON_BC_PATTERN_SHIFT));

    return HAL_OK;
}

/**
 * @brief  set broadcast address offset at specify node
 * @param  targetNodeId: target node's id, 0 for node 0, 1 for node 1, etc.
 * @param  size4k: address offset, unit is 4KB
 * @return HAL_Status
 * @attention this API allow direct use in the HAL layer.
 */
HAL_Status HAL_RKMESH_BC_SetNodeOffset(uint32_t targetNodeId, uint32_t size4k)
{
    uint32_t rkmeshId = targetNodeId;

    HAL_ASSERT(IS_VALID_NODEID(targetNodeId));
    HAL_ASSERT(size4k <= RKMESH_BC_ADDR_OFFSET_BC_ADDR_OFFSET_MASK);

    WRITE_REG(*(uint32_t *)(RKMESH_N_BASE(rkmeshId) + RKMESH_BC_ADDR_OFFSET_OFFSET),
              ((size4k << RKMESH_BC_ADDR_OFFSET_BC_ADDR_OFFSET_SHIFT) & RKMESH_BC_ADDR_OFFSET_BC_ADDR_OFFSET_MASK));
    while ((READ_REG(*(uint32_t *)(RKMESH_N_BASE(rkmeshId) + RKMESH_BC_ADDR_OFFSET_OFFSET))
            & RKMESH_BC_ADDR_OFFSET_BC_ADDR_OFFSET_MASK) != (size4k << RKMESH_BC_ADDR_OFFSET_BC_ADDR_OFFSET_SHIFT)) {
        ;
    }

    return HAL_OK;
}

/**
 * @brief  set broadcast address offset at all node
 * @param  size4k: address offset, unit is 4KB
 * @return HAL_Status
 * @attention this API allow direct use in the HAL layer.
 */
HAL_Status HAL_RKMESH_BC_SetAllNodeOffset(uint32_t size4k)
{
    uint32_t rkmeshId;

    HAL_ASSERT(size4k <= RKMESH_BC_ADDR_OFFSET_BC_ADDR_OFFSET_MASK);

    for (rkmeshId = 0; rkmeshId < RKMESH_CNT; rkmeshId++) {
        WRITE_REG(*(uint32_t *)(RKMESH_N_BASE(rkmeshId) + RKMESH_BC_ADDR_OFFSET_OFFSET),
                  ((size4k << RKMESH_BC_ADDR_OFFSET_BC_ADDR_OFFSET_SHIFT) & RKMESH_BC_ADDR_OFFSET_BC_ADDR_OFFSET_MASK));
    }
    for (rkmeshId = 0; rkmeshId < RKMESH_CNT; rkmeshId++) {
        while ((READ_REG(*(uint32_t *)(RKMESH_N_BASE(rkmeshId) + RKMESH_BC_ADDR_OFFSET_OFFSET))
                & RKMESH_BC_ADDR_OFFSET_BC_ADDR_OFFSET_MASK) != (size4k << RKMESH_BC_ADDR_OFFSET_BC_ADDR_OFFSET_SHIFT)) {
            ;
        }
    }

    return HAL_OK;
}

/** @} */

/** @} */

/** @} */

#endif /* HAL_RKMESH_BC_MODULE_ENABLED */
