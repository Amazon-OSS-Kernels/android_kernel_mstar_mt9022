#include <stdio.h>
#include <amzn_secure_boot.h>
#include <amzn_unlock.h>
#include <amzn_secure_flashing.h>
#include <drvGPIO.h>
#include <drvSYS.h>
#include <common.h>

#if defined(UFBL_FEATURE_ONETIME_UNLOCK)
#include <amzn_onetime_unlock.h>
#include "onetime_unlock_key.h"
#endif

#if defined(UFBL_FEATURE_TEMP_UNLOCK)
#include <amzn_temp_unlock.h>
#include "amzn_temp_unlock_mstar_impl.h"
#include "onetime_unlock_key.h"   // temp-unlock and one-time-unlock share the same root public key
#endif

const char *amzn_target_device_name(void)
{
#if defined(CONFIG_MTK_BD_MT5889_M3V1_B2_S)
  return "montana";
#elif defined(CONFIG_MTK_BD_MT5889_M3V1_B2_S_SANTA)
  return "santa";
#endif
}

#define DEVICE_TYPE_GPIO PAD_PCM_A4

int gpio_is_production()
{

  return (!mdrv_gpio_get_level(DEVICE_TYPE_GPIO));
}

int amzn_target_device_type(void)
{
  if (anti_rb_enabled())
  {
    return AMZN_PRODUCTION_DEVICE;
  }
  else
    return AMZN_ENGINEERING_DEVICE;
}

int amzn_device_is_unlocked(void)
{
#if defined(UFBL_FEATURE_UNLOCK)
  unsigned char signed_code[SIGNED_UNLOCK_CODE_LEN] = { 0 };

  if ( !idme_get_var_external("unlock_code", signed_code, sizeof(signed_code)) &&
       !amzn_verify_unlock((void*)signed_code, sizeof(signed_code)) ) {
    return 1;
  }
#endif
#if defined(UFBL_FEATURE_ONETIME_UNLOCK)
  if ( amzn_target_is_onetime_unlocked() ) {
    return 1;
  }
#endif
#if defined(UFBL_FEATURE_TEMP_UNLOCK)
  if ( amzn_target_is_temp_unlocked() ) {
    return 1;
  }
#endif
  return 0;
}

#if defined(UFBL_FEATURE_SECURE_BOOT)
int amzn_get_unlock_code(unsigned char *code, unsigned int *len)
{
  MS_U16 efuse_id[8];

  if (!code || !len || *len < (16 + 1))
    return -1;

  if (!MDrv_SYS_Init())
  {
    printf("MDrv_SYS_Init fail\n");
    return -1;
  }

  if (!MDrv_SYS_GetEfuseDid(efuse_id)) // 64 bits, but real value is 48 bits
  {
    printf("MDrv_SYS_GetEfuseDid fail\n");
    return -1;
  }

  *len = sprintf(code, "%04x%04x%04x%04x",efuse_id[3], efuse_id[2], efuse_id[1], efuse_id[0]);
  // printf("EFUSE ID %16s, len %d\n", code, *len);

  return 0;
}

const unsigned char *amzn_get_unlock_key(unsigned int *key_len)
{
  static const unsigned char unlock_key[] =
    "\x30\x82\x01\x22\x30\x0d\x06\x09\x2a\x86\x48\x86\xf7\x0d\x01\x01"
    "\x01\x05\x00\x03\x82\x01\x0f\x00\x30\x82\x01\x0a\x02\x82\x01\x01"
    "\x00\x9d\x24\x41\xf0\x14\x05\x9e\x6f\x52\xcd\xb9\xa9\xc1\x69\xf6"
    "\xe9\xcc\x1a\xc0\x39\xb7\x47\x0e\x2d\x92\x55\x6c\x09\x69\x5b\x08"
    "\x5f\x8b\x51\x30\x1c\xe9\x65\x3b\x55\x8e\xef\x58\x93\x23\x3a\x22"
    "\x8b\x77\xe3\xf6\x3f\xc6\x87\xe5\x3a\xad\xf0\xe9\x24\x59\x9e\x54"
    "\x2e\xd3\xdf\x44\x97\x51\xad\xe2\x94\x1d\x22\xfd\x0f\x7b\xc9\x01"
    "\x7a\x92\x10\x34\x36\xf3\x96\x24\x47\x88\xc4\x51\xaa\x20\xbf\xd7"
    "\xbe\x2a\xdb\x75\x5e\xfd\x71\x43\x31\x63\xa3\x9b\xf8\xd1\xf8\x45"
    "\x91\x3e\x6f\x68\x2c\x2d\x20\x88\x69\x9a\x00\x71\x7e\x8c\x8f\x7b"
    "\xd8\xfd\xc4\x0c\x8e\x83\x25\x82\x22\xb2\x8b\x9b\x10\xb7\x18\x02"
    "\x0e\xd1\x7b\x5a\xf7\x46\x90\xc2\x69\x22\xd2\x78\x7e\x19\xee\xad"
    "\x5c\xf0\x0a\x1b\x46\xc0\x70\x70\x48\xda\x97\x98\x5a\x77\xa1\x0b"
    "\xf3\x5c\x38\xca\x58\xdd\x77\x3f\x7d\x83\x10\x96\xa1\x30\xf5\x6f"
    "\xc4\x69\xf9\x42\xdd\x2f\x78\x89\xed\x1b\xa8\x4b\x5d\xfb\x56\xf1"
    "\x99\x5e\x0c\x77\x7f\x92\x07\xb3\x60\xc1\xbd\x74\xfa\x5d\x0d\x14"
    "\x7e\xdd\x14\x1f\x16\x50\x2c\x88\xe6\x30\x70\xd4\xed\xdc\x1c\xc5"
    "\x0e\xe2\x48\xf1\x82\xad\xfa\xe8\xa0\x86\x2f\xd3\x90\x31\x3b\x39"
    "\x9f\x02\x03\x01\x00\x01"
    ;

  const int unlock_key_size = sizeof(unlock_key);

  if (!key_len)
    return NULL;

  *key_len = unlock_key_size;
  return unlock_key;
}

const unsigned char *amzn_get_boot_key(unsigned int *key_len)
{
  static const unsigned char boot_key[] = {
    "\x30\x82\x01\x22\x30\x0d\x06\x09\x2a\x86\x48\x86\xf7\x0d\x01\x01"
    "\x01\x05\x00\x03\x82\x01\x0f\x00\x30\x82\x01\x0a\x02\x82\x01\x01"
    "\x00\xb6\x2c\x5b\x8b\x95\xbf\x55\x6a\xa7\x7a\xf6\x04\x31\x46\x5e"
    "\x88\xf1\xeb\xa8\xf2\xd5\x09\xaf\xe6\x0a\x55\xea\xfa\xb9\xe6\x00"
    "\x22\xd1\xf3\xba\xa0\xb1\xa6\xdb\x78\xac\x86\xac\xc7\x85\xe2\xa2"
    "\xf8\x93\x97\x13\xd0\xce\xea\xbf\x18\xd4\xb0\x98\x34\xa9\x07\xb2"
    "\x9e\x71\xcc\xca\x54\x44\xa4\x86\x89\x12\x3e\xf9\x16\x1f\x51\x19"
    "\x7e\x27\xc8\x41\x69\xc7\xc9\x52\x22\xbd\xd4\x26\x2c\xc9\x9f\xe8"
    "\x78\xd1\x68\x7a\xfa\xb4\x70\xba\x7a\x2c\x99\x6d\xa9\x4c\x1a\x00"
    "\x8c\xc7\x77\x6e\xdc\xe4\x9e\x7a\x82\xca\x8f\xcd\xa2\x7c\x0c\x7a"
    "\x65\xd0\xc4\x6f\x3d\xce\x2b\x9b\x30\x43\x96\xb2\xa0\xe2\x5b\xdb"
    "\x9f\x75\xbb\x5d\x8d\xc2\xc6\x8b\x5f\xb9\x19\xea\x56\x2b\x00\x1e"
    "\x8e\x14\x6c\xb0\x2a\x00\x37\x05\x0e\x46\xc8\x19\x68\xa4\xd2\xc6"
    "\xa8\xcb\xad\xe1\x87\xf3\x07\x7a\xa4\xe9\x69\x7a\x12\x7f\x6b\xa3"
    "\xe9\x55\x64\xc4\x4b\x9e\xd7\xb0\xca\x5e\x85\x0b\x50\x86\xdb\x0c"
    "\xf2\x6d\x9b\xd3\x61\x13\x7d\x4d\x66\x3e\xcb\x69\x69\xac\xf0\xd6"
    "\x1e\x5e\x2c\x75\x33\xbd\x32\xc9\x9e\x32\xd0\x9e\x7e\xe0\x42\xac"
    "\xbc\x40\x7f\xd4\x78\x0b\xa9\x13\x76\x6d\x86\x09\x04\xb0\xfc\xdd"
    "\xe9\x02\x03\x01\x00\x01"
  };

  const int boot_key_size = sizeof(boot_key) - 1;

  if (!key_len)
    return NULL;

  *key_len = boot_key_size;
  return boot_key;
}

#if defined(UFBL_FEATURE_ONETIME_UNLOCK)
int amzn_get_one_tu_code(unsigned char *code, unsigned int *len)
{
  static unsigned char code_generated = 0;
  static unsigned char one_tu_code[ONETIME_UNLOCK_CODE_LEN + 1] = {0};

  if (!code || !len || *len < ONETIME_UNLOCK_CODE_LEN)
    return -1;

  if (!code_generated) {
/**
 * Different SoC/Product may have different scheme to add entropy into PRNG.
 * For sophia, take get_timer (8 bytes) and unlock code as entropy
 */
#define ENTROPY_LEN (UNLOCK_CODE_LEN + 8)
    static unsigned char entropy[ENTROPY_LEN] = {0};
    unsigned int unlock_code_len = UNLOCK_CODE_LEN;

    sprintf(entropy, "%08x", get_timer(0));
    if (amzn_get_unlock_code(&entropy[strlen(entropy)], &unlock_code_len)) {
      return -1;
    }
/**
 * amzn_get_onetime_random_number will return a binary string which is not readable.
 * The binary string cannot be returned via fastboot so using base64 encode it.
 */
// compute how many random bytes do we need so that the converted size is the target length
#define RANDOM_BYTES_SIZE (ONETIME_UNLOCK_CODE_LEN + 3) / 4 * 3
    uint8_t random_bytes[RANDOM_BYTES_SIZE] = {0};
    unsigned int out_len = sizeof(one_tu_code);

    if (amzn_get_onetime_random_number(entropy, strlen(entropy),
                                       random_bytes, sizeof(random_bytes)))
      return -1;

    if (amzn_onetime_unlock_b64_encode(random_bytes, sizeof(random_bytes),
                                       one_tu_code, &out_len)) {
      return -1;
    }
    code_generated = 1;
  }
  memcpy(code, one_tu_code, ONETIME_UNLOCK_CODE_LEN);
  *len = ONETIME_UNLOCK_CODE_LEN;
  return 0;
}


int amzn_get_onetime_unlock_root_pubkey(const unsigned char **key, unsigned int *key_len)
{
  static const unsigned char onetime_unlock_key[] = ONETIME_UNLOCK_KEY;
  const int onetime_unlock_key_size = sizeof(onetime_unlock_key);

  if (!key || !key_len)
    return -1;

  *key_len = onetime_unlock_key_size;
  *key = onetime_unlock_key;
  return 0;
}
#endif

#if defined(UFBL_FEATURE_TEMP_UNLOCK)

static struct boot_tag_temp_unlock g_temp_unlock_data;

void amzn_save_temp_unlock_data()
{
  memset(&g_temp_unlock_data, 0, sizeof(g_temp_unlock_data));
  struct amzn_boot_data *boot_data = (struct amzn_boot_data *)AMZN_BOOT_DATA_RESERVED_MEMORY_ADDR;
  memcpy(&g_temp_unlock_data, &boot_data->temp_unlock_data, sizeof(struct boot_tag_temp_unlock));

  // We only need CFG_AMZN_TEMP_UNLOCK_REBOOT_CNT temp unlock codes
  if (g_temp_unlock_data.temp_unlock_reboot_cnt > CFG_AMZN_TEMP_UNLOCK_REBOOT_CNT) {
    g_temp_unlock_data.temp_unlock_reboot_cnt = CFG_AMZN_TEMP_UNLOCK_REBOOT_CNT;
    memset(g_temp_unlock_data.temp_unlock_hmac + (CFG_AMZN_TEMP_UNLOCK_REBOOT_CNT * AMZN_TEMP_UNLOCK_HMAC_HASH_SIZE),
        0,
        sizeof(g_temp_unlock_data.temp_unlock_hmac) - (CFG_AMZN_TEMP_UNLOCK_REBOOT_CNT * AMZN_TEMP_UNLOCK_HMAC_HASH_SIZE));
    }
}

int amzn_get_temp_unlock_codes(unsigned char **codes, unsigned int *reboot_cnt)
{
  if (codes == NULL || reboot_cnt == NULL)
    return -1;

  /**
   * reboot_cnt get from sboot should never exceed CFG_TEMP_UNLOCK_REBOOT_COUNT,
   * clear reboot_cnt and codes in case invalid value is passed in.
   */
  if (g_temp_unlock_data.magic != AMZN_TEMP_UNLOCK_BOOT_TAG_MAGIC) {
    printf("Warning: No valid temp unlock codes from sboot!\n");
    *reboot_cnt = 0;
    *codes = NULL;
    return -1;
  }

  *reboot_cnt = g_temp_unlock_data.temp_unlock_reboot_cnt;
  *codes = g_temp_unlock_data.temp_unlock_hmac;
  return 0;
}

int amzn_get_temp_unlock_root_pubkey(unsigned char **key, unsigned int *key_len)
{
  // temp-unlock and one-time-unlock share the same root public key
  return amzn_get_onetime_unlock_root_pubkey(key, key_len);
}
#endif

#if defined(UFBL_FEATURE_SECURE_FLASHING)
const unsigned char *amzn_get_sec_flashing_root_pubkey(unsigned int *key_len)
{
	static const unsigned char root_pubkey[] =
	"\x30\x82\x01\x22\x30\x0d\x06\x09\x2a\x86\x48\x86\xf7\x0d\x01\x01"
	"\x01\x05\x00\x03\x82\x01\x0f\x00\x30\x82\x01\x0a\x02\x82\x01\x01"
	"\x00\xb4\xd2\x63\x33\x58\xff\x8d\xaf\x32\x3f\xe2\x16\xa2\x9c\x33"
	"\xcc\xd1\x01\x3c\x09\x96\xe6\xa2\x47\xa9\x20\xd3\xd2\xbc\x89\xbc"
	"\xef\x9d\x26\xf7\xa3\x49\x35\x64\x72\x21\x42\xf7\x14\x73\xf8\x64"
	"\x4d\xd4\xa8\x46\x4b\xe0\x13\x48\xa9\xe7\x50\xa8\x14\xf1\xc3\x46"
	"\x7a\xfe\xf4\x8d\x1d\xd2\xa2\x65\x81\xd5\x42\x90\xcd\x16\x11\x97"
	"\x48\xf3\x61\xbd\xb2\xd3\x66\xb1\xa4\x50\x80\x52\x70\xcf\x84\x71"
	"\x9e\x54\x12\x6d\x51\x18\x53\x34\xc7\xfa\x2c\x4d\x54\x67\xce\xa2"
	"\xf2\xa4\x43\x86\xdf\xe6\x3f\xfd\x29\xbc\x51\x56\x8e\xcf\xdb\xf0"
	"\x6d\x70\x57\x1d\xbb\x71\x5c\xd7\xcd\xb2\x23\xcf\xb1\xb2\x4f\x94"
	"\x99\xbc\x52\xa6\xd1\x82\x6a\x89\x76\xd7\x89\x50\xba\xcd\x84\x0e"
	"\x47\xec\x21\x2c\x3e\x95\x20\xab\xf0\x0c\x7e\xf7\x02\xe1\x06\xdf"
	"\x87\x74\x44\xc9\xb7\x42\x82\x9e\x8d\x94\xae\x7d\x04\xf7\x29\x72"
	"\x78\xe2\x34\xba\x78\xa5\x4b\x2c\xb3\x37\x51\xba\x4b\xd8\xa3\x07"
	"\xa1\x05\x26\xf3\x94\x5c\xb6\xe1\xc8\x33\x1e\x1d\x29\x88\x65\xd8"
	"\xf5\xac\x39\x50\x3a\xe6\x13\x7d\x6a\xb0\x01\xf8\x7c\x4c\x8e\xa6"
	"\x9c\xd5\xec\xed\x39\x12\xbc\xc4\x38\x26\x9f\x92\x61\xa2\xad\x52"
	"\x61\x02\x03\x01\x00\x01"
	;

	if (!key_len)
	  return NULL;
	*key_len = sizeof(root_pubkey);
	return root_pubkey;
}

int amzn_verify_device_meta(const unsigned char *data, unsigned int len)
{
	int i;
	const unsigned int max_hwid_num = 16;

	typedef struct type_device_meta {
		int hardware_id[max_hwid_num];
		unsigned int reserved[16];
	} device_meta;

	device_meta *meta = (device_meta *)data;

	if (!data || len != DEVICE_META_SIZE) {
		return -1;
	}

	for (i = 0; i < max_hwid_num; i++) {
		if (meta->hardware_id[i] == amzn_get_hardware_id()) {
			return 0;
		}
	}
	return -2;
}

const unsigned char * amzn_get_sec_flashing_pk_blacklist(unsigned int *len)
{
	static const unsigned char pk_blacklist[][SHA256_DIGEST_SIZE] = {
	};
	if (!len)
		return NULL;
	*len = sizeof(pk_blacklist) / sizeof(pk_blacklist[0]);
	return (const unsigned char *)pk_blacklist;
}

static unsigned int get_random_number(void)
{
    int rand = 0;
    int seed = 0;
    seed = rRand((unsigned int)get_timer(0),0);
    rand = rRand((unsigned int)get_timer(0), (unsigned int)seed);
    return rand;
}

int amzn_get_sec_flashing_code(unsigned char *code, unsigned int *len)
{
  static unsigned char sec_flashing_code[UNLOCK_CODE_LEN + 1] = {0};
  static unsigned char code_generated = 0;
  unsigned int unlock_code_len = UNLOCK_CODE_LEN;
  unsigned int rand1, rand2;

  if (!code || !len || *len < UNLOCK_CODE_LEN)
    return -1;

  if (!code_generated) {
	if(amzn_get_unlock_code(sec_flashing_code, &unlock_code_len)){
		return -1;
	}
	rand1 = get_random_number();
	rand2 = get_random_number();
	sprintf(&sec_flashing_code[16], "%08x%08x", rand1, rand2);
	code_generated = 1;
  }
  memcpy(code, sec_flashing_code, UNLOCK_CODE_LEN);
  *len = UNLOCK_CODE_LEN;
  return 0;
}
#endif
#endif

