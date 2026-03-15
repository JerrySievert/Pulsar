// Pulsar Synthesis — Daisy Patch SM (patch.init())
//
// Based on Curtis Roads / Nathan Ho's pulsar synthesis.
//
// CV Mapping:
//   CV_1 (knob) : Pitch (MIDI 24–96)
//   CV_2 (knob) : Formant ratio (2x–16x fundamental = brightness)
//   CV_3 (knob) : Envelope shape (Hann ↔ exponential decay)
//   CV_4 (knob) : Sine cycles per pulsaret (1–4)
//   CV_5 (jack) : V/Oct pitch offset
//   CV_6 (jack) : Formant ratio modulation
//   CV_7 (jack) : Envelope shape modulation
//   CV_8 (jack) : Sine cycles modulation
//   Gate In 1   : Phase reset

#include "daisy_patch_sm.h"
#include "daisysp.h"
#include <cmath>

using namespace daisy;
using namespace patch_sm;
using namespace daisysp;

DaisyPatchSM patch;

static constexpr float TWO_PI = 6.283185307179586f;
static float    sr_        = 48000.f;
static float    sr_recip_  = 1.f / 48000.f;
static float    phase_       = 0.f;
static bool     prev_gate_   = false;
static float    active_cyc_  = 1.f;  // n_cycles latched at pulse start

void AudioCallback(AudioHandle::InputBuffer  in,
                   AudioHandle::OutputBuffer out,
                   size_t                    size)
{
    patch.ProcessAllControls();

    // --- Pitch ---
    float coarse = fmap(patch.GetAdcValue(CV_1), -12.f, 60.f);
    float voct   = patch.GetAdcValue(CV_5) * 60.f;
    float fp     = mtof(fclamp(coarse + voct, 0.f, 127.f));

    // --- Formant ratio (2x–16x fundamental) ---
    float ratio = fmap(patch.GetAdcValue(CV_2), 2.f, 16.f);
    ratio = fclamp(ratio + patch.GetAdcValue(CV_6) * 8.f, 2.f, 16.f);

    // --- Envelope shape: 0 = Hann (tonal), 1 = expodec (percussive) ---
    float shape = fmap(patch.GetAdcValue(CV_3), 0.f, 1.f);
    shape = fclamp(shape + patch.GetAdcValue(CV_7) * 0.5f, 0.f, 1.f);

    // --- Sine cycles per pulsaret (1–4) ---
    float n_cyc_raw = fmap(patch.GetAdcValue(CV_4), 1.f, 4.f);
    n_cyc_raw = fclamp(n_cyc_raw + patch.GetAdcValue(CV_8) * 2.f, 1.f, 4.f);
    float n_cycles = floorf(n_cyc_raw);

    // --- Gate reset ---
    bool gate = patch.gate_in_1.State();
    if(gate && !prev_gate_)
        phase_ = 0.f;
    prev_gate_ = gate;

    // --- Synthesis ---
    float phase_inc = fp * sr_recip_;

    // Expodec normalization (reaches exactly 0 at pp=1)
    constexpr float edecay  = 4.f;
    constexpr float exp_end = 0.0183f;   // exp(-4)
    constexpr float exp_inv = 1.0187f;   // 1/(1 - exp(-4))

    for(size_t i = 0; i < size; i++)
    {
        float pp = phase_ * ratio;
        float sig = 0.f;

        if(pp < 1.f)
        {
            // Hann window: symmetric (0→1→0), tonal character
            float hann = 0.5f - 0.5f * cosf(TWO_PI * pp);

            // Expodec window: sharp attack then decay, percussive character
            float expodec = (expf(-edecay * pp) - exp_end) * exp_inv;
            if(expodec < 0.f) expodec = 0.f;

            // Crossfade between the two envelope shapes
            float window = hann + shape * (expodec - hann);

            // Pulsaret waveform (uses latched cycle count)
            float waveform = sinf(TWO_PI * active_cyc_ * pp);

            sig = window * waveform;
        }

        phase_ += phase_inc;
        if(phase_ >= 1.f)
        {
            phase_ -= 1.f;
            // Latch new cycle count at pulse boundary (no mid-pulsaret jumps)
            active_cyc_ = n_cycles;
        }

        OUT_L[i] = sig;
        OUT_R[i] = sig;
    }
}

int main(void)
{
    patch.Init();
    sr_       = patch.AudioSampleRate();
    sr_recip_ = 1.f / sr_;
    patch.StartAudio(AudioCallback);
    while(1) {}
}
