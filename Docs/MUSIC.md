# Original soundtrack

The menu repeats Intro Loop followed by Into Loop 2 (64 seconds total). Waves repeat Main Loop 1 followed by Main Loop 2 (43.636 seconds total). The boss arrival starts MainOfEverything[Mix Down] - Loop (72 seconds). Victory retains the original end Loop cue; defeat retains Killed.

The pairs are joined at their original sample boundaries, without resampling, silence insertion or volume normalization. Tools/prepare_music.py creates the three runtime WAVs and updates their manifest hashes while preserving other entries. Run it after other source preparation, then run Tools/Theseus.ps1 Import. Original Unity WAVs are untouched. The generated WAVs are checked in, so ordinary builds do not require the Unity repository.

Menu-to-game and game-to-boss transitions crossfade for 0.6 seconds. Results use a 0.25-second crossfade. Pause freezes both active and fading music; mute controls both. Replay starts the wave arrangement from its beginning and cleans up any previous transition. Music keeps its existing 20% volume multiplier; effects retain their own levels.

For audio-device checks, run Tools/Theseus.ps1 Test -EnableAudio and Tools/Theseus.ps1 PackagedTest -EnableAudio. These require 100 runtime checks including actual component playback and pause/resume. Default silent automation requires 97 checks. Human listening remains necessary to judge the original loop joins, section transitions and mix during combat.
