#pragma once
#include <stdint.h>
#include "dcblock.h"
#include "model.h"

// Odd Harmonics — Knock on Wood. Original DSP/control by Odd Harmonics.
// See LICENSE and NOTICES.md for license and component notices.
namespace knock {
constexpr float kCarciofoCvMax = 5.f;
struct Mode { float x, y, c, s, radius, weight; };
struct Voice {
    Mode modes[kModes];
    float excitation[kExcitation];
    Parameters params;
    ModelConfig model;
    uint32_t serial;
    int position, length, quiet, fade;
    bool active, faulted;
    float gain, last_output;
};
struct Button { bool raw, candidate, stable, armed; int ticks; };
struct Profile {
    float parameters[6], position, force_coupling;
    uint32_t seed;
    uint8_t body, loss, exciter, position_enabled;
};
static_assert(sizeof(Profile)==40, "Bank profile ABI");
class Core {
 public:
    void Init(uint32_t seed, bool carciofo_cv = false);
    void Seed(uint32_t seed);
    bool SetModelParameter(int field, float value);
    float GetModelParameter(int field) const;
    bool SetParameter(int index, float normalized);
    float ModeInfo(int field, int index) const;
    void Pot(int index, float value);
    void Cv(int index, float volts);
    void SetButton(int index, bool pressed);
    void Hit();
    void NextProfile();
    bool BankBegin(int count);
    bool BankStore(int index);
    bool BankSlot(int index, const Profile& profile);
    void BankActivate();
    bool Recall(int index);
    bool Routing(int mode); // 0 CV1 gate, 1 host gate, 2 Audio 1 trigger with assignable CV1
    void Trigger(float volts); // Synthetic host gate.
    void AudioSample(float sample); // Signed Audio 1 sample, normalized to full scale.
    void CancelGesture();
    bool PreviewCv(int destination, float depth, bool active);
    bool PreviewCvInput(int input, int destination, float depth);
    void PreviewCvReset(); // direct host controls only
    void Step(int milliseconds);
    float Process();
    float State(int field, int index) const;
 private:
    void Poll();
    void TrackPot(int index);
    void Boundary();
    void Gestures(bool pressed[2], bool released[2]);
    void MappingStart(int input);
    void AssignCv(int input, int destination);
    bool CanMapCv(int input) const;
    void ResetCv();
    void SelectProfileCv();
    ModelConfig TargetModel() const;
    void FreezeTails();
    Parameters Target() const;
    bool GateEdge();
    void RequestHit(float velocity);
    void Start(int index, const Parameters& params, uint32_t seed, float gain = 1.f);
    void Start(int index, const Parameters& params, uint32_t seed, const ModelConfig& model, float gain = 1.f);
    void Coefficients(Voice& voice);
    float Render(Voice& voice);
    float physical_[4], previous_[4], target_[6], smooth_[6], cv_[2];
    bool carciofo_cv_, moved_[4], hit_event_, ready_, armed_, pending_follow_;
    Profile bank_[16];
    bool occupied_[16], amount_active_[2], chord_, suppress_[2], mapping_hold_;
    int profile_cv_bin_, profile_hold_;
    int bank_count_, profile_, destination_[2], mapping_input_, candidate_, routing_, gesture_, hold_[2], chord_ms_, mapping_ms_;
    bool audio_armed_;
    int audio_quiet_frames_;
    float audio_velocity_; // -1 until Audio 1 queues a strike.
    float tuned_pitch_; // Normalized P1 setting, or -1 before manual tuning.
    float depth_[2], mapping_origin_[4], candidate_peak_, trigger_, position_target_, position_smooth_;
    int led_profile_, led_accept_, led_reset_, led_hit_profile_;
    Button buttons_[2];
    Voice voices_[2];
    Parameters pending_;
    float pending_gain_;
    ModelConfig model_, pending_model_;

    uint32_t random_, pending_seed_, serial_, guards_, faults_, steals_;
    uint64_t frames_;
    uint32_t control_ms_;
    int startup_, control_frames_, low_frames_, current_, pending_voice_, led_hit_;
    daisysp::DcBlock dc_;
};
}
