---
tags: [ai-generated]
---
↳ for "write a handoff document for my local hecate coding agent":
#ai-generated #topic/work
# Hecate omni coding-agent handoff

## Runtime

Conduit Local Live routes through `hecate-relay.service` on `127.0.0.1:8769` to Hecate’s `minicpm-o-5_5` realtime socket. The active backend is `llama.cpp-omni`; the model is loaded with 500k context. Relay fixes are live: deferred initialization, PCM16 output bytes, `response.create` silence units, queued tool events, and clean upstream shutdown. All 14 relay tests pass, and real PCM speech plus `web_search` tool-result round trips completed.

## Engine research

Strixite, Crucible, libosmos, Gufo, and the additional Strix Halo engines checked do not provide a second native MiniCPM-o full-duplex engine. Gufo is not a llama.cpp fork; it is a separate engine adapting llama.cpp/ggml code and Strix Halo optimizations. Background: [[libosmos-vs-gufo]].

## Next actions

A1. Port Gufo’s HIP graph and TTS optimizations into omni’s APM audio encoder and Token2Wav paths.
A2. A/B test `GPU_MAX_HW_QUEUES=1` and `HIP_LAUNCH_BLOCKING=1` on Hecate.
A3. Verify numerical parity, time to first audio, and end-to-end RTF with the existing PCM speech fixture.
