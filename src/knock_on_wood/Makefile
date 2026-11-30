TARGET = knock_on_wood
LIBDAISY_DIR = ../../lib/libDaisy
DAISYSP_SOURCE = ../../lib/DaisySP/Source

CPP_SOURCES = impact_bank.cpp knock_on_wood.cpp core.cpp $(DAISYSP_SOURCE)/Utility/dcblock.cpp
C_INCLUDES = -I. -I../../lib -I$(DAISYSP_SOURCE)/Utility
CPP_STANDARD = -std=gnu++17
OPT = -O2 -ffp-contract=off

SYSTEM_FILES_DIR = $(LIBDAISY_DIR)/core
include $(SYSTEM_FILES_DIR)/Makefile

C_DEFS += -DIMPACT_BANK_EMBEDDED
LDFLAGS += -Wl,-u,impact_bank_storage_v1 -Wl,-u,impact_bank_slot_v1 -Wl,-u,impact_bank_sha256_v1
