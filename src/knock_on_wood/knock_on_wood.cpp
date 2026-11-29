#include "carciofo.h"
#include "core.h"
#include <atomic>
#ifdef IMPACT_BANK_EMBEDDED
#include "impact_bank.h"
#endif

// WGD Carciofo pin/HAL integration; Copyright (c) 2026 wgd modular
// See preserved WGD MIT notice in the build snapshot. Original glue by Odd Harmonics.
namespace {
carciofo::Carciofo panel;
knock::Core core;
struct Controls { float pots[4]; bool buttons[2]; };
Controls controls[2];
std::atomic<unsigned> published{0};
std::atomic<uint32_t> led{0};
bool audio_trigger=false;
float audio_polarity=1.f;
static_assert(std::atomic<unsigned>::is_always_lock_free, "Audio snapshot requires lock-free publication");
// 8 KiB explicitly reserved for the DTCM interrupt/main stack; link check also
// reserves it in accounting, even though the stock linker puts stack at DTCM top.
constexpr size_t kStackBudget=8192;
static_assert(sizeof(knock::Core)<16384, "Core state budget");
void SampleCv() {
    // WGD normalizes nominal 0–5 V to 0–1. Read modulation before processing the gate.
    core.Cv(1,panel.GetCv(carciofo::CV_2)*knock::kCarciofoCvMax);
    core.Cv(0,panel.GetCv(carciofo::CV_1)*knock::kCarciofoCvMax);
}
void Audio(daisy::AudioHandle::InputBuffer in, daisy::AudioHandle::OutputBuffer out,size_t frames) {
    // Main cannot run while this ISR copies its published immutable slot.
    const Controls state=controls[published.load(std::memory_order_acquire)];
    for(int i=0;i<4;++i) core.Pot(i,state.pots[i]);
    for(int i=0;i<2;++i) core.SetButton(i,state.buttons[i]);
    SampleCv();
    for(size_t i=0;i<frames;++i) {
        if(audio_trigger) core.AudioSample(in[0][i]*audio_polarity);
        out[0][i]=out[1][i]=core.Process();
    }
    const uint32_t h=static_cast<uint32_t>(core.State(22,0)*255);
    const uint32_t s=static_cast<uint32_t>(core.State(22,1)*255);
    const uint32_t v=static_cast<uint32_t>(core.State(22,2)*255);
    led.store(h|(s<<8)|(v<<16),std::memory_order_release);
}
void SampleControls() {
    const unsigned slot=1-published.load(std::memory_order_relaxed);
    for(int i=0;i<4;++i) controls[slot].pots[i]=panel.GetPot(static_cast<carciofo::Pot>(i));
    for(int i=0;i<2;++i) controls[slot].buttons[i]=panel.button[i].RawState();
    published.store(slot,std::memory_order_release);
}
}
int main() {
    panel.Init(knock::kBlock); // Default boost=false: 400 MHz; no clock override.
    panel.seed.SetAudioSampleRate(daisy::SaiHandle::Config::SampleRate::SAI_48KHZ);
    core.Init(1, true);
#ifdef IMPACT_BANK_EMBEDDED
    core.BankBegin(impact_bank_storage_v1.slot_count);
    for(uint32_t i=0;i<impact_bank_storage_v1.slot_count;++i) {
        const auto* slot=impact_bank_slot_v1(i);
        if(slot) core.BankSlot(i,slot->sound);
    }
#endif
    core.BankActivate();
    SampleControls();
    // Capture held-at-boot switches and ADC settling before starting the callback.
    for(int ms=0;ms<100;++ms) {
        SampleControls();
        const Controls state=controls[published.load()];
        for(int i=0;i<4;++i) core.Pot(i,state.pots[i]);
        for(int i=0;i<2;++i) core.SetButton(i,state.buttons[i]);
        SampleCv();
        core.Step(1); daisy::System::Delay(1);
    }
    const Controls boot=controls[published.load()];
    if(boot.buttons[0]) {
        audio_trigger=core.Routing(2);
        audio_polarity=boot.buttons[1]?-1.f:1.f;
    }
    panel.StartAudio(Audio);
    uint32_t last_led=0;
    while(true) {
        SampleControls();
        const uint32_t now=daisy::System::GetNow();
        if(now-last_led>=20) { // At most 50 Hz, outside callback; HAL masks ~30 us.
            last_led=now;
            const uint32_t colour=led.load(std::memory_order_acquire);
            const float h=(colour&255)/255.f,s=((colour>>8)&255)/255.f,v=((colour>>16)&255)/255.f;
            panel.led.SetHsv(h,s,v);
            panel.led.Update();
        }
        daisy::System::Delay(1);
    }
}
