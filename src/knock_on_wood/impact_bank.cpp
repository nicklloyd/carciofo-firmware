#include "impact_bank.h"
static_assert(sizeof(impact_bank::Profile) == 40, "Profile ABI");
static_assert(sizeof(impact_bank::Slot) == 48, "Slot ABI");
extern "C" {
extern const impact_bank::Bank impact_bank_storage_v1 = impact_bank::data;
extern const char impact_bank_sha256_v1[] = "8c4167dded6aeb9783d37bc81dacbe7ca1b90de44198f492fc0cebe58db7c2db";
const impact_bank::Slot* impact_bank_slot_v1(uint32_t index) {
    return index < impact_bank_storage_v1.slot_count && impact_bank_storage_v1.slots[index].occupied
        ? &impact_bank_storage_v1.slots[index] : nullptr;
}
}
