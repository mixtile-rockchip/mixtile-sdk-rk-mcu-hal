/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2020-2024 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#if defined(RKCE_CE_VER) && defined(HAL_CRYPTO_MODULE_ENABLED)

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup CRYPTO
 *  @{
 */

/** @defgroup CRYPTO_How_To_Use How To Use
 *  @{

 The CRYPTO driver can be used as follows:

   1. HAL_CRYPTO_Init()

   2. registe CRYPTO ISR to system

   3. HAL_CRYPTO_AlgoInit()

   4. HAL_CRYPTO_DMAConfig()

   5. HAL_CRYPTO_DMAStart()

   6. wait CRYPTO ISR trigger and invoke HAL_CRYPTO_ClearISR()

   7. HAL_CRYPTO_CheckIntStatus()

   8. HAL_CRYPTO_AlgoDeInit()

   9. HAL_CRYPTO_DeInit()

 @} */

/** @defgroup CRYPTO_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/
#define SIZE_4G (0x100000000ULL)

#define rkce_cma_virt2phys(addr) ((unsigned long)(addr))

#define IS_SYMM_TD(algo) ((algo) == CRYPTO_ALGO_AES ||    \
                             (algo) == CRYPTO_ALGO_DES || \
                             (algo) == CRYPTO_ALGO_TDES)

#define IS_HASH_TD(algo) ((algo) == CRYPTO_ALGO_HASH || \
                             (algo) == CRYPTO_ALGO_HMAC)

#define _SBF(s, v) ((v) << (s))

#define IS_DES_SUPPORTED_MODE(crypto_mode)                                   \
                                 ((crypto_mode) == CRYPTO_MODE_CIPHER_ECB || \
                                  (crypto_mode) == CRYPTO_MODE_CIPHER_CBC || \
                                  (crypto_mode) == CRYPTO_MODE_CIPHER_CFB || \
                                  (crypto_mode) == CRYPTO_MODE_CIPHER_OFB)

#define CRYPTO_WRITE_MASK_ALL (0xffffu)

#define DATA_ADDR_ALIGN_SIZE 8

#define RKCE_TD_SG_NUM 8

#define RKCE_AES_BLOCK_SIZE  16
#define RKCE_AES_KEYSIZE_128 16
#define RKCE_AES_KEYSIZE_192 24
#define RKCE_AES_KEYSIZE_256 32

#define RKCE_TD_ALIGINMENT    16
#define RKCE_TD_KEY_SIZE      128
#define RKCE_TD_IV_SIZE       16
#define RKCE_TD_GCM_LEN_SIZE  16
#define RKCE_TD_HASH_CTX_SIZE RKCE_HASH_CONTEXT_SIZE
#define RKCE_TD_SYMM_CTX_SIZE RKCE_SYMM_CONTEXT_SIZE
#define RKCE_TD_TAG_SIZE      16
#define RKCE_TD_TAG_SIZE_MIN  8
#define RKCE_TD_TAG_SIZE_MAX  RKCE_TD_TAG_SIZE
#define RKCE_TD_HASH_SIZE     64
#define RKCE_TD_FIFO_DEPTH    8

/* CLK_CTL */
#define RKCE_SW_SYMM_RESET_EN HAL_BIT(RKCE_RST_CTL_SW_SYMM_RESET_SHIFT)
#define RKCE_SW_HASH_RESET_EN HAL_BIT(RKCE_RST_CTL_SW_HASH_RESET_SHIFT)

/* RST_CTL */
#define RKCE_AUTO_CLKGATE_EN HAL_BIT(RKCE_CLK_CTL_AUTO_CLKGATE_EN_SHIFT)

/********************* Private Structure Definition **************************/
enum rkce_td_type {
    RKCE_TD_TYPE_SYMM = 0,
    RKCE_TD_TYPE_HASH,
    RKCE_TD_TYPE_SYMM_HASH_IN,
    RKCE_TD_TYPE_SYMM_HASH_OUT,
    RKCE_TD_TYPE_MAX,
};

enum rkceAlgo_symm_type {
    RKCE_SYMM_ALGO_AES = 0,
    RKCE_SYMM_ALGO_SM4,
    RKCE_SYMM_ALGO_DES,
    RKCE_SYMM_ALGO_TDES,
    RKCE_SYMM_ALGO_MAX,
};

enum rkceAlgo_symm_mode {
    RKCE_SYMM_MODE_ECB = 0,
    RKCE_SYMM_MODE_CBC,
    RKCE_SYMM_MODE_CTS,
    RKCE_SYMM_MODE_CTR,
    RKCE_SYMM_MODE_CFB,
    RKCE_SYMM_MODE_OFB,
    RKCE_SYMM_MODE_XTS,
    RKCE_SYMM_MODE_CCM,
    RKCE_SYMM_MODE_GCM,
    RKCE_SYMM_MODE_CMAC,
    RKCE_SYMM_MODE_CBC_MAC,
    RKCE_SYMM_MODE_BYPASS = 0xf,
    RKCE_SYMM_MODE_MAX,
};

enum {
    RKCE_KEY_AES_128 = 0,
    RKCE_KEY_AES_192,
    RKCE_KEY_AES_256,
};

enum {
    RKCE_KEY_TDES_EDE = 0,
    RKCE_KEY_TDES_EEE,
};

enum {
    RKCE_KEY_SEL_USER  = 0,
    RKCE_KEY_SEL_KT    = 1,
    RKCE_KEY_SEL_KL_KA = 4,
    RKCE_KEY_SEL_KL_K1,
    RKCE_KEY_SEL_KL_K2,
    RKCE_KEY_SEL_KL_K3,
};

enum rkceAlgo_hash_type {
    RKCE_HASH_ALGO_SHA1 = 0,
    RKCE_HASH_ALGO_MD5,
    RKCE_HASH_ALGO_SHA256,
    RKCE_HASH_ALGO_SHA224,
    RKCE_HASH_ALGO_SM3    = 6,
    RKCE_HASH_ALGO_SHA512 = 8,
    RKCE_HASH_ALGO_SHA384 = 9,
    RKCE_HASH_ALGO_SHA512_224,
    RKCE_HASH_ALGO_SHA512_256,
    RKCE_HASH_ALGO_MAX,
};

struct rkce_gcm_len {
    uint32_t pc_len_l;
    uint32_t pc_len_h;
    uint32_t aad_len_l;
    uint32_t aad_len_h;
};

struct rkce_sg_info {
    uint32_t src_size;
    uint32_t src_addr_h;
    uint32_t src_addr_l;

    uint32_t dst_size;
    uint32_t dst_addr_h;
    uint32_t dst_addr_l;
};

struct rkce_symm_td_ctrl {
    uint32_t td_type : 2;
    uint32_t is_dec : 1;
    uint32_t is_aad : 1;
    uint32_t symm_algo : 2;
    uint32_t : 2;
    uint32_t symm_mode : 4;
    uint32_t key_size : 2;
    uint32_t first_pkg : 1;
    uint32_t last_pkg : 1;
    uint32_t key_sel : 3;
    uint32_t iv_len : 5;
    uint32_t : 4;
    uint32_t is_key_inside : 1;
    uint32_t : 1;
    uint32_t is_preemptible : 1;
    uint32_t int_en : 1;
};

struct rkce_hash_td_ctrl {
    uint32_t td_type : 2;
    uint32_t : 5;
    uint32_t hw_pad_en : 1;
    uint32_t : 6;
    uint32_t first_pkg : 1;
    uint32_t last_pkg : 1;
    uint32_t : 8;
    uint32_t hash_algo : 4;
    uint32_t : 1;
    uint32_t hmac_en : 1;
    uint32_t is_preemptible : 1;
    uint32_t int_en : 1;
};

struct rkce_symm_hash_td_ctrl {
    uint32_t td_type : 2;
    uint32_t is_dec : 1;
    uint32_t is_aad : 1;
    uint32_t symm_algo : 2;
    uint32_t : 1;
    uint32_t hw_pad_en : 1;
    uint32_t symm_mode : 4;
    uint32_t key_size : 2;
    uint32_t first_pkg : 1;
    uint32_t last_pkg : 1;
    uint32_t key_sel : 3;
    uint32_t iv_len : 5;
    uint32_t hash_algo : 4;
    uint32_t is_key_inside : 1;
    uint32_t hmac_en : 1;
    uint32_t is_preemptible : 1;
    uint32_t int_en : 1;
};

/* total = 64 + 16 + 16 + 16 + 32 = 114(Byte) */
struct rkce_symm_td_buf {
    uint8_t key1[RKCE_AES_KEYSIZE_256];                     // offset 0x00
    uint8_t key2[RKCE_AES_KEYSIZE_256];                     // offset 0x20
    uint8_t iv[RKCE_TD_IV_SIZE];                            // offset 0x40
    struct rkce_gcm_len gcm_len;                            // offset 0x50
    uint8_t tag[RKCE_TD_TAG_SIZE];                          // offset 0x60
    uint8_t ctx[RKCE_SYMM_CONTEXT_SIZE];                    // offset 0x70
    void *user_data;
};

/* total = 128 + 64 + 208 = 360(Byte) */
struct rkce_hash_td_buf {
    uint8_t key[RKCE_TD_KEY_SIZE];                          // offset 0x00
    uint8_t hash[RKCE_TD_HASH_SIZE];                        // offset 0x80
    uint8_t ctx[RKCE_HASH_CONTEXT_SIZE];                    // offset 0xB0
    void *user_data;
};

struct rkce_symm_hash_td_buf {
    uint8_t key1[RKCE_AES_KEYSIZE_256];                     // offset 0x00
    uint8_t key2[RKCE_AES_KEYSIZE_256];                     // offset 0x20
    uint8_t key3[RKCE_AES_KEYSIZE_256 * 2];                 // offset 0x40
    uint8_t iv[RKCE_TD_IV_SIZE];                            // offset 0x80
    struct rkce_gcm_len gcm_len;                            // offset 0x90
    uint8_t tag[RKCE_TD_TAG_SIZE];                          // offset 0xA0
    uint8_t hash[RKCE_TD_HASH_SIZE];                        // offset 0xB0
    uint8_t symm_ctx[RKCE_SYMM_CONTEXT_SIZE];               // offset 0xF0
    uint8_t hash_ctx[RKCE_HASH_CONTEXT_SIZE];               // offset 0x110
    void *user_data;
};

struct rkce_symm_td {
    uint32_t task_id;
    struct rkce_symm_td_ctrl ctrl;
    uint32_t reserve1;
    uint32_t key_addr;

    uint32_t iv_addr;
    uint32_t gcm_len_addr;
    uint32_t reserve2;
    uint32_t tag_addr;

    struct rkce_sg_info sg[RKCE_TD_SG_NUM];

    uint32_t reserve3;
    uint32_t symm_ctx_addr;
    uint32_t reserve4[5];
    uint32_t next_task;
};

struct rkce_hash_td {
    uint32_t task_id;
    struct rkce_hash_td_ctrl ctrl;
    uint32_t reserve1;
    uint32_t key_addr;

    uint32_t reserve2[2];
    uint32_t hash_addr;
    uint32_t reserve3;

    struct rkce_sg_info sg[RKCE_TD_SG_NUM];

    uint32_t hash_ctx_addr;
    uint32_t reserve4[6];
    uint32_t next_task;
};

struct rkce_symm_hash_td {
    uint32_t task_id;
    struct rkce_symm_hash_td_ctrl ctrl;
    uint32_t reserve1;
    uint32_t key_addr;

    uint32_t iv_addr;
    uint32_t gcm_len_addr;
    uint32_t hash_addr;
    uint32_t tag_addr;

    struct rkce_sg_info sg[RKCE_TD_SG_NUM];

    uint32_t hash_ctx_addr;
    uint32_t symm_ctx_addr;
    uint32_t reserve3[5];
    uint32_t next_task;
};

struct RKCE_PRIV_DATA {
    union {
        struct rkce_symm_td symm;
        struct rkce_hash_td hash;
        struct rkce_symm_hash_td symm_hash;
    } td;
    union {
        struct rkce_symm_td_buf symm;
        struct rkce_hash_td_buf hash;
        struct rkce_symm_hash_td_buf symm_hash;
    } td_buf;

    union {
        struct rkce_symm_td_ctrl symm;
        struct rkce_hash_td_ctrl hash;
        struct rkce_symm_hash_td_ctrl symm_hash;
    } td_ctrl;

    uint32_t td_type;
    uint32_t cipherStart;
    uint32_t chn;
    uint32_t algo;
    uint32_t mode;
    uint32_t exp_IntStatus;
    uint32_t reg_IntStatus;
    uint32_t reserve[2];
};

struct RKCE_MAP {
    uint32_t crypto;
    uint32_t rkce;
};

typedef HAL_Status (*P_INIT_FUNC)(void *privData, uint32_t, void *);
typedef HAL_Status (*P_DEINIT_FUNC)(void *privData);

/********************* Private Variable Definition ***************************/
static HAL_Status CRYPTO_DesInit(void *privData, uint32_t mode, void *pInfo);
static HAL_Status CRYPTO_AesInit(void *privData, uint32_t mode, void *pInfo);
static HAL_Status CRYPTO_HashInit(void *privData, uint32_t mode, void *pInfo);
static HAL_Status CRYPTO_HmacInit(void *privData, uint32_t mode, void *pInfo);
static HAL_Status CRYPTO_AesHashInit(void *privData, uint32_t mode, void *pInfo);

static HAL_Status CRYPTO_CipherDeinit(void *privData);
static HAL_Status CRYPTO_HashDeinit(void *privData);
static HAL_Status CRYPTO_AesHashDeinit(void *privData);

static const P_INIT_FUNC gs_CryptoInitFuncs[CRYPTO_ALGO_MAX] = {
    [CRYPTO_ALGO_AES] = CRYPTO_AesInit,
    [CRYPTO_ALGO_DES] = CRYPTO_DesInit,
    [CRYPTO_ALGO_TDES] = CRYPTO_DesInit,
    [CRYPTO_ALGO_HASH] = CRYPTO_HashInit,
    [CRYPTO_ALGO_HMAC] = CRYPTO_HmacInit,
    [CRYPTO_ALGO_AES_HASH] = CRYPTO_AesHashInit
};

static const P_DEINIT_FUNC gs_CryptoDeinitFuncs[CRYPTO_ALGO_MAX] = {
    [CRYPTO_ALGO_AES] = CRYPTO_CipherDeinit,
    [CRYPTO_ALGO_DES] = CRYPTO_CipherDeinit,
    [CRYPTO_ALGO_TDES] = CRYPTO_CipherDeinit,
    [CRYPTO_ALGO_HASH] = CRYPTO_HashDeinit,
    [CRYPTO_ALGO_HMAC] = CRYPTO_HashDeinit,
    [CRYPTO_ALGO_AES_HASH] = CRYPTO_AesHashDeinit
};

static const uint32_t gs_HashLenTab[CRYPTO_MODE_HASH_MAX] = {
    [CRYPTO_MODE_HASH_MD5] = RK_HASH_MD5_SIZE,
    [CRYPTO_MODE_HASH_SHA1] = RK_HASH_SHA1_SIZE,
    [CRYPTO_MODE_HASH_SHA224] = RK_HASH_SHA224_SIZE,
    [CRYPTO_MODE_HASH_SHA256] = RK_HASH_SHA256_SIZE,
    [CRYPTO_MODE_HASH_SHA384] = RK_HASH_SHA384_SIZE,
    [CRYPTO_MODE_HASH_SHA512] = RK_HASH_SHA512_SIZE,
    [CRYPTO_MODE_HASH_SHA512_224] = RK_HASH_SHA512_224_SIZE,
    [CRYPTO_MODE_HASH_SHA512_256] = RK_HASH_SHA512_256_SIZE
};

static const uint32_t gs_HmacLenTab[CRYPTO_MODE_HMAC_MAX] = {
    [CRYPTO_MODE_HMAC_MD5] = RK_HASH_MD5_SIZE,
    [CRYPTO_MODE_HMAC_SHA1] = RK_HASH_SHA1_SIZE,
    [CRYPTO_MODE_HMAC_SHA256] = RK_HASH_SHA256_SIZE,
    [CRYPTO_MODE_HMAC_SHA512] = RK_HASH_SHA512_SIZE,
};

static const struct RKCE_MAP gs_RKCECipherModeMap[] = {
    { CRYPTO_MODE_CIPHER_ECB, RKCE_SYMM_MODE_ECB },
    { CRYPTO_MODE_CIPHER_CBC, RKCE_SYMM_MODE_CBC },
    { CRYPTO_MODE_CIPHER_CTS, RKCE_SYMM_MODE_CTS },
    { CRYPTO_MODE_CIPHER_CTR, RKCE_SYMM_MODE_CTR },
    { CRYPTO_MODE_CIPHER_CFB, RKCE_SYMM_MODE_CFB },
    { CRYPTO_MODE_CIPHER_OFB, RKCE_SYMM_MODE_OFB },
    { CRYPTO_MODE_CIPHER_XTS, RKCE_SYMM_MODE_XTS },
    { CRYPTO_MODE_CIPHER_CCM, RKCE_SYMM_MODE_CCM },
    { CRYPTO_MODE_CIPHER_GCM, RKCE_SYMM_MODE_GCM },
    { CRYPTO_MODE_CIPHER_CMAC, RKCE_SYMM_MODE_CMAC },
    { CRYPTO_MODE_CIPHER_CBC_MAC, RKCE_SYMM_MODE_CBC_MAC },
};

static const struct RKCE_MAP gs_RKCEHashAlgoMap[] = {
    { CRYPTO_MODE_HASH_MD5, RKCE_HASH_ALGO_MD5 },
    { CRYPTO_MODE_HASH_SHA1, RKCE_HASH_ALGO_SHA1 },
    { CRYPTO_MODE_HASH_SHA224, RKCE_HASH_ALGO_SHA224 },
    { CRYPTO_MODE_HASH_SHA256, RKCE_HASH_ALGO_SHA256 },
    { CRYPTO_MODE_HASH_SHA384, RKCE_HASH_ALGO_SHA384 },
    { CRYPTO_MODE_HASH_SHA512, RKCE_HASH_ALGO_SHA512 },
    { CRYPTO_MODE_HASH_SHA512_224, RKCE_HASH_ALGO_SHA512_224 },
    { CRYPTO_MODE_HASH_SHA512_256, RKCE_HASH_ALGO_SHA512_256 },
};

static const struct RKCE_MAP gs_RKCEHmacAlgoMap[] = {
    { CRYPTO_MODE_HMAC_MD5, RKCE_HASH_ALGO_MD5 },
    { CRYPTO_MODE_HMAC_SHA1, RKCE_HASH_ALGO_SHA1 },
    { CRYPTO_MODE_HMAC_SHA256, RKCE_HASH_ALGO_SHA256 },
    { CRYPTO_MODE_HMAC_SHA512, RKCE_HASH_ALGO_SHA512 },
};

static uint8_t gs_RKCEHashMidData[RKCE_HASH_CONTEXT_SIZE];

/********************* Private Function Definition ***************************/
static int RKCE_GetCipherCeMode(uint32_t algo, uint32_t mode, uint32_t *ceAlgo, uint32_t *ceMode)
{
    uint32_t i;

    switch (algo) {
    case CRYPTO_ALGO_DES:
    case CRYPTO_ALGO_TDES:
        *ceAlgo = RKCE_SYMM_ALGO_TDES;
        break;
    case CRYPTO_ALGO_AES:
        *ceAlgo = RKCE_SYMM_ALGO_AES;
        break;
    default:
        return -HAL_INVAL;
    }

    for (i = 0; i < HAL_ARRAY_SIZE(gs_RKCECipherModeMap); i++) {
        if (mode == gs_RKCECipherModeMap[i].crypto) {
            *ceMode = gs_RKCECipherModeMap[i].rkce;

            return 0;
        }
    }

    return -HAL_INVAL;
}

static int RKCE_GetHashCeAlgo(uint32_t mode, uint32_t *ceMode)
{
    uint32_t i;

    for (i = 0; i < HAL_ARRAY_SIZE(gs_RKCEHashAlgoMap); i++) {
        if (mode == gs_RKCEHashAlgoMap[i].crypto) {
            *ceMode = gs_RKCEHashAlgoMap[i].rkce;

            return 0;
        }
    }

    return -HAL_INVAL;
}

static int RKCE_GetHmacCeAlgo(uint32_t mode, uint32_t *ceMode)
{
    uint32_t i;

    for (i = 0; i < HAL_ARRAY_SIZE(gs_RKCEHmacAlgoMap); i++) {
        if (mode == gs_RKCEHmacAlgoMap[i].crypto) {
            *ceMode = gs_RKCEHmacAlgoMap[i].rkce;

            return 0;
        }
    }

    return -HAL_INVAL;
}

static uint32_t RKCE_GetTDKeysize(uint32_t ceAlgo, uint32_t ceMode, uint32_t keyLen)
{
    uint32_t keySize = 0;

    if (ceAlgo == RKCE_SYMM_ALGO_AES) {
        if (keyLen == RK_AES_KEYSIZE_128) {
            keySize = RKCE_KEY_AES_128;
        } else if (keyLen == RK_AES_KEYSIZE_192) {
            keySize = RKCE_KEY_AES_192;
        } else if (keyLen == RK_AES_KEYSIZE_256) {
            keySize = RKCE_KEY_AES_256;
        } else {
            ;
        }
    }

    return keySize;
}

static int RKCE_SetSymmTDBufKey(struct rkce_symm_td_buf *td_buf,
                                uint32_t ceAlgo, uint32_t ceMode,
                                const uint8_t *key1, const uint8_t *key2,
                                uint32_t keyLen)
{
    memset(td_buf->key1, 0x00, sizeof(td_buf->key1));
    memset(td_buf->key2, 0x00, sizeof(td_buf->key2));

    if (ceMode == RKCE_SYMM_MODE_XTS) {
        memcpy(td_buf->key1, key1, keyLen);
        memcpy(td_buf->key2, key2, keyLen);
    } else {
        memcpy(td_buf->key1, key1, keyLen);
    }

    if (keyLen == RK_DES_KEYSIZE * 2 &&
        (ceAlgo == RKCE_SYMM_ALGO_DES || ceAlgo == RKCE_SYMM_ALGO_TDES)) {
        memcpy(td_buf->key1 + RK_DES_KEYSIZE * 2, td_buf->key1, RK_DES_KEYSIZE);
    }

    return 0;
}

static HAL_Status RKCE_InitSymmTD(struct rkce_symm_td *td, struct rkce_symm_td_buf *buf)
{
    if (!td ||
        !buf ||
        !rkce_cma_virt2phys(td) ||
        !rkce_cma_virt2phys(buf)) {
        return -HAL_INVAL;
    }

    memset(td, 0x00, sizeof(*td));
    memset(buf, 0x00, sizeof(*buf));

    td->ctrl.td_type = RKCE_TD_TYPE_SYMM;
    td->task_id = rkce_cma_virt2phys(buf);
    td->key_addr = rkce_cma_virt2phys(buf->key1);
    td->iv_addr = rkce_cma_virt2phys(buf->iv);
    td->gcm_len_addr = rkce_cma_virt2phys(&buf->gcm_len);
    td->tag_addr = rkce_cma_virt2phys(buf->tag);
    td->symm_ctx_addr = rkce_cma_virt2phys(buf->ctx);

    if (rkce_cma_virt2phys(buf) > SIZE_4G) {
        WRITE_REG(RKCE->SYMM_HIGH32_ADDR, rkce_cma_virt2phys(buf) >> 32);
    }

    return HAL_OK;
}

static HAL_Status RKCE_InitHashTD(struct rkce_hash_td *td, struct rkce_hash_td_buf *buf)
{
    if (!td ||
        !buf ||
        !rkce_cma_virt2phys(td) ||
        !rkce_cma_virt2phys(buf)) {
        return -HAL_INVAL;
    }

    memset(td, 0x00, sizeof(*td));
    memset(buf, 0x00, sizeof(*buf));

    td->ctrl.td_type = RKCE_TD_TYPE_HASH;
    td->task_id = (uint32_t)(rkce_cma_virt2phys(buf) & 0xffffffff);
    td->key_addr = (uint32_t)(rkce_cma_virt2phys(buf->key) & 0xffffffff);
    td->hash_addr = (uint32_t)(rkce_cma_virt2phys(buf->hash) & 0xffffffff);
    td->hash_ctx_addr = (uint32_t)(rkce_cma_virt2phys(buf->ctx) & 0xffffffff);

    if (rkce_cma_virt2phys(buf) > SIZE_4G) {
        WRITE_REG(RKCE->HASH_HIGH32_ADDR, rkce_cma_virt2phys(buf) >> 32);
    }

    return HAL_OK;
}

static int CRYPTO_CipherInit(void *privData, const uint8_t *key1,
                             const uint8_t *key2, uint32_t keyLen,
                             const uint8_t *iv, uint32_t ivLen,
                             uint32_t algo, uint32_t mode, uint32_t isDec)
{
    struct RKCE_PRIV_DATA *priv = (struct RKCE_PRIV_DATA *)privData;
    struct rkce_symm_td *td = &priv->td.symm;
    struct rkce_symm_td_buf *td_buf = &priv->td_buf.symm;
    struct rkce_symm_td_ctrl *ctrl = &priv->td_ctrl.symm;
    uint32_t ceAlgo, ceMode;
    int ret;

    if (!key1 || !keyLen) {
        return -HAL_INVAL;
    }

    if (keyLen > RKCE_AES_KEYSIZE_256) {
        return -HAL_INVAL;
    }

    if (ivLen > RKCE_TD_IV_SIZE) {
        return -HAL_INVAL;
    }

    ret = RKCE_GetCipherCeMode(algo, mode, &ceAlgo, &ceMode);
    if (ret) {
        goto exit;
    }

    ret = RKCE_InitSymmTD(td, td_buf);
    if (ret) {
        goto exit;
    }

    memset(ctrl, 0x00, sizeof(*ctrl));

    ctrl->td_type = RKCE_TD_TYPE_SYMM;
    ctrl->is_dec = isDec;
    ctrl->symm_algo = ceAlgo;
    ctrl->symm_mode = ceMode;
    ctrl->key_size = RKCE_GetTDKeysize(ceAlgo, ceMode, keyLen);
    ctrl->int_en = 1;
    ctrl->iv_len = ivLen;

    memcpy(td_buf->iv, iv, ivLen);

    ret = RKCE_SetSymmTDBufKey(td_buf, ceAlgo, ceMode, key1, key2, keyLen);
    if (ret) {
        goto exit;
    }

    priv->algo = algo;
    priv->mode = mode;
exit:

    return ret;
}

static HAL_Status CRYPTO_DesInit(void *privData, uint32_t mode, void *pInfo)
{
    struct CRYPTO_INFO_DES *des = (struct CRYPTO_INFO_DES *)pInfo;
    HAL_Status ret = HAL_OK;
    uint8_t tmpKey[RK_TDES_EDE_KEYSIZE];

    if (!IS_DES_SUPPORTED_MODE(mode)) {
        return HAL_INVAL;
    }

    if (mode != CRYPTO_MODE_CIPHER_ECB && des->ivLen != RK_DES_BLOCK_SIZE) {
        return HAL_INVAL;
    }

    if (des->keyLen == RK_DES_BLOCK_SIZE) {
        return CRYPTO_CipherInit(privData, des->key, NULL, RK_DES_KEYSIZE, des->iv,
                                 RK_DES_BLOCK_SIZE, CRYPTO_ALGO_DES,
                                 mode, des->isDecrypt);
    } else if (des->keyLen == 2 * RK_DES_BLOCK_SIZE) {
        memcpy(tmpKey, (uint8_t *)des->key, 16);
        memcpy(tmpKey + 16, (uint8_t *)des->key, 8);

        return CRYPTO_CipherInit(privData, tmpKey, NULL,
                                 RK_TDES_EDE_KEYSIZE, des->iv,
                                 RK_DES_BLOCK_SIZE, CRYPTO_ALGO_TDES,
                                 mode, des->isDecrypt);
    } else if (des->keyLen == 3 * RK_DES_BLOCK_SIZE) {
        return CRYPTO_CipherInit(privData, des->key, NULL,
                                 RK_TDES_EDE_KEYSIZE, des->iv,
                                 RK_DES_BLOCK_SIZE, CRYPTO_ALGO_TDES,
                                 mode, des->isDecrypt);
    } else {
        return HAL_INVAL;
    }

    return ret;
}

static int CRYPTO_CCM128SetIV(uint8_t *ivBuf,
                              uint8_t *nonce, uint32_t nLen, uint32_t mLen)
{
    uint32_t L = ivBuf[0] & 7;  /* the L parameter */

    if (nLen < (14 - L)) {
        return -1;                  /* nonce is too short */
    }

    if (sizeof(mLen) == 8 && L >= 3) {
        ivBuf[8] = (uint8_t)(mLen >> (56 % (sizeof(mLen) * 8)));
        ivBuf[9] = (uint8_t)(mLen >> (48 % (sizeof(mLen) * 8)));
        ivBuf[10] = (uint8_t)(mLen >> (40 % (sizeof(mLen) * 8)));
        ivBuf[11] = (uint8_t)(mLen >> (32 % (sizeof(mLen) * 8)));
    }

    ivBuf[12] = (uint8_t)(mLen >> 24);
    ivBuf[13] = (uint8_t)(mLen >> 16);
    ivBuf[14] = (uint8_t)(mLen >> 8);
    ivBuf[15] = (uint8_t)mLen;

    ivBuf[0] &= ~0x40;  /* clear Adata flag */
    memcpy(&ivBuf[1], nonce, 14 - L);

    return 0;
}

static HAL_Status CRYPTO_AesInit(void *privData, uint32_t mode, void *pInfo)
{
    struct CRYPTO_INFO_AES *pAes = (struct CRYPTO_INFO_AES *)pInfo;
    int ret;

    if (pAes->ivLen > RK_AES_BLOCK_SIZE) {
        return HAL_INVAL;
    }

    if (mode != CRYPTO_MODE_CIPHER_ECB &&
        mode != CRYPTO_MODE_CIPHER_CMAC &&
        mode != CRYPTO_MODE_CIPHER_CBC_MAC) {
        if (!pAes->ivLen) {
            return HAL_INVAL;
        }

        if (mode != CRYPTO_MODE_CIPHER_CCM
            && mode != CRYPTO_MODE_CIPHER_GCM
            && pAes->ivLen != RK_AES_BLOCK_SIZE) {
            return HAL_INVAL;
        }
    } else {
        pAes->ivLen = 0;
    }

    if (mode == CRYPTO_MODE_CIPHER_XTS) {
        if (pAes->keyLen != RK_AES_KEYSIZE_128 &&
            pAes->keyLen != RK_AES_KEYSIZE_256) {
            return HAL_INVAL;
        }
    } else {
        if (pAes->keyLen != RK_AES_KEYSIZE_128 &&
            pAes->keyLen != RK_AES_KEYSIZE_192 &&
            pAes->keyLen != RK_AES_KEYSIZE_256) {
            return HAL_INVAL;
        }
    }

    if (mode == CRYPTO_MODE_CIPHER_CCM) {
        uint32_t L;
        uint8_t ivBuf[RK_AES_BLOCK_SIZE];

        memset(ivBuf, 0x00, sizeof(ivBuf));

        L = 15 - pAes->ivLen;
        ivBuf[0] = ((uint8_t)(L - 1) & 7);
        ret = CRYPTO_CCM128SetIV(ivBuf, (uint8_t *)pAes->iv, pAes->ivLen, 0);
        if (ret) {
            return ret;
        }

        ret = CRYPTO_CipherInit(privData, pAes->key1, pAes->key2, pAes->keyLen, ivBuf,
                                RK_AES_BLOCK_SIZE, CRYPTO_ALGO_AES, mode,
                                pAes->isDecrypt);
    } else {
        ret = CRYPTO_CipherInit(privData, pAes->key1, pAes->key2, pAes->keyLen,
                                pAes->iv, pAes->ivLen, CRYPTO_ALGO_AES, mode, pAes->isDecrypt);
    }

    return ret;
}

static HAL_Status CRYPTO_HashInit(void *privData, uint32_t mode, void *pInfo)
{
    struct RKCE_PRIV_DATA *priv = (struct RKCE_PRIV_DATA *)privData;
    struct rkce_hash_td *td = &priv->td.hash;
    struct rkce_hash_td_buf *buf = &priv->td_buf.hash;
    struct rkce_hash_td_ctrl *ctrl = &priv->td_ctrl.hash;
    uint32_t ceAlgo;
    int ret;

    HAL_ASSERT(mode < CRYPTO_MODE_HASH_MAX);

    ret = RKCE_InitHashTD(td, buf);
    if (ret) {
        goto exit;
    }

    ret = RKCE_GetHashCeAlgo(mode, &ceAlgo);
    if (ret) {
        goto exit;
    }

    ctrl->td_type = RKCE_TD_TYPE_HASH;
    ctrl->hw_pad_en = 1;
    ctrl->hash_algo = ceAlgo;
    ctrl->int_en = 1;

    priv->algo = CRYPTO_ALGO_HASH;
    priv->mode = mode;
exit:

    return ret;
}

static HAL_Status CRYPTO_HmacInit(void *privData, uint32_t mode, void *pInfo)
{
    struct RKCE_PRIV_DATA *priv = (struct RKCE_PRIV_DATA *)privData;
    struct rkce_hash_td *td = &priv->td.hash;
    struct rkce_hash_td_buf *buf = &priv->td_buf.hash;
    struct rkce_hash_td_ctrl *ctrl = &priv->td_ctrl.hash;
    struct CRYPTO_INFO_HMAC *pHmac = (struct CRYPTO_INFO_HMAC *)pInfo;
    uint32_t ceAlgo;
    int ret;

    HAL_ASSERT(mode < CRYPTO_MODE_HMAC_MAX);

    if (pHmac->keyLen > sizeof(buf->key)) {
        return HAL_INVAL;
    }

    ret = RKCE_InitHashTD(td, buf);
    if (ret) {
        goto exit;
    }

    ret = RKCE_GetHmacCeAlgo(mode, &ceAlgo);
    if (ret) {
        goto exit;
    }

    ctrl->td_type = RKCE_TD_TYPE_HASH;
    ctrl->hw_pad_en = 1;
    ctrl->hash_algo = ceAlgo;
    ctrl->hmac_en = 1;
    ctrl->int_en = 1;

    priv->algo = CRYPTO_ALGO_HMAC;
    priv->mode = mode;

    memset(buf->key, 0x00, sizeof(buf->key));
    memcpy(buf->key, pHmac->key, pHmac->keyLen);

exit:

    return ret;
}

static HAL_Status CRYPTO_AesHashInit(void *privData, uint32_t mode, void *pInfo)
{
    int ret;
    struct CRYPTO_INFO_AES_HASH *pAesHash = (struct CRYPTO_INFO_AES_HASH *)pInfo;

    HAL_ASSERT(mode < CRYPTO_MODE_HASH_MAX);

    if (mode != CRYPTO_MODE_CIPHER_ECB &&
        (pAesHash->ivLen == 0)) {
        return HAL_INVAL;
    }

    if (mode == CRYPTO_MODE_CIPHER_CCM ||
        mode == CRYPTO_MODE_CIPHER_GCM ||
        mode == CRYPTO_MODE_CIPHER_CTS ||
        mode == CRYPTO_MODE_CIPHER_XTS ||
        mode == CRYPTO_MODE_CIPHER_CMAC ||
        mode == CRYPTO_MODE_CIPHER_CBC_MAC) {
        return HAL_INVAL;
    }

    ret = 0;

    return ret;
}

static HAL_Status CRYPTO_CipherDeinit(void *privData)
{
    WRITE_REG(RKCE->SYMM_INT_EN, 0);

    return HAL_OK;
}

static HAL_Status CRYPTO_HashDeinit(void *privData)
{
    WRITE_REG(RKCE->HASH_INT_EN, 0);

    return HAL_OK;
}

static HAL_Status CRYPTO_AesHashDeinit(void *privData)
{
    WRITE_REG(RKCE->HASH_INT_EN, 0);

    return HAL_OK;
}

static HAL_Check CRYTPO_CheckAlgoModeValid(uint32_t algo, uint32_t mode)
{
    static const uint32_t aes_maps[CRYPTO_MODE_CIPHER_MAX] = {
        [CRYPTO_MODE_CIPHER_ECB] = RKCE_AES_VER_ECB_FLAG_MASK,
        [CRYPTO_MODE_CIPHER_CBC] = RKCE_AES_VER_CBC_FLAG_MASK,
        [CRYPTO_MODE_CIPHER_CFB] = RKCE_AES_VER_CFB_FLAG_MASK,
        [CRYPTO_MODE_CIPHER_OFB] = RKCE_AES_VER_OFB_FLAG_MASK,
        [CRYPTO_MODE_CIPHER_CTS] = RKCE_AES_VER_CTS_FLAG_MASK,
        [CRYPTO_MODE_CIPHER_CTR] = RKCE_AES_VER_CTR_FLAG_MASK,
        [CRYPTO_MODE_CIPHER_XTS] = RKCE_AES_VER_XTS_FLAG_MASK,
        [CRYPTO_MODE_CIPHER_CCM] = RKCE_AES_VER_CCM_FLAG_MASK,
        [CRYPTO_MODE_CIPHER_GCM] = RKCE_AES_VER_GCM_FLAG_MASK,
        [CRYPTO_MODE_CIPHER_CMAC] = RKCE_AES_VER_CMAC_FLAG_MASK,
        [CRYPTO_MODE_CIPHER_CBC_MAC] = RKCE_AES_VER_CBC_MAC_FLAG_MASK,
    };

    static const uint32_t des_maps[CRYPTO_MODE_CIPHER_MAX] = {
        [CRYPTO_MODE_CIPHER_ECB] = RKCE_DES_VER_ECB_FLAG_MASK,
        [CRYPTO_MODE_CIPHER_CBC] = RKCE_DES_VER_CBC_FLAG_MASK,
        [CRYPTO_MODE_CIPHER_CFB] = RKCE_DES_VER_CFB_FLAG_MASK,
        [CRYPTO_MODE_CIPHER_OFB] = RKCE_DES_VER_OFB_FLAG_MASK,
    };

    static const uint32_t hash_maps[CRYPTO_MODE_HASH_MAX] = {
        [CRYPTO_MODE_HASH_MD5] = RKCE_HASH_VER_MD5_FLAG_MASK,
        [CRYPTO_MODE_HASH_SHA1] = RKCE_HASH_VER_SHA1_FLAG_MASK,
        [CRYPTO_MODE_HASH_SHA224] = RKCE_HASH_VER_SHA224_FLAG_MASK,
        [CRYPTO_MODE_HASH_SHA256] = RKCE_HASH_VER_SHA256_FLAG_MASK,
        [CRYPTO_MODE_HASH_SHA384] = RKCE_HASH_VER_SHA384_FLAG_MASK,
        [CRYPTO_MODE_HASH_SHA512] = RKCE_HASH_VER_SHA512_FLAG_MASK,
        [CRYPTO_MODE_HASH_SHA512_224] = RKCE_HASH_VER_SHA512_224_FLAG_MASK,
        [CRYPTO_MODE_HASH_SHA512_256] = RKCE_HASH_VER_SHA512_256_FLAG_MASK,
    };

    static const uint32_t hmac_maps[CRYPTO_MODE_HMAC_MAX] = {
        [CRYPTO_MODE_HMAC_MD5] = RKCE_HMAC_VER_MD5_FLAG_MASK,
        [CRYPTO_MODE_HMAC_SHA1] = RKCE_HMAC_VER_SHA1_FLAG_MASK,
        [CRYPTO_MODE_HMAC_SHA256] = RKCE_HMAC_VER_SHA256_FLAG_MASK,
        [CRYPTO_MODE_HMAC_SHA512] = RKCE_HMAC_VER_SHA512_FLAG_MASK,
    };

    uint32_t version = 0;
    uint32_t mask = 0;

    switch (algo) {
    case CRYPTO_ALGO_AES:
        version = READ_REG(RKCE->AES_VER);
        mask = aes_maps[mode];
        break;
    case CRYPTO_ALGO_DES:
    case CRYPTO_ALGO_TDES:
        version = READ_REG(RKCE->DES_VER);
        mask = des_maps[mode];
        break;
    case CRYPTO_ALGO_HASH:
        version = READ_REG(RKCE->HASH_VER);
        mask = hash_maps[mode];
        break;
    case CRYPTO_ALGO_HMAC:
        version = READ_REG(RKCE->HMAC_VER);
        mask = hmac_maps[mode];
        break;
    default:

        return HAL_FALSE;
    }

    return !!(version & mask);
}

static void CRYPTO_ResetClock(void)
{
    // disable clock auto gate to ensure that the CRYPTO module is reset correctly
    WRITE_REG_MASK_WE(RKCE->CLK_CTL,
                      RKCE_CLK_CTL_AUTO_CLKGATE_EN_MASK,
                      0);

    WRITE_REG_MASK_WE(RKCE->RST_CTL,
                      RKCE_RST_CTL_SW_SYMM_RESET_MASK,
                      RKCE_SW_SYMM_RESET_EN);

    // enable clock auto gate after CRYPTO module reset
    WRITE_REG_MASK_WE(RKCE->CLK_CTL,
                      RKCE_CLK_CTL_AUTO_CLKGATE_EN_MASK,
                      RKCE_AUTO_CLKGATE_EN);
}

/** @} */
/********************* Public Function Definition ***************************/

/** @defgroup CRYPTO_Exported_Functions_Group4 Init and DeInit Functions

 This section provides functions allowing to init and deinit the module:

 *  @{
 */

/**
 * @brief  Init crypto and deassert reset.
 * @param  pCrypto: the handle of crypto.
 * @return HAL_Status
 */
HAL_Status HAL_CRYPTO_Init(struct CRYPTO_DEV *pCrypto)
{
    HAL_ASSERT(pCrypto);

    pCrypto->privDataSize = sizeof(struct RKCE_PRIV_DATA);
    pCrypto->privAlign = RKCE_TD_ALIGINMENT;
    pCrypto->dataAlign = DATA_ADDR_ALIGN_SIZE;
    pCrypto->hashMidDataSize = RKCE_HASH_CONTEXT_SIZE;

    return HAL_OK;
}

/**
 * @brief  DeInit crypto.
 * @param  pCrypto: the handle of crypto.
 * @return HAL_Status
 */
HAL_Status HAL_CRYPTO_DeInit(struct CRYPTO_DEV *pCrypto)
{
    HAL_ASSERT(pCrypto);

    return HAL_OK;
}
/** @} */

/** @defgroup CRYPTO_Exported_Functions_Group5 Other Functions
 *  @{
 */

/**
 * @brief  init crypto algo config.
 * @param  pCrypto: the handle of crypto.
 * @param  pConfig: algo config info.
 * @return HAL_Status
 */
HAL_Status HAL_CRYPTO_AlgoInit(struct CRYPTO_DEV *pCrypto,
                               struct CRYPTO_ALGO_CONFIG *pConfig)
{
    HAL_Status ret = HAL_ERROR;
    struct RKCE_PRIV_DATA *pPriv;

    HAL_ASSERT(pCrypto);
    HAL_ASSERT(pConfig);
    HAL_ASSERT(pConfig->algo < CRYPTO_ALGO_MAX);
    HAL_ASSERT(pConfig->chn == 0);

    if (!CRYTPO_CheckAlgoModeValid(pConfig->algo, pConfig->mode)) {
        return HAL_INVAL;
    }

    CRYPTO_ResetClock();

    memset(pCrypto->privData, 0x00, pCrypto->privDataSize);

    pPriv = (struct RKCE_PRIV_DATA *)pCrypto->privData;

    ret = gs_CryptoInitFuncs[pConfig->algo](pPriv, pConfig->mode, &pConfig->info);
    if (ret == HAL_OK) {
        pPriv->algo = pConfig->algo;
        pPriv->mode = pConfig->mode;
        pPriv->chn = pConfig->chn;
    }

    return ret;
}

/**
 * @brief  deinit crypto algo config.
 * @param  pCrypto: the handle of crypto.
 * @return HAL_Status
 */
HAL_Status HAL_CRYPTO_AlgoDeInit(struct CRYPTO_DEV *pCrypto)
{
    struct RKCE_PRIV_DATA *pPriv;
    HAL_Status ret = HAL_ERROR;

    HAL_ASSERT(pCrypto);
    pPriv = (struct RKCE_PRIV_DATA *)pCrypto->privData;

    HAL_ASSERT(pPriv->algo < CRYPTO_ALGO_MAX);

    pPriv = (struct RKCE_PRIV_DATA *)pCrypto->privData;

    ret = gs_CryptoDeinitFuncs[pPriv->algo](pPriv);

    memset(pCrypto->privData, 0x00, pCrypto->privDataSize);

    return ret;
}

/**
 * @brief  set crypto dma config.
 * @param  pCrypto: the handle of crypto.
 * @param  pConfig: dma config info.
 * @return HAL_Status
 */
HAL_Status HAL_CRYPTO_DMAConfig(struct CRYPTO_DEV *pCrypto,
                                struct CRYPTO_DMA_CONFIG *pConfig)
{
    struct RKCE_PRIV_DATA *pPriv;

    HAL_ASSERT(pCrypto);
    HAL_ASSERT(pConfig);
    pPriv = (struct RKCE_PRIV_DATA *)pCrypto->privData;

    if (pConfig->forceRestart) {
        pPriv->cipherStart = 1;

        if (IS_HASH_TD(pPriv->algo)) {
            struct rkce_hash_td_buf *td_buf = &pPriv->td_buf.hash;

            memcpy(td_buf->ctx, gs_RKCEHashMidData, sizeof(gs_RKCEHashMidData));
        } else {
            return HAL_INVAL;
        }
    }

    if (IS_SYMM_TD(pPriv->algo)) {
        struct rkce_symm_td *td = &pPriv->td.symm;

        memset(td->sg, 0x00, sizeof(td->sg));
        td->sg[0].src_addr_h = pConfig->srcAddrHigh;
        td->sg[0].src_addr_l = pConfig->srcAddr;
        td->sg[0].src_size = pConfig->srcLen;

        if (pPriv->mode != CRYPTO_MODE_CIPHER_CBC_MAC &&
            pPriv->mode != CRYPTO_MODE_CIPHER_CMAC) {
            td->sg[0].dst_addr_h = pConfig->dstAddrHigh;
            td->sg[0].dst_addr_l = pConfig->dstAddr;
            td->sg[0].dst_size = pConfig->dstLen;
        }

        td->ctrl = pPriv->td_ctrl.symm;

        if (pPriv->cipherStart == 0) {
            td->ctrl.first_pkg = 1;
            pPriv->cipherStart = 1;
        }

        td->ctrl.last_pkg = pConfig->isLast;
    } else if (IS_HASH_TD(pPriv->algo)) {
        struct rkce_hash_td *td = &pPriv->td.hash;

        memset(td->sg, 0x00, sizeof(td->sg));
        td->sg[0].src_addr_h = pConfig->srcAddrHigh;
        td->sg[0].src_addr_l = pConfig->srcAddr;
        td->sg[0].src_size = pConfig->srcLen;

        td->ctrl = pPriv->td_ctrl.hash;

        if (pPriv->cipherStart == 0) {
            td->ctrl.first_pkg = 1;
            pPriv->cipherStart = 1;
        }

        td->ctrl.last_pkg = pConfig->isLast;
    } else {
        return HAL_INVAL;
    }

    return HAL_OK;
}

/**
 * @brief  start crypto calculate.
 * @param  pCrypto: the handle of crypto.
 * @return HAL_Status
 */
HAL_Status HAL_CRYPTO_DMAStart(struct CRYPTO_DEV *pCrypto)
{
    struct RKCE_PRIV_DATA *pPriv;

    HAL_ASSERT(pCrypto);

    pPriv = (struct RKCE_PRIV_DATA *)pCrypto->privData;

    HAL_ASSERT(pPriv);

    if (IS_SYMM_TD(pPriv->algo)) {
        struct rkce_symm_td *td = &pPriv->td.symm;

        WRITE_REG(RKCE->SYMM_INT_EN, 0x3f);

        pPriv->exp_IntStatus = RKCE_SYMM_INT_ST_TD_DONE_MASK;

        /* wait symm task valid */
        while ((READ_REG(RKCE->TD_LOAD_CTRL) & RKCE_TD_LOAD_CTRL_SYMM_TLR_MASK)) {
            ;
        }

        WRITE_REG(RKCE->TD_ADDR, rkce_cma_virt2phys(td));

        WRITE_REG_MASK_WE(RKCE->TD_LOAD_CTRL,
                          RKCE_TD_LOAD_CTRL_SYMM_TLR_MASK,
                          RKCE_TD_LOAD_CTRL_SYMM_TLR_MASK);
    } else if (IS_HASH_TD(pPriv->algo)) {
        struct rkce_hash_td *td = &pPriv->td.hash;

        WRITE_REG(RKCE->HASH_INT_EN, 0x3f);

        pPriv->exp_IntStatus = RKCE_HASH_INT_ST_TD_DONE_MASK;

        /* wait hash task valid */
        while ((READ_REG(RKCE->TD_LOAD_CTRL) & RKCE_TD_LOAD_CTRL_HASH_TLR_MASK)) {
            ;
        }

        WRITE_REG(RKCE->TD_ADDR, rkce_cma_virt2phys(td));

        WRITE_REG_MASK_WE(RKCE->TD_LOAD_CTRL,
                          RKCE_TD_LOAD_CTRL_HASH_TLR_MASK,
                          RKCE_TD_LOAD_CTRL_HASH_TLR_MASK);
    } else {
        return HAL_INVAL;
    }

    return HAL_OK;
}

/**
 * @brief  check interrupt status.
 * @param  pCrypto: the handle of crypto.
 * @return HAL_Check
 */
HAL_Check HAL_CRYPTO_CheckIntStatus(struct CRYPTO_DEV *pCrypto)
{
    struct RKCE_PRIV_DATA *pPriv;

    HAL_ASSERT(pCrypto);

    pPriv = (struct RKCE_PRIV_DATA *)pCrypto->privData;

    if (pPriv->exp_IntStatus == pPriv->reg_IntStatus) {
        return HAL_TRUE;
    } else {
        return HAL_FALSE;
    }
}

/**
 * @brief  check whether hash flag is valid.
 * @param  pCrypto: the handle of crypto.
 * @return HAL_Check
 */
HAL_Check HAL_CRYPTO_CheckHashValid(struct CRYPTO_DEV *pCrypto)
{
    HAL_ASSERT(pCrypto);

    return HAL_TRUE;
}

/**
* @brief  check whether tag flag is valid.
* @param  pCrypto: the handle of crypto.
* @return HAL_Check
*/
HAL_Check HAL_CRYPTO_CheckTagValid(struct CRYPTO_DEV *pCrypto)
{
    HAL_ASSERT(pCrypto);

    return HAL_TRUE;
}
/**
 * @brief  read hash value from regs.
 * @param  pCrypto: the handle of crypto.
 * @param  out: hash value buffer.
 * @param  outLen: hash value length.
 * @return HAL_Status
 */
HAL_Status HAL_CRYPTO_ReadHashReg(struct CRYPTO_DEV *pCrypto,
                                  uint8_t *out, uint32_t *outLen)
{
    struct RKCE_PRIV_DATA *pPriv;
    struct rkce_hash_td_buf *pHashBuf;
    uint32_t hashLen;

    HAL_ASSERT(pCrypto);

    pPriv = (struct RKCE_PRIV_DATA *)pCrypto->privData;

    HAL_ASSERT(pPriv);

    if (!IS_HASH_TD(pPriv->algo)) {
        return HAL_INVAL;
    }

    pHashBuf = &pPriv->td_buf.hash;

    hashLen = pPriv->algo == CRYPTO_ALGO_HMAC ? gs_HmacLenTab[pPriv->mode] : gs_HashLenTab[pPriv->mode];

    memcpy(out, pHashBuf->hash, hashLen);
    *outLen = hashLen;

    return HAL_OK;
}

/**
 * @brief  read tag value from regs.
 * @param  pCrypto: the handle of crypto.
 * @param  out: tag value buffer.
 * @param  outLen: tag value buffer length and return the real tag length.
 * @return HAL_Status
 */
HAL_Status HAL_CRYPTO_ReadTagReg(struct CRYPTO_DEV *pCrypto,
                                 uint8_t *out, uint32_t *outLen)
{
    struct RKCE_PRIV_DATA *pPriv;
    struct rkce_symm_td_buf *pSymmBuf;

    HAL_ASSERT(pCrypto);
    HAL_ASSERT(out);
    HAL_ASSERT(outLen);

    pPriv = (struct RKCE_PRIV_DATA *)pCrypto->privData;

    HAL_ASSERT(pPriv);

    if (!IS_SYMM_TD(pPriv->algo)) {
        return HAL_INVAL;
    }

    if (*outLen < RKCE_TD_TAG_SIZE) {
        return HAL_INVAL;
    }

    if (pPriv->mode != CRYPTO_MODE_CIPHER_CCM &&
        pPriv->mode != CRYPTO_MODE_CIPHER_GCM &&
        pPriv->mode != CRYPTO_MODE_CIPHER_CBC_MAC &&
        pPriv->mode != CRYPTO_MODE_CIPHER_CMAC) {
        return HAL_INVAL;
    }

    pSymmBuf = &pPriv->td_buf.symm;

    memcpy(out, pSymmBuf->tag, RKCE_TD_TAG_SIZE);
    *outLen = RKCE_TD_TAG_SIZE;

    return HAL_OK;
}

/**
 * @brief  clear interrupt status.
 * @param  pCrypto: the handle of crypto.
 * @return HAL_Status
 */
HAL_Status HAL_CRYPTO_ClearISR(struct CRYPTO_DEV *pCrypto)
{
    struct RKCE_PRIV_DATA *pPriv;
    uint32_t val;

    HAL_ASSERT(pCrypto);

    pPriv = (struct RKCE_PRIV_DATA *)pCrypto->privData;

    HAL_ASSERT(pPriv);

    if (IS_SYMM_TD(pPriv->algo)) {
        val = READ_REG(RKCE->SYMM_INT_ST);
        WRITE_REG(RKCE->SYMM_INT_ST, val);
    } else if (IS_HASH_TD(pPriv->algo)) {
        val = READ_REG(RKCE->HASH_INT_ST);
        WRITE_REG(RKCE->HASH_INT_ST, val);
    } else {
        return HAL_INVAL;
    }

    pPriv->reg_IntStatus = val;

    return HAL_OK;
}
/**
 * @brief  store calculation mid data to buffer
 * @param  pCrypto     : the handle of crypto.
 * @param  algo        : cipher algo.
 * @param  buffer      : buffer to save middle data.
 * @param  bufferSize  : buffer size.
 * @return HAL_Status
 */
HAL_Status HAL_CRYPTO_StoreMidData(struct CRYPTO_DEV *pCrypto, uint32_t algo, uint8_t *buffer, uint32_t bufferSize)
{
    struct RKCE_PRIV_DATA *pPriv;
    struct rkce_hash_td_buf *pHashBuf;

    HAL_ASSERT(pCrypto);

    pPriv = (struct RKCE_PRIV_DATA *)pCrypto->privData;

    HAL_ASSERT(pPriv);

    pHashBuf = &pPriv->td_buf.hash;

    if (algo != CRYPTO_ALGO_HASH && algo != CRYPTO_ALGO_HMAC) {
        return HAL_INVAL;
    }

    if (bufferSize < sizeof(pHashBuf->ctx)) {
        return HAL_INVAL;
    }

    memcpy(buffer, pHashBuf->ctx, sizeof(pHashBuf->ctx));

    return HAL_OK;
}

/**
 * @brief  restore calculation mid data from buffer
 * @param  pCrypto     : the handle of crypto.
 * @param  algo        : cipher algo.
 * @param  buffer      : buffer to save middle data.
 * @param  bufferSize  : buffer size.
 * @return HAL_Status
 */
HAL_Status HAL_CRYPTO_RestoreMidData(struct CRYPTO_DEV *pCrypto, uint32_t algo, uint8_t *buffer, uint32_t bufferSize)
{
    HAL_ASSERT(pCrypto);

    if (algo != CRYPTO_ALGO_HASH && algo != CRYPTO_ALGO_HMAC) {
        return HAL_INVAL;
    }

    if (bufferSize < sizeof(gs_RKCEHashMidData)) {
        return HAL_INVAL;
    }

    memcpy(gs_RKCEHashMidData, buffer, sizeof(gs_RKCEHashMidData));

    return HAL_OK;
}

/** @} */

/** @} */

/** @} */

#endif /* RKCE_CE_VER && HAL_CRU_MODULE_ENABLED */
