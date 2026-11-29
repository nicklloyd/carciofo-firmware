#pragma once
#include <stdint.h>
#include <stddef.h>
#include "core.h"
// Impact Workbench profile bank: selectable by device startup and B2.
// See LICENSE for the original preset data license.
// Recall is quiet and preserves global CV routing/depth.
// Core SHA-256: b97b79811c5b87fe6c1ca144e0a2e34f06fef6696ab192c69c2b3a24ef53d8c8
// WASM SHA-256: 314f94964d44c86c41eb97e4ca1fd7c2b57d421e037d3d6b88874dfbcf3abd30
// Bank SHA-256: 8c4167dded6aeb9783d37bc81dacbe7ca1b90de44198f492fc0cebe58db7c2db
namespace impact_bank {
constexpr uint8_t version = 1u;
constexpr uint8_t slot_count = 8u;
using Profile = knock::Profile;
struct Slot { Profile sound; uint16_t name_offset, name_bytes; bool occupied; };
struct Bank {
    uint8_t version, slot_count;
    uint16_t bank_name_bytes;
    Slot slots[8];
    uint8_t names[88];
};
constexpr Bank data = {version, slot_count, 27u, {
    {{{0.576727509f, 0.301665038f, 0.864575446f, 0.155373886f, 0.823053002f, 0.45514366f}, 0.5f, 0.745028615f, 1126464291u, 1u, 0u, 0u, 0u}, 28u, 7u, true},
    {{{0.390580297f, 0.176837236f, 0.863224149f, 0.166362897f, 0.49849534f, 0.471970648f}, 0.36685735f, 0.713537574f, 2265933672u, 3u, 1u, 2u, 1u}, 36u, 5u, true},
    {{{0.717076421f, 0.401581198f, 0.658818722f, 0.198496208f, 0.455442399f, 0.671172798f}, 0.358936578f, 0.668600619f, 2409201185u, 4u, 3u, 3u, 1u}, 42u, 8u, true},
    {{{0.507903397f, 0.122144654f, 0.875477076f, 0.483488172f, 0.701430559f, 0.504570127f}, 0.031751316f, 0.833138049f, 3035017602u, 5u, 4u, 4u, 1u}, 51u, 6u, true},
    {{{0.768825233f, 0.157717541f, 0.783868015f, 0.464161992f, 0.647600591f, 0.616729081f}, 0.5f, 0.912254333f, 2378802891u, 1u, 2u, 3u, 0u}, 58u, 7u, true},
    {{{0.555324614f, 0.341499805f, 0.675284088f, 0.66683805f, 0.782644749f, 0.374091864f}, 0.699242294f, 0.915660143f, 3136684032u, 5u, 4u, 4u, 1u}, 66u, 6u, true},
    {{{0.506088316f, 0.470883548f, 0.64996171f, 0.308875233f, 0.888251364f, 0.516902506f}, 0.413824409f, 0.752927363f, 965935013u, 3u, 0u, 3u, 1u}, 73u, 5u, true},
    {{{0.45906657f, 0.195371777f, 0.820894599f, 0.309041977f, 0.564581335f, 0.653939307f}, 0.282365769f, 0.804190814f, 656215153u, 4u, 1u, 2u, 1u}, 79u, 8u, true}
}, {
    67, 101, 100, 97, 114, 32, 83, 116, 114, 105, 107, 101, 115, 32, 194, 183, 32, 49, 57, 55, 56, 56, 56, 55,
    51, 48, 54, 0, 87, 111, 111, 100, 49, 32, 49, 0, 66, 97, 114, 32, 50, 0, 83, 116, 114, 105, 110, 103,
    32, 51, 0, 83, 107, 105, 110, 32, 52, 0, 87, 111, 111, 100, 49, 32, 53, 0, 83, 107, 105, 110, 32, 54,
    0, 66, 97, 114, 32, 55, 0, 83, 116, 114, 105, 110, 103, 32, 56, 0,
}};
static constexpr const auto& slots = data.slots;
static constexpr const auto& names = data.names;
// Caller must check before decoding/applying. Empty and out-of-range return null.
inline const Slot* Get(size_t index) {
    return index < slot_count && slots[index].occupied ? &slots[index] : nullptr;
}
constexpr size_t storage_bytes = sizeof(data);
} // namespace impact_bank
// Available only when the generated bank translation unit is linked.
extern "C" {
extern const impact_bank::Bank impact_bank_storage_v1;
extern const char impact_bank_sha256_v1[];
const impact_bank::Slot* impact_bank_slot_v1(uint32_t index);
}
