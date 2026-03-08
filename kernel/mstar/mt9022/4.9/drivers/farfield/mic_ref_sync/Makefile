
CONFIG_MSTAR_CHIP_NAME := $(subst ",,$(CONFIG_MSTAR_CHIP_NAME))

EXTRA_CFLAGS += -I$(srctree)/drivers/mstar2/hal/$(CONFIG_MSTAR_CHIP_NAME)/alsa_audio_driver/
EXTRA_CFLAGS += -I$(srctree)/drivers/mstar2/hal/$(CONFIG_MSTAR_CHIP_NAME)/dmic/
EXTRA_CFLAGS += -I$(srctree)/drivers/mstar2/drv/alsa_audio_driver/
obj-$(CONFIG_MIC_REF_SYNC) += mic_ref_sync_driver.o
