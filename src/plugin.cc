#include <lamflow/plugin.hpp>

#include "audio_vad_gate.hpp"
#include "transcript_sink.hpp"
#include "wav_audio_source.hpp"
#include "whisper_transcribe.hpp"

namespace lamflow_whisper {
LAMFLOW_REGISTER_KERNEL(WavAudioSource);
LAMFLOW_REGISTER_KERNEL(AudioVadGate);
LAMFLOW_REGISTER_KERNEL(WhisperTranscribe);
LAMFLOW_REGISTER_KERNEL(TranscriptSink);
}  // namespace lamflow_whisper

#ifdef LAMFLOW_DEFINE_KERNEL_PLUGIN_COMPAT_EX
LAMFLOW_DEFINE_KERNEL_PLUGIN_COMPAT_EX(
    "0.12.0",
    LAMFLOW_HOST_FEATURE_KERNEL_HOOKS,
    "kernel_hooks")
#else
LAMFLOW_DEFINE_KERNEL_PLUGIN()
#endif
