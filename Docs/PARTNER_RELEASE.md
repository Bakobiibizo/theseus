# Windows partner download

Release: Builds/Releases/Theseus-Windows.zip (402,924,087 bytes, approximately 384 MiB).

Recipients extract the ZIP and run Theseus/theseus.exe. The Engine and theseus folders must stay beside that launcher. START HERE.txt contains controls and troubleshooting. Unreal Editor and Epic Games Launcher are not required. Microsoft x64 Visual C++ and GameInput runtime installers are included in Prerequisites for machines missing those components.

This is the validated Development build for partner review, not a signed installer. The ZIP excludes debug symbols, staging manifests and all Saved data, including developer scores, screenshots and logs. Runtime files and third-party notices are retained.

Tools/package_partner_zip.py recreates the archive from Builds/Windows, checks ZIP integrity, verifies each included file against its source using SHA-256, and writes a checksum beside the ZIP. Current archive contains 47 files. SHA-256: 18c84766d2c8f2771dae8702d895cf944eaa9e894c3f07574d9ccd16695d1805.

Validation: extracted the finished ZIP into a separate verification directory and launched its game binary. All 97 silent runtime checks passed. The source package previously passed all 100 audio-enabled checks. Evidence: Saved/Logs/partner-zip-smoke.log and Builds/Releases/Verification/Theseus/theseus/Saved/Automation/smoke.json. The archive itself remains free of verification output.
