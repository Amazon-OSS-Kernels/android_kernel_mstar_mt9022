/*
 * Copyright (c) 2022 Amazon.com, Inc. or its affiliates.  All rights reserved.
 */

#include <stddef.h>
#include "../rpmb_config.h"
#include "../aesdma/src/drvAESDMA.h"
#include "amzn_temp_unlock.h"


int amzn_get_random_number(U8 *buf, size_t buf_len)
{
    if (buf == NULL || buf_len == 0)
        return -1;

    for (size_t i = 0; i < buf_len; i++) {
        *(buf + i) = (U8)MDrv_AESDMA_TRNG();
    }

    return 0;
}

int amzn_aes_encrypt_data(U8 *buf, size_t len)
{
    U32 ret = MDrv_AESDMA_Encrypt(__BA2PA(buf), len, NULL, AESDMA_ENGINE_CBC, E_AESDMA_EFUSEKEY0);
    return ret == TRUE ? 0 : -1;
}

int amzn_aes_decrypt_data(U8 *buf, size_t len)
{
    U32 ret = MDrv_AESDMA_Decrypt(__BA2PA(buf), len, NULL, AESDMA_ENGINE_CBC, E_AESDMA_EFUSEKEY0);
    return ret == TRUE ? 0 : -1;
}

int amzn_hmac_sha256(const unsigned char *data, size_t data_len,
        const unsigned char *key, size_t key_len,
        unsigned char *hmac, size_t *hmac_len)
{
    if (data == NULL || key == NULL || hmac == NULL || hmac_len == NULL
            || *hmac_len < AMZN_TEMP_UNLOCK_HMAC_HASH_SIZE)
        return -1;

    // To be fix, MDrv_AESDMA_Hmac_sha256, at least 128bytes data, or it will have stack overflow issue.
    MDrv_AESDMA_Hmac_sha256(data, data_len, key, key_len, hmac);
    *hmac_len = AMZN_TEMP_UNLOCK_HMAC_HASH_SIZE;

    return 0;
}

