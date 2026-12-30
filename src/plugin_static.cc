#include <lamflow/flow.hpp>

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
